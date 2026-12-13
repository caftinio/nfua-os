/*
 * Copyright (C) 2021 David Rosca
 * Copyright (C) 2026 NoobFromUA
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <unistd.h>

#ifndef DRM_FORMAT_XRGB8888
#define fourcc_code(a, b, c, d) ((uint32_t)(a) | ((uint32_t)(b) << 8) | \
        ((uint32_t)(c) << 16) | ((uint32_t)(d) << 24))
#define DRM_FORMAT_XRGB8888 fourcc_code('X', 'R', '2', '4')
#define DRM_FORMAT_ARGB8888 fourcc_code('A', 'R', '2', '4')
#define DRM_FORMAT_XBGR8888 fourcc_code('X', 'B', '2', '4')
#define DRM_FORMAT_ABGR8888 fourcc_code('A', 'B', '2', '4')
#define DRM_FORMAT_XRGB2101010 fourcc_code('X', 'R', '3', '0')
#define DRM_FORMAT_ARGB2101010 fourcc_code('A', 'R', '3', '0')
#define DRM_FORMAT_XBGR2101010 fourcc_code('X', 'B', '3', '0')
#define DRM_FORMAT_ABGR2101010 fourcc_code('A', 'B', '3', '0')
#define DRM_FORMAT_XBGR16161616 fourcc_code('X', 'B', '4', '8')
#define DRM_FORMAT_ABGR16161616 fourcc_code('A', 'B', '4', '8')
#define DRM_FORMAT_XBGR16161616F fourcc_code('X', 'B', '4', 'H')
#define DRM_FORMAT_ABGR16161616F fourcc_code('A', 'B', '4', 'H')
#define fourcc_mod_code(vendor, val) ((((uint64_t)vendor) << 56) | ((val) & 0x00ffffffffffffffULL))
#define DRM_FORMAT_MOD_INVALID fourcc_mod_code(0, ((1ULL << 56) - 1))
#define DRM_FORMAT_MOD_LINEAR fourcc_mod_code(0, 0)
#define DRM_FORMAT_MOD_VENDOR_AMD 0x02
#define AMD_FMT_MOD_DCC_SHIFT 13
#define AMD_FMT_MOD_DCC_MASK 0x1
#define IS_AMD_FMT_MOD(val) (((val) >> 56) == DRM_FORMAT_MOD_VENDOR_AMD)
#define AMD_FMT_MOD_GET(field, value) (((value) >> AMD_FMT_MOD_##field##_SHIFT) & AMD_FMT_MOD_##field##_MASK)
#endif

#define GC_SOCKET_FILENAME "gamecapture.sock"
#define GC_MAX_CLIENTS 64

static inline bool gc_validate_runtime_dir(const char *runtime_dir,
                                           char *dir_out, size_t dir_out_size)
{
    if (!runtime_dir || runtime_dir[0] != '/' || !dir_out || dir_out_size == 0) {
        return false;
    }

    size_t dir_len = strlen(runtime_dir);
    while (dir_len > 1 && runtime_dir[dir_len - 1] == '/') {
        --dir_len;
    }
    if (dir_len >= dir_out_size) {
        return false;
    }
    memcpy(dir_out, runtime_dir, dir_len);
    dir_out[dir_len] = '\0';

    struct stat st;
    if (lstat(dir_out, &st) != 0) {
        dir_out[0] = '\0';
        return false;
    }
    if (!S_ISDIR(st.st_mode)) {
        dir_out[0] = '\0';
        return false;
    }
    if (st.st_uid != geteuid()) {
        dir_out[0] = '\0';
        return false;
    }
    if ((st.st_mode & 0777) != 0700) {
        dir_out[0] = '\0';
        return false;
    }
    return true;
}

static inline bool gc_validate_runtime_socket_path(const char *runtime_dir,
                                                   char *out, size_t out_size)
{
    if (!out || out_size == 0) {
        return false;
    }

    struct sockaddr_un dummy;
    char dir_buf[sizeof(dummy.sun_path)];
    if (!gc_validate_runtime_dir(runtime_dir, dir_buf, sizeof(dir_buf))) {
        return false;
    }

    int n = snprintf(out, out_size, "%s/%s", dir_buf, GC_SOCKET_FILENAME);
    if (n < 0 || (size_t)n >= out_size || (size_t)n >= sizeof(dummy.sun_path)) {
        out[0] = '\0';
        return false;
    }
    return true;
}

static inline bool gc_get_socket_path(char *out, size_t out_size)
{
    return gc_validate_runtime_socket_path(getenv("XDG_RUNTIME_DIR"), out, out_size);
}

/*
 * Abstract Unix socket (sun_path[0] == '\0').
 *
 * Container runtimes (bubblewrap-based game runtimes, Flatpak, Snap) often give
 * the game a private, freshly mounted $XDG_RUNTIME_DIR, so the filesystem
 * socket is invisible inside the sandbox.  Abstract sockets live in the network
 * namespace instead, which these sandboxes share with the host, and they still
 * carry SCM_RIGHTS and SO_PEERCRED.  Abstract sockets have no file mode, so BOTH
 * ends must verify SO_PEERCRED uid == geteuid() on every connection.
 *
 * Name selection (identical on client and server):
 *   - GC_TEST_NO_ABSTRACT=1             -> abstract socket disabled
 *   - GC_ABSTRACT_SOCKET=<name>         -> that name (printable, <= 100 bytes)
 *   - XDG_RUNTIME_DIR unset, or equal to /run/user/<euid>
 *                                        -> "linux-gamecapture-<euid>"
 *   - any other XDG_RUNTIME_DIR (tests, custom setups)
 *                                        -> "linux-gamecapture-<euid>-<fnv1a64(dir)>"
 * so a test harness with a temporary XDG_RUNTIME_DIR never collides with a live
 * OBS session, while a sandboxed game with XDG_RUNTIME_DIR=/run/user/<uid>
 * always reaches the default name.
 */
#define GC_ABSTRACT_PREFIX "linux-gamecapture-"
#define GC_ABSTRACT_NAME_MAX 100
static_assert(GC_ABSTRACT_NAME_MAX + 1 < sizeof(((struct sockaddr_un *)0)->sun_path), "abstract name too long");

static inline uint64_t gc_fnv1a64(const char *s, size_t len)
{
    uint64_t h = UINT64_C(0xcbf29ce484222325);
    for (size_t i = 0; i < len; ++i) {
        h ^= (uint8_t)s[i];
        h *= UINT64_C(0x100000001b3);
    }
    return h;
}

static inline bool gc_abstract_name_for(const char *runtime_dir, const char *override_name,
                                        bool disabled, uid_t uid, char *out, size_t out_size)
{
    if (!out || out_size == 0) {
        return false;
    }
    out[0] = '\0';
    if (disabled) {
        return false;
    }

    int n;
    if (override_name && override_name[0] != '\0') {
        size_t len = strnlen(override_name, GC_ABSTRACT_NAME_MAX + 1);
        if (len > GC_ABSTRACT_NAME_MAX) {
            return false;
        }
        for (size_t i = 0; i < len; ++i) {
            unsigned char ch = (unsigned char)override_name[i];
            if (ch < 0x21 || ch > 0x7e) {
                return false;
            }
        }
        n = snprintf(out, out_size, "%s", override_name);
    } else {
        size_t dir_len = runtime_dir ? strlen(runtime_dir) : 0;
        while (dir_len > 1 && runtime_dir[dir_len - 1] == '/') {
            --dir_len;
        }
        char def_dir[64];
        int dn = snprintf(def_dir, sizeof(def_dir), "/run/user/%u", (unsigned)uid);
        bool is_default = (dir_len == 0) ||
                          (dn > 0 && (size_t)dn == dir_len && memcmp(runtime_dir, def_dir, dir_len) == 0);
        if (is_default) {
            n = snprintf(out, out_size, GC_ABSTRACT_PREFIX "%u", (unsigned)uid);
        } else {
            n = snprintf(out, out_size, GC_ABSTRACT_PREFIX "%u-%016llx", (unsigned)uid,
                         (unsigned long long)gc_fnv1a64(runtime_dir, dir_len));
        }
    }
    if (n <= 0 || (size_t)n >= out_size || n > GC_ABSTRACT_NAME_MAX) {
        out[0] = '\0';
        return false;
    }
    return true;
}

static inline bool gc_get_abstract_name(char *out, size_t out_size)
{
    const char *no_abs = getenv("GC_TEST_NO_ABSTRACT");
    bool disabled = no_abs && no_abs[0] == '1';
    return gc_abstract_name_for(getenv("XDG_RUNTIME_DIR"), getenv("GC_ABSTRACT_SOCKET"),
                                disabled, geteuid(), out, out_size);
}

/* Fills an abstract sockaddr_un for `name`; returns the exact address length. */
static inline socklen_t gc_abstract_sockaddr(const char *name, struct sockaddr_un *addr)
{
    memset(addr, 0, sizeof(*addr));
    addr->sun_family = AF_LOCAL;
    size_t len = strlen(name);
    if (len > GC_ABSTRACT_NAME_MAX) {
        len = GC_ABSTRACT_NAME_MAX;
    }
    memcpy(addr->sun_path + 1, name, len);
    return (socklen_t)(offsetof(struct sockaddr_un, sun_path) + 1 + len);
}

#define GC_MSG_CLIENT_INFO 1
#define GC_MSG_CONTROL 2
#define GC_MSG_TEXTURE 3

struct gc_client_info {
    uint8_t type;
    uint8_t has_swapchain;
    uint8_t reserved[2];
    uint32_t winid;
    uint32_t width;
    uint32_t height;
    char exe[128];
    uint8_t padding[112];
} __attribute__((packed));

#define GC_CLIENT_INFO_SIZE 256
static_assert(sizeof(struct gc_client_info) == GC_CLIENT_INFO_SIZE, "gc_client_info size mismatch");

struct gc_control_msg {
    uint8_t type;
    uint8_t capturing;
    uint8_t no_modifiers;
    uint8_t linear;
    uint8_t map_host;
    uint8_t device_uuid[16];
    uint64_t frame_interval_ns;
    uint8_t padding[3];
} __attribute__((packed));

#define GC_CONTROL_MSG_SIZE 32
static_assert(sizeof(struct gc_control_msg) == GC_CONTROL_MSG_SIZE, "gc_control_msg size mismatch");

struct gc_texture_msg {
    uint8_t type;
    uint8_t nfd;
    uint8_t flip;
    uint8_t reserved;
    int32_t width;
    int32_t height;
    int32_t format;
    int32_t strides[4];
    int32_t offsets[4];
    uint64_t modifier;
    uint32_t winid;
    uint32_t color_space;
    uint8_t padding[64];
} __attribute__((packed));

#define GC_TEXTURE_MSG_SIZE 128
static_assert(sizeof(struct gc_texture_msg) == GC_TEXTURE_MSG_SIZE, "gc_texture_msg size mismatch");
