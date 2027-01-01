/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The buttons below the menu, drawn by the game: its window, its letters and its colours, out of what it has in the
 * video memory. The build includes this in its copy of src/overlay.c (port/config/patches.txt). RunMenu calls
 * saveAndClearFramebuffer before a menu opens, while nothing is shown. Its end is the time to draw the buttons where the
 * picture was, take them from there for the runtime (port/runtime/touch.c), and clear the place again.
 */
#ifndef PORT_TOUCH_STRIP_H
#define PORT_TOUCH_STRIP_H

#include "menu_tint.h"
#include "psxsdk/libgpu.h"
#include "ui/text.h"
#include "ui/window.h"

#define PORT_STRIP_LIST_SIZE 0x4000

/* The game's code for a letter, once its text is decoded. */
static int port_strip_letter(int c) {
    return c == ' ' ? 0x20 : c >= '0' && c <= '9' ? c - '0' + 0x21 : c == '.' ? 0x3B : c >= 'a' ? c - 'a' + 0x5F : c - 'A' + 0x45;
}

/* A window of the game's with text in the middle of it. */
static void *port_strip_button(u32 *ot, void *prim, const PortStripButton *b, int y) {
    u8 text[16];
    int i, width = 0;
    RECT r;
    setMenuBrightness(b->brightness);
    r.x = b->x;
    r.y = y + b->y;
    r.w = b->w;
    r.h = b->h;
    prim = func_8002B898(ot, prim, &r, g_menuTint[MENU_TINT_NORMAL]);
    prim = func_8002B8BC(ot, prim, &r, g_menuTint[MENU_TINT_NORMAL], 8);
    for (i = 0; b->text[i]; i++) {
        text[i] = port_strip_letter(b->text[i]);
        width += getNibbleValue(text[i] - 0x20);
    }
    text[i] = 0;
    return drawDecodedText((P_TAG *)&ot[1], prim, b->x + (b->w - width) / 2, r.y + (b->h - 12) / 2 + 1, text,
                           b->yellow ? DIALOG_COLOR_YELLOW : DIALOG_COLOR_WHITE);
}

static void port_touch_strip(void) {
    static void *memory;
    const s32 brightness = g_menuBrightness;
    const PortStripButton *b;
    unsigned short *pixels;
    u32 *ot;
    void *prim;
    DRAWENV env;
    RECT all;
    int i, count;
    b = port_strip_buttons(&count, &pixels);
    if (!b) {
        return;
    }
    ot = port_list_memory(&memory, PORT_STRIP_LIST_SIZE);
    ClearOTag((u32 *)ot, 2);
    prim = ot + 2;
    for (i = 0; i < count; i++) {
        prim = port_strip_button(ot, prim, &b[i], b[i].row * PORT_STRIP_H);
    }
    setMenuBrightness(brightness);
    setRECT(&all, 0, 0, PORT_STRIP_W, PORT_STRIP_ROWS * PORT_STRIP_H);
    SetDefDrawEnv(&env, 0, 0, all.w, all.h);
    PutDrawEnv(&env);
    DrawOTag((u32 *)ot);
    DrawSync(0);
    StoreImage(&all, (u32 *)pixels);
    DrawSync(0);
    ClearImage(&all, 0, 0, 0);
    DrawSync(0);
    port_strip_drawn();
}

#endif
