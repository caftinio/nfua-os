/*
 * Copyright (C) 2026 NoobFromUA
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Runs on a private Xvfb (no window manager): builds _NET_CLIENT_LIST by hand
 * and checks which windows gc_x11_watch_snapshot() lists.  A minimized
 * (WM_STATE Iconic / _NET_WM_STATE_HIDDEN, unmapped) game window must stay in
 * the "Capture specific window" list; withdrawn helpers, docks and tiny
 * windows must not.
 */

#define _GNU_SOURCE

#include "x11_watch.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <xcb/xcb.h>

static xcb_atom_t atom(xcb_connection_t *c, const char *name)
{
    xcb_intern_atom_reply_t *r = xcb_intern_atom_reply(
        c, xcb_intern_atom(c, 0, (uint16_t)strlen(name), name), NULL);
    assert(r);
    xcb_atom_t a = r->atom;
    free(r);
    return a;
}

static xcb_window_t make_window(xcb_connection_t *c, xcb_screen_t *scr,
                                int16_t x, int16_t y, uint16_t w, uint16_t h, const char *title)
{
    xcb_window_t win = xcb_generate_id(c);
    xcb_create_window(c, XCB_COPY_FROM_PARENT, win, scr->root, x, y, w, h, 0,
                      XCB_WINDOW_CLASS_INPUT_OUTPUT, scr->root_visual, 0, NULL);
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, win, atom(c, "_NET_WM_NAME"),
                        atom(c, "UTF8_STRING"), 8, (uint32_t)strlen(title), title);
    static const char klass[] = "testgame\0TestGame";
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, win, XCB_ATOM_WM_CLASS, XCB_ATOM_STRING, 8,
                        sizeof(klass), klass);
    return win;
}

static const struct gc_x11_window *find(const struct gc_x11_snapshot *s, uint32_t id)
{
    for (size_t i = 0; i < s->window_count; ++i) {
        if (s->windows[i].winid == id) return &s->windows[i];
    }
    return NULL;
}

int main(void)
{
    xcb_connection_t *c = xcb_connect(NULL, NULL);
    if (!c || xcb_connection_has_error(c)) {
        fprintf(stderr, "test_x11_watch: no X display\n");
        return 1;
    }
    xcb_screen_t *scr = xcb_setup_roots_iterator(xcb_get_setup(c)).data;
    assert(scr);

    const xcb_atom_t a_wm_state = atom(c, "WM_STATE");
    const xcb_atom_t a_net_state = atom(c, "_NET_WM_STATE");
    const xcb_atom_t a_hidden = atom(c, "_NET_WM_STATE_HIDDEN");
    const xcb_atom_t a_fs = atom(c, "_NET_WM_STATE_FULLSCREEN");
    const xcb_atom_t a_type = atom(c, "_NET_WM_WINDOW_TYPE");
    const xcb_atom_t a_dock = atom(c, "_NET_WM_WINDOW_TYPE_DOCK");

    // 1. Normal mapped application window
    xcb_window_t normal = make_window(c, scr, 10, 10, 640, 480, "Normal Window");
    xcb_map_window(c, normal);

    // 2. Alt-Tabbed exclusive-fullscreen game: unmapped, WM_STATE Iconic,
    //    _NET_WM_STATE = { FULLSCREEN, HIDDEN }
    xcb_window_t game = make_window(c, scr, 0, 0, 1280, 720, "Iconic Test Game");
    const uint32_t iconic[2] = {3 /* IconicState */, 0};
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, game, a_wm_state, a_wm_state, 32, 2, iconic);
    const xcb_atom_t game_state[2] = {a_fs, a_hidden};
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, game, a_net_state, XCB_ATOM_ATOM, 32, 2, game_state);

    // 3. Minimized via _NET_WM_STATE_HIDDEN only (no ICCCM WM_STATE)
    xcb_window_t hidden_only = make_window(c, scr, 20, 20, 800, 600, "Hidden Only Window");
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, hidden_only, a_net_state, XCB_ATOM_ATOM, 32, 1, &a_hidden);

    // 4. Withdrawn helper: unmapped, no Iconic / HIDDEN state
    xcb_window_t helper = make_window(c, scr, 0, 0, 800, 600, "Withdrawn Helper");

    // 5. Minimized dock: still ignored by type
    xcb_window_t dock = make_window(c, scr, 0, 0, 1280, 64, "Test Dock");
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, dock, a_type, XCB_ATOM_ATOM, 32, 1, &a_dock);
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, dock, a_wm_state, a_wm_state, 32, 2, iconic);

    // 6. Tiny minimized helper window
    xcb_window_t tiny = make_window(c, scr, 0, 0, 32, 32, "Tiny Helper");
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, tiny, a_wm_state, a_wm_state, 32, 2, iconic);

    const xcb_window_t list[] = {normal, game, hidden_only, helper, dock, tiny};
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, scr->root, atom(c, "_NET_CLIENT_LIST"),
                        XCB_ATOM_WINDOW, 32, sizeof(list) / sizeof(list[0]), list);
    xcb_flush(c);
    free(xcb_get_input_focus_reply(c, xcb_get_input_focus(c), NULL));  // round-trip

    gc_x11_watch_t *w = gc_x11_watch_create();
    assert(w);
    static struct gc_x11_snapshot snap;
    assert(gc_x11_watch_snapshot(w, &snap));

    const struct gc_x11_window *wn = find(&snap, normal);
    assert(wn && !wn->is_minimized && !wn->is_ignored);

    const struct gc_x11_window *wg = find(&snap, game);
    assert(wg && "Iconic game window must stay listed");
    assert(wg->is_minimized);
    assert(!wg->is_ignored);
    assert(!wg->is_fullscreen);  // never auto-picked by "any fullscreen" while minimized
    assert(strcmp(wg->title, "Iconic Test Game") == 0);
    assert(strcmp(wg->wm_class, "TestGame") == 0);
    assert(wg->width == 1280 && wg->height == 720);

    const struct gc_x11_window *wh = find(&snap, hidden_only);
    assert(wh && wh->is_minimized && !wh->is_ignored);

    assert(find(&snap, helper) == NULL);
    assert(find(&snap, tiny) == NULL);
    const struct gc_x11_window *wd = find(&snap, dock);
    assert(!wd || wd->is_ignored);

    // "Capture specific window" matching still resolves the minimized game
    const struct gc_x11_window *m = gc_match_window_in_snapshot(
        &snap, "Iconic Test Game", "TestGame", "", GC_MATCH_TITLE_CLASS);
    assert(m && m->winid == game);
    m = gc_match_window_in_snapshot(&snap, "", "TestGame", "", GC_MATCH_TITLE_CLASS);
    assert(m);

    // Restoring the window clears the minimized flag
    const uint32_t normal_state[2] = {1 /* NormalState */, 0};
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, game, a_wm_state, a_wm_state, 32, 2, normal_state);
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, game, a_net_state, XCB_ATOM_ATOM, 32, 1, &a_fs);
    xcb_map_window(c, game);
    xcb_flush(c);
    free(xcb_get_input_focus_reply(c, xcb_get_input_focus(c), NULL));
    assert(gc_x11_watch_snapshot(w, &snap));
    wg = find(&snap, game);
    assert(wg && !wg->is_minimized && wg->is_fullscreen);

    gc_x11_watch_destroy(w);
    xcb_change_property(c, XCB_PROP_MODE_REPLACE, scr->root, atom(c, "_NET_CLIENT_LIST"),
                        XCB_ATOM_WINDOW, 32, 0, NULL);
    xcb_disconnect(c);
    printf("test_x11_watch: ALL PASSED\n");
    return 0;
}
