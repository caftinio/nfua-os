#define _GNU_SOURCE

#include "ipc_client.h"
#include "protocol.h"

#include <assert.h>
#include <dlfcn.h>
#include <errno.h>
#include <poll.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vulkan/vk_layer.h>

static int cmd_negotiate(const char *layer_path)
{
    void *h = dlopen(layer_path, RTLD_NOW);
    if (!h) {
        fprintf(stderr, "dlopen(%s) failed: %s\n", layer_path, dlerror());
        return 2;
    }

    PFN_vkNegotiateLoaderLayerInterfaceVersion fn_gc =
        (PFN_vkNegotiateLoaderLayerInterfaceVersion)dlsym(h, "GameCapture_Negotiate");
    PFN_vkNegotiateLoaderLayerInterfaceVersion fn_vk =
        (PFN_vkNegotiateLoaderLayerInterfaceVersion)dlsym(h, "vkNegotiateLoaderLayerInterfaceVersion");
    if (!fn_gc || !fn_vk) {
        fprintf(stderr, "dlsym negotiate symbols failed\n");
        dlclose(h);
        return 3;
    }

    VkNegotiateLayerInterface nli1 = {
        .sType = LAYER_NEGOTIATE_INTERFACE_STRUCT,
        .loaderLayerInterfaceVersion = 2,
    };
    VkResult rc1 = fn_gc(&nli1);

    VkNegotiateLayerInterface nli2 = {
        .sType = LAYER_NEGOTIATE_INTERFACE_STRUCT,
        .loaderLayerInterfaceVersion = 2,
    };
    VkResult rc2 = fn_vk(&nli2);
    dlclose(h);

    if (rc1 != rc2) {
        fprintf(stderr, "mismatch between GameCapture_Negotiate (%d) and vkNegotiate (%d)\n", rc1, rc2);
        return 4;
    }
    if (rc1 == VK_ERROR_INITIALIZATION_FAILED) {
        return 10;
    }
    if (rc1 == VK_SUCCESS) {
        return 0;
    }
    return 5;
}

static int cmd_uid_dir(void)
{
    char out[sizeof(((struct sockaddr_un *)0)->sun_path)];
    if (gc_get_socket_path(out, sizeof(out))) {
        fprintf(stderr, "ERROR: gc_get_socket_path unexpectedly accepted dir with foreign uid: %s\n", out);
        return 1;
    }
    return 0;
}

static int cmd_client_connect(bool expect_capture, int iterations, bool send_fd)
{
    gc_ipc_ensure_started();
    gc_ipc_update_swapchain(0x1234, 1280, 720, true);
    for (int i = 0; i < iterations; ++i) {
        if (expect_capture && gc_ipc_want_capture()) {
            if (send_fd) {
                int mfd = memfd_create("gc-test-buffer", MFD_CLOEXEC);
                if (mfd < 0 || write(mfd, "gc-fd!", 6) != 6) return 2;
                const int fds[4] = {mfd, -1, -1, -1};
                const int strides[4] = {1280 * 4, 0, 0, 0};
                const int offsets[4] = {0, 0, 0, 0};
                bool ok = gc_ipc_send_shtex(1280, 720, DRM_FORMAT_XRGB8888, strides, offsets,
                                            DRM_FORMAT_MOD_LINEAR, 0x1234, false, 0, 1, fds);
                close(mfd);
                return ok ? 0 : 3;
            }
            return 0;
        }
        usleep(25000);
    }
    return expect_capture ? 1 : 0;
}

static void run_peercred_case(const char *self_bin, const char *mock_so,
                              const char *env_key, const char *env_val,
                              bool expect_accept)
{
    char tmpl[] = "/tmp/gc-peercred-XXXXXX";
    char *rt = mkdtemp(tmpl);
    assert(rt != NULL);
    assert(chmod(rt, 0700) == 0);

    char sockpath[sizeof(((struct sockaddr_un *)0)->sun_path)];
    assert(gc_validate_runtime_socket_path(rt, sockpath, sizeof(sockpath)));

    int srv = socket(AF_LOCAL, SOCK_STREAM | SOCK_CLOEXEC, 0);
    assert(srv >= 0);
    struct sockaddr_un addr = {0};
    addr.sun_family = AF_LOCAL;
    snprintf(addr.sun_path, sizeof(addr.sun_path), "%s", sockpath);
    socklen_t len = (socklen_t)(offsetof(struct sockaddr_un, sun_path) + strlen(addr.sun_path) + 1);
    mode_t old_umask = umask(0177);
    assert(bind(srv, (const struct sockaddr *)&addr, len) == 0);
    umask(old_umask);
    assert(chmod(sockpath, 0600) == 0);
    assert(listen(srv, 4) == 0);

    pid_t pid = fork();
    assert(pid >= 0);
    if (pid == 0) {
        close(srv);
        setenv("XDG_RUNTIME_DIR", rt, 1);
        if (mock_so && env_key && env_val) {
            setenv("LD_PRELOAD", mock_so, 1);
            setenv(env_key, env_val, 1);
        } else {
            unsetenv("LD_PRELOAD");
            unsetenv("GC_TEST_PEERCRED_UID");
            unsetenv("GC_TEST_PEERCRED_FAIL");
        }
        execl(self_bin, self_bin,
              expect_accept ? "--client-connect-accept" : "--client-connect-reject",
              NULL);
        _exit(127);
    }

    struct pollfd pfd = {.fd = srv, .events = POLLIN};
    assert(poll(&pfd, 1, 3000) == 1);
    int cfd = accept4(srv, NULL, NULL, SOCK_CLOEXEC);
    assert(cfd >= 0);

    struct pollfd cpfd = {.fd = cfd, .events = POLLIN | POLLHUP | POLLERR};
    assert(poll(&cpfd, 1, 2000) == 1);

    uint8_t buf[GC_CLIENT_INFO_SIZE];
    ssize_t n = recv(cfd, buf, sizeof(buf), 0);
    if (expect_accept) {
        assert(n == GC_CLIENT_INFO_SIZE);
        assert(buf[0] == GC_MSG_CLIENT_INFO);
        struct gc_control_msg ctrl = {.type = GC_MSG_CONTROL, .capturing = 1};
        assert(write(cfd, &ctrl, sizeof(ctrl)) == (ssize_t)sizeof(ctrl));
    } else {
        // Client must immediately close socket on SO_PEERCRED failure without sending info
        assert(n == 0);
    }

    int status = 0;
    waitpid(pid, &status, 0);
    assert(WIFEXITED(status) && WEXITSTATUS(status) == 0);
    close(cfd);
    close(srv);
    unlink(sockpath);
    rmdir(rt);
}

static int make_private_dir(char *tmpl)
{
    if (!mkdtemp(tmpl)) return -1;
    return chmod(tmpl, 0700);
}

/*
 * Simulates a sandboxed game (private, freshly mounted XDG_RUNTIME_DIR that
 * never shows the host's gamecapture.sock) reaching the host server over the
 * abstract socket.  The client's runtime dir only holds a STALE socket file
 * (connect -> ECONNREFUSED), so the client must fall back to the abstract
 * socket immediately.  With late_start the server binds only after the client
 * is already waiting (OBS started after the game): inotify inside the sandbox
 * never fires, so the client's periodic abstract retry has to connect.
 */
static void run_abstract_case(const char *self_bin, const char *mock_so,
                              const char *env_key, const char *env_val,
                              bool expect_accept, bool late_start)
{
    static int seq = 0;
    char host_rt[] = "/tmp/gc-abs-host-XXXXXX";
    char sandbox_rt[] = "/tmp/gc-abs-sbx-XXXXXX";
    assert(make_private_dir(host_rt) == 0);
    assert(make_private_dir(sandbox_rt) == 0);

    // Stale filesystem socket in the sandbox's private runtime dir
    char stale[sizeof(((struct sockaddr_un *)0)->sun_path)];
    assert(gc_validate_runtime_socket_path(sandbox_rt, stale, sizeof(stale)));
    {
        int st = socket(AF_LOCAL, SOCK_STREAM | SOCK_CLOEXEC, 0);
        assert(st >= 0);
        struct sockaddr_un sa = {0};
        sa.sun_family = AF_LOCAL;
        snprintf(sa.sun_path, sizeof(sa.sun_path), "%s", stale);
        mode_t old_umask = umask(0177);
        assert(bind(st, (const struct sockaddr *)&sa,
                    (socklen_t)(offsetof(struct sockaddr_un, sun_path) + strlen(sa.sun_path) + 1)) == 0);
        umask(old_umask);
        close(st);  // never listened -> ECONNREFUSED for the client
    }

    // Unique test-only abstract name: never collides with a live OBS session
    char name[GC_ABSTRACT_NAME_MAX + 1];
    snprintf(name, sizeof(name), "linux-gamecapture-test-%d-%d", (int)getpid(), ++seq);
    struct sockaddr_un addr;
    socklen_t addrlen = gc_abstract_sockaddr(name, &addr);
    assert(addr.sun_path[0] == '\0');

    int srv = -1;
    if (!late_start) {
        srv = socket(AF_LOCAL, SOCK_STREAM | SOCK_CLOEXEC, 0);
        assert(srv >= 0);
        assert(bind(srv, (const struct sockaddr *)&addr, addrlen) == 0);
        assert(listen(srv, 4) == 0);
    }

    pid_t pid = fork();
    assert(pid >= 0);
    if (pid == 0) {
        if (srv >= 0) close(srv);
        setenv("XDG_RUNTIME_DIR", sandbox_rt, 1);
        setenv("GC_ABSTRACT_SOCKET", name, 1);
        unsetenv("GC_TEST_NO_ABSTRACT");
        if (mock_so && env_key && env_val) {
            setenv("LD_PRELOAD", mock_so, 1);
            setenv(env_key, env_val, 1);
        } else {
            unsetenv("LD_PRELOAD");
            unsetenv("GC_TEST_PEERCRED_UID");
            unsetenv("GC_TEST_PEERCRED_FAIL");
        }
        execl(self_bin, self_bin,
              expect_accept ? (late_start ? "--client-connect-accept-late" : "--client-connect-accept-fd")
                            : "--client-connect-reject",
              NULL);
        _exit(127);
    }

    if (late_start) {
        usleep(400000);  // client is already waiting inside its private runtime dir
        srv = socket(AF_LOCAL, SOCK_STREAM | SOCK_CLOEXEC, 0);
        assert(srv >= 0);
        assert(bind(srv, (const struct sockaddr *)&addr, addrlen) == 0);
        assert(listen(srv, 4) == 0);
    }

    struct pollfd pfd = {.fd = srv, .events = POLLIN};
    assert(poll(&pfd, 1, late_start ? 4000 : 3000) == 1);
    int cfd = accept4(srv, NULL, NULL, SOCK_CLOEXEC);
    assert(cfd >= 0);

    // Server-side SO_PEERCRED: same uid, and the peer is our forked client
    struct ucred cred = {0};
    socklen_t cred_len = sizeof(cred);
    assert(getsockopt(cfd, SOL_SOCKET, SO_PEERCRED, &cred, &cred_len) == 0);
    assert(cred_len == sizeof(cred));
    assert(cred.uid == geteuid());
    assert(cred.pid == pid);

    struct pollfd cpfd = {.fd = cfd, .events = POLLIN | POLLHUP | POLLERR};
    assert(poll(&cpfd, 1, 2000) == 1);

    uint8_t buf[GC_CLIENT_INFO_SIZE];
    ssize_t n = recv(cfd, buf, sizeof(buf), 0);
    if (expect_accept) {
        assert(n == GC_CLIENT_INFO_SIZE);
        assert(buf[0] == GC_MSG_CLIENT_INFO);
        struct gc_client_info info;
        memcpy(&info, buf, sizeof(info));
        assert(info.has_swapchain == 1 && info.winid == 0x1234);
        struct gc_control_msg ctrl = {.type = GC_MSG_CONTROL, .capturing = 1};
        assert(write(cfd, &ctrl, sizeof(ctrl)) == (ssize_t)sizeof(ctrl));

        // The client answers with a texture message carrying an fd (SCM_RIGHTS),
        // exactly like a DMA-BUF export over the abstract socket.
        struct pollfd tpfd = {.fd = cfd, .events = POLLIN};
        assert(poll(&tpfd, 1, 3000) == 1);
        uint8_t tbuf[GC_TEXTURE_MSG_SIZE];
        struct iovec io = {.iov_base = tbuf, .iov_len = sizeof(tbuf)};
        char cbuf[CMSG_SPACE(sizeof(int) * 4)];
        struct msghdr msg = {.msg_iov = &io, .msg_iovlen = 1,
                             .msg_control = cbuf, .msg_controllen = sizeof(cbuf)};
        ssize_t tn = recvmsg(cfd, &msg, MSG_CMSG_CLOEXEC);
        assert(tn == GC_TEXTURE_MSG_SIZE);
        assert(tbuf[0] == GC_MSG_TEXTURE);
        struct cmsghdr *cm = CMSG_FIRSTHDR(&msg);
        assert(cm && cm->cmsg_level == SOL_SOCKET && cm->cmsg_type == SCM_RIGHTS);
        int rfd = -1;
        memcpy(&rfd, CMSG_DATA(cm), sizeof(int));
        assert(rfd >= 0);
        char marker[8] = {0};
        assert(pread(rfd, marker, 6, 0) == 6);
        assert(memcmp(marker, "gc-fd!", 6) == 0);
        close(rfd);
    } else {
        // Client must close the abstract connection on SO_PEERCRED failure without sending info
        assert(n == 0);
    }

    int status = 0;
    waitpid(pid, &status, 0);
    assert(WIFEXITED(status) && WEXITSTATUS(status) == 0);
    close(cfd);
    close(srv);
    unlink(stale);
    rmdir(sandbox_rt);
    rmdir(host_rt);
}

int main(int argc, char **argv)
{
    if (argc >= 3 && !strcmp(argv[1], "--negotiate")) {
        return cmd_negotiate(argv[2]);
    }
    if (argc >= 2 && !strcmp(argv[1], "--uid-dir")) {
        return cmd_uid_dir();
    }
    if (argc >= 2 && !strcmp(argv[1], "--client-connect-accept")) {
        return cmd_client_connect(true, 40, false);
    }
    if (argc >= 2 && !strcmp(argv[1], "--client-connect-accept-fd")) {
        return cmd_client_connect(true, 40, true);
    }
    if (argc >= 2 && !strcmp(argv[1], "--client-connect-accept-late")) {
        return cmd_client_connect(true, 200, true);
    }
    if (argc >= 2 && !strcmp(argv[1], "--client-connect-reject")) {
        return cmd_client_connect(false, 40, false);
    }
    if (argc >= 3 && !strcmp(argv[1], "--client-peercred")) {
        const char *mock_so = argv[2];
        run_peercred_case(argv[0], NULL, NULL, NULL, true);
        run_peercred_case(argv[0], mock_so, "GC_TEST_PEERCRED_UID", "65534", false);
        run_peercred_case(argv[0], mock_so, "GC_TEST_PEERCRED_FAIL", "1", false);
        printf("test_security --client-peercred: ALL PASSED\n");
        return 0;
    }
    if (argc >= 3 && !strcmp(argv[1], "--client-abstract")) {
        const char *mock_so = argv[2];
        run_abstract_case(argv[0], NULL, NULL, NULL, true, false);
        run_abstract_case(argv[0], NULL, NULL, NULL, true, true);
        run_abstract_case(argv[0], mock_so, "GC_TEST_PEERCRED_UID", "65534", false, false);
        run_abstract_case(argv[0], mock_so, "GC_TEST_PEERCRED_FAIL", "1", false, false);
        printf("test_security --client-abstract: ALL PASSED\n");
        return 0;
    }

    fprintf(stderr, "usage: %s --negotiate <so> | --uid-dir | --client-peercred <mock_so> | --client-abstract <mock_so>\n", argv[0]);
    return 2;
}
