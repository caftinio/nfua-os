#define _GNU_SOURCE

#include "protocol.h"

#include <assert.h>
#include <errno.h>
#include <obs.h>
#include <poll.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <unistd.h>
#include <xcb/xcb.h>

static int connect_abstract_socket(const char *name)
{
    int fd = socket(AF_LOCAL, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (fd < 0) {
        return -1;
    }
    struct sockaddr_un addr;
    socklen_t addrlen = gc_abstract_sockaddr(name, &addr);
    if (connect(fd, (const struct sockaddr *)&addr, addrlen) != 0) {
        close(fd);
        return -1;
    }
    // Clients verify the server's uid too (abstract names can be squatted)
    struct ucred cred = {0};
    socklen_t cred_len = sizeof(cred);
    if (getsockopt(fd, SOL_SOCKET, SO_PEERCRED, &cred, &cred_len) != 0 || cred.uid != geteuid()) {
        close(fd);
        return -1;
    }
    return fd;
}

static xcb_atom_t test_atom(xcb_connection_t *c, const char *name)
{
    xcb_intern_atom_reply_t *r = xcb_intern_atom_reply(
        c, xcb_intern_atom(c, 0, (uint16_t)strlen(name), name), NULL);
    assert(r);
    xcb_atom_t a = r->atom;
    free(r);
    return a;
}

// Minimized (unmapped, WM_STATE Iconic, _NET_WM_STATE_HIDDEN) game window listed in _NET_CLIENT_LIST
static uint32_t create_iconic_game_window(xcb_connection_t *c, const char *title)
{
    xcb_screen_t *scr = xcb_setup_roots_iterator(xcb_get_setup(c)).data;
    assert(scr);
    xcb_window_t win = xcb_generate_id(c);
    xcb_create_window(c, XCB_COPY_FROM_PARENT, win, scr->root, 0, 0, 1280, 720, 0,
                      XCB_WINDOW_CLASS_INPUT_OUTPUT, scr->root_visual, 0, NULL);
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, win, test_atom(c, "_NET_WM_NAME"),
                        test_atom(c, "UTF8_STRING"), 8, (uint32_t)strlen(title), title);
    xcb_atom_t wm_state = test_atom(c, "WM_STATE");
    const uint32_t iconic[2] = {3, 0};
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, win, wm_state, wm_state, 32, 2, iconic);
    xcb_atom_t hidden = test_atom(c, "_NET_WM_STATE_HIDDEN");
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, win, test_atom(c, "_NET_WM_STATE"),
                        XCB_ATOM_ATOM, 32, 1, &hidden);
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, scr->root, test_atom(c, "_NET_CLIENT_LIST"),
                        XCB_ATOM_WINDOW, 32, 1, &win);
    xcb_flush(c);
    free(xcb_get_input_focus_reply(c, xcb_get_input_focus(c), NULL));
    return win;
}

static bool window_list_has_label(obs_source_t *src, const char *label_want, const char *value_want)
{
    obs_properties_t *props = obs_source_properties(src);
    assert(props);
    obs_property_t *p = obs_properties_get(props, "window_spec");
    assert(p);
    bool found = false;
    for (size_t i = 0; i < obs_property_list_item_count(p) && !found; ++i) {
        const char *name = obs_property_list_item_name(p, i);
        const char *val = obs_property_list_item_string(p, i);
        if (name && val && !strcmp(name, label_want) && !strcmp(val, value_want)) {
            found = true;
        }
    }
    obs_properties_destroy(props);
    return found;
}

static int connect_client_socket(const char *sockpath)
{
    int fd = socket(AF_LOCAL, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (fd < 0) {
        return -1;
    }
    struct sockaddr_un addr = {0};
    addr.sun_family = AF_LOCAL;
    snprintf(addr.sun_path, sizeof(addr.sun_path), "%s", sockpath);
    socklen_t addrlen = (socklen_t)(offsetof(struct sockaddr_un, sun_path) + strlen(addr.sun_path) + 1);
    if (connect(fd, (const struct sockaddr *)&addr, addrlen) != 0) {
        close(fd);
        return -1;
    }
    return fd;
}

static bool wait_for_socket(const char *sockpath, int timeout_ms)
{
    for (int elapsed = 0; elapsed < timeout_ms; elapsed += 20) {
        struct stat st;
        if (lstat(sockpath, &st) == 0 && S_ISSOCK(st.st_mode)) {
            return true;
        }
        usleep(20000);
    }
    return false;
}

static bool wait_for_eof(int fd, int timeout_ms)
{
    struct pollfd pfd = {.fd = fd, .events = POLLIN | POLLHUP | POLLERR};
    int pr = poll(&pfd, 1, timeout_ms);
    if (pr <= 0) {
        return false;
    }
    char buf[16];
    ssize_t n = recv(fd, buf, sizeof(buf), MSG_DONTWAIT);
    return n == 0;
}

int main(int argc, char **argv)
{
    bool reject_peercred = false;
    const char *plugin_path = "./build/linux-gamecapture.so";
    const char *data_path = "./data";

    int pos = 0;
    for (int i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "--reject-peercred")) {
            reject_peercred = true;
        } else if (pos == 0) {
            plugin_path = argv[i];
            ++pos;
        } else if (pos == 1) {
            data_path = argv[i];
            ++pos;
        }
    }

    char sockpath[sizeof(((struct sockaddr_un *)0)->sun_path)];
    assert(gc_get_socket_path(sockpath, sizeof(sockpath)));
    assert(sockpath[0] == '/');

    // A temporary XDG_RUNTIME_DIR yields a hashed abstract name, never the live
    // session's default @linux-gamecapture-<uid>.
    char abs_name[GC_ABSTRACT_NAME_MAX + 1];
    assert(gc_get_abstract_name(abs_name, sizeof(abs_name)));
    char default_name[64];
    snprintf(default_name, sizeof(default_name), GC_ABSTRACT_PREFIX "%u", (unsigned)geteuid());
    assert(strcmp(abs_name, default_name) != 0);

    assert(obs_startup("en-US", NULL, NULL));

    obs_module_t *mod = NULL;
    int rc = obs_open_module(&mod, plugin_path, data_path);
    if (rc != MODULE_SUCCESS || !mod) {
        fprintf(stderr, "obs_open_module failed: rc=%d path=%s\n", rc, plugin_path);
        obs_shutdown();
        return 1;
    }

    if (!obs_init_module(mod)) {
        fprintf(stderr, "obs_init_module failed for %s\n", plugin_path);
        obs_shutdown();
        return 1;
    }

    assert(wait_for_socket(sockpath, 2000));
    struct stat sock_st;
    assert(lstat(sockpath, &sock_st) == 0);
    assert(S_ISSOCK(sock_st.st_mode));
    assert((sock_st.st_mode & 0777) == 0600);

    if (reject_peercred) {
        int cfd = connect_client_socket(sockpath);
        assert(cfd >= 0);
        assert(wait_for_eof(cfd, 1500));
        close(cfd);
        // The abstract listener enforces the same SO_PEERCRED check
        int afd = -1;
        for (int i = 0; i < 100 && afd < 0; ++i) {
            int fd = socket(AF_LOCAL, SOCK_STREAM | SOCK_CLOEXEC, 0);
            struct sockaddr_un addr;
            socklen_t addrlen = gc_abstract_sockaddr(abs_name, &addr);
            if (connect(fd, (const struct sockaddr *)&addr, addrlen) == 0) {
                afd = fd;
            } else {
                close(fd);
                usleep(20000);
            }
        }
        assert(afd >= 0);
        assert(wait_for_eof(afd, 1500));
        close(afd);
        obs_shutdown();
        printf("test_plugin_load --reject-peercred: PASSED (%s)\n", plugin_path);
        return 0;
    }

    const char *id = NULL;
    bool found_gc = false;
    bool found_legacy = false;
    for (size_t i = 0; obs_enum_input_types(i, &id); ++i) {
        if (!strcmp(id, "gamecapture-source")) found_gc = true;
        if (!strcmp(id, "vkcapture-source")) found_legacy = true;
    }
    assert(found_gc);
    assert(found_legacy);

    obs_source_t *src = obs_source_create_private("gamecapture-source", "test-gc", NULL);
    assert(src != NULL);

    obs_properties_t *props = obs_source_properties(src);
    assert(props != NULL);
    assert(obs_properties_get(props, "capture_mode") != NULL);
    assert(obs_properties_get(props, "window_spec") != NULL);
    assert(obs_properties_get(props, "match_priority") != NULL);
    assert(obs_properties_get(props, "allow_xcomposite_fallback") != NULL);
    assert(obs_properties_get(props, "show_cursor") != NULL);
    assert(obs_properties_get(props, "allow_transparency") != NULL);
    obs_properties_destroy(props);

    // Abstract socket: a sandboxed client that cannot see the filesystem socket
    // connects over @name, is accepted (same uid), and its minimized game window
    // is still listed as a Vulkan target.
    {
        xcb_connection_t *xc = xcb_connect(NULL, NULL);
        assert(xc && !xcb_connection_has_error(xc));
        const char *title = "Iconic Test Game";
        uint32_t win = create_iconic_game_window(xc, title);

        int afd = -1;
        for (int i = 0; i < 100 && afd < 0; ++i) {
            afd = connect_abstract_socket(abs_name);
            if (afd < 0) usleep(20000);
        }
        assert(afd >= 0);
        struct gc_client_info info = {
            .type = GC_MSG_CLIENT_INFO,
            .has_swapchain = 1,
            .winid = win,
            .width = 1280,
            .height = 720,
        };
        snprintf(info.exe, sizeof(info.exe), "iconic_game");
        assert(send(afd, &info, sizeof(info), 0) == (ssize_t)sizeof(info));
        assert(!wait_for_eof(afd, 200));

        char want_value[512];
        snprintf(want_value, sizeof(want_value), "%s\r\n\r\n%s", title, "iconic_game");
        bool listed = false;
        for (int i = 0; i < 50 && !listed; ++i) {
            listed = window_list_has_label(src, "[iconic_game]: Iconic Test Game (Vulkan)", want_value);
            if (!listed) usleep(40000);
        }
        assert(listed && "minimized Vulkan window must stay in the window list");
        // The client already backs a listed window: no second bare "[exe] (Vulkan)" entry
        assert(!window_list_has_label(src, "[iconic_game] (Vulkan)", "\r\n\r\niconic_game") &&
               "Vulkan client matched to a window must not be listed twice");

        close(afd);
        xcb_screen_t *scr = xcb_setup_roots_iterator(xcb_get_setup(xc)).data;
        xcb_change_property(xc, XCB_PROP_MODE_REPLACE, scr->root, test_atom(xc, "_NET_CLIENT_LIST"),
                            XCB_ATOM_WINDOW, 32, 0, NULL);
        xcb_destroy_window(xc, win);
        xcb_flush(xc);
        xcb_disconnect(xc);
        usleep(150000);  // let the server drop the abstract client before the cap test
    }

    // Verify 64-client cap (GC_MAX_CLIENTS == 64)
    int clients[GC_MAX_CLIENTS];
    for (int i = 0; i < GC_MAX_CLIENTS; ++i) {
        clients[i] = connect_client_socket(sockpath);
        assert(clients[i] >= 0);
        struct gc_client_info info = {
            .type = GC_MSG_CLIENT_INFO,
            .has_swapchain = 0,
        };
        snprintf(info.exe, sizeof(info.exe), "cap_client_%d", i);
        assert(send(clients[i], &info, sizeof(info), 0) == (ssize_t)sizeof(info));
    }
    // Wait briefly to ensure server processed all 64 accepts before checking cap
    usleep(100000);
    for (int i = 0; i < GC_MAX_CLIENTS; ++i) {
        assert(!wait_for_eof(clients[i], 0));
    }

    int extra = connect_client_socket(sockpath);
    assert(extra >= 0);
    assert(wait_for_eof(extra, 1500));
    close(extra);

    // Closing one slot frees capacity for a new client
    close(clients[0]);
    clients[0] = -1;
    usleep(100000);
    clients[0] = connect_client_socket(sockpath);
    assert(clients[0] >= 0);
    struct gc_client_info info0 = {.type = GC_MSG_CLIENT_INFO};
    snprintf(info0.exe, sizeof(info0.exe), "cap_replacement");
    assert(send(clients[0], &info0, sizeof(info0), 0) == (ssize_t)sizeof(info0));
    assert(!wait_for_eof(clients[0], 100));

    for (int i = 0; i < GC_MAX_CLIENTS; ++i) {
        if (clients[i] >= 0) {
            close(clients[i]);
        }
    }

    obs_source_release(src);
    obs_shutdown();

    // Server cleans up socket on unload
    assert(lstat(sockpath, &sock_st) != 0 && errno == ENOENT);
    // ...and releases the abstract name
    assert(connect_abstract_socket(abs_name) < 0);
    printf("test_plugin_load: PASSED (%s)\n", plugin_path);
    return 0;
}
