/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The second page of the game's Config menu: the extras, which are what the port adds to the game (port/runtime/extras.c has
 * the list). L and R turn from one page to the other. The build includes this in its copy of src/menu/menucfg/menucfg.c
 * (port/config/patches.txt). The page is drawn like the first, with the game's window, letters and hand. Its settings are
 * the port's own, and nothing of them goes into a save.
 */
#ifndef PORT_EXTRAS_H
#define PORT_EXTRAS_H

#define PORT_EXTRAS_LEFT 181  /* where the two choices of a row are, as in func_801E698C */
#define PORT_EXTRAS_RIGHT 259
#define PORT_EXTRAS_SLIDE 0x200 /* a page turns in 8 pictures */
#define PORT_EXTRAS_SIGNS 230 /* L1 and R1, at the end of the window with the help, where no text of Config gets */

static struct {
    s32 open;  /* the second page is the one that shows, or is coming */
    s32 slide; /* how far it still has to come, or to go, of ONE */
    s32 row;
} port_extras;

#define PORT_EXTRAS_TEXT 48

/* A text of the port's in the game's code for letters. */
static u8 *port_extras_text(u8 *to, const char *from) {
    s32 i;
    for (i = 0; from[i] && i < PORT_EXTRAS_TEXT - 1; i++) {
        const char c = from[i];
        to[i] = c >= 'a' ? c - 'a' + 0x5F : c >= 'A' ? c - 'A' + 0x45 : 0x20;
    }
    to[i] = 0;
    return to;
}

static void port_extras_begin(void) {
    port_extras.open = port_extras.slide = port_extras.row = 0;
}

/* Once for each picture in which Config waits for a button. Returns 0 when its own page is to go on. */
static s32 port_extras_update(CfgContext *config, s32 repeat, s32 pressed) {
    static u8 help[PORT_EXTRAS_TEXT];
    if (!port_extras_there()) {
        return 0;
    }
    if (port_extras.slide > 0) {
        port_extras.slide -= PORT_EXTRAS_SLIDE;
        return 1;
    }
    if (port_touch_sides(pressed) & (PADL1 | PADR1)) {
        sendSpuCommand(1);
        port_extras.open = !port_extras.open;
        port_extras.slide = ONE;
        port_extras_keep();
        return 1;
    }
    if (!port_extras.open) {
        return 0;
    }
    port_extras.row = func_801F6768(repeat, port_extras_count() + 1, port_extras.row);
    func_801E58EC(1, port_extras.row);
    if (port_extras.row == 0) {
        const s32 all = port_extras_all();
        config->unk20 = port_extras_text(help, "Switch all of them at once");
        port_touch_values(3, all < 0 ? 1 : all * 2, PORT_EXTRAS_LEFT - 8, PORT_EXTRAS_RIGHT - 8);
        if ((repeat & (PADLleft | PADLright)) && all != ((repeat & PADLright) != 0)) {
            sendSpuCommand(2);
            port_extras_set_all((repeat & PADLright) != 0);
        }
    } else {
        const s32 extra = port_extras.row - 1, on = port_extras_on(extra);
        config->unk20 = port_extras_text(help, port_extras_help(extra));
        port_touch_values(2, on, PORT_EXTRAS_LEFT - 8, PORT_EXTRAS_RIGHT - 8);
        if (repeat & (on ? PADLleft : PADLright)) {
            sendSpuCommand(2);
            port_extras_set(extra, !on);
        }
    }
    if (pressed & PADRup) {
        sendSpuCommand(3);
        port_extras_keep();
        config->unk10 = 12; /* Config closes */
    }
    return 1;
}

/* While Config closes, the hand is on this page's row, not on that of the other. */
static s32 port_extras_hand(s32 row) {
    return port_extras.open ? port_extras.row : row;
}

static void *port_extras_row(void *ot, void *prim, s32 x, s32 y, const char *name, const char *left, const char *right, s32 which) {
    u8 text[PORT_EXTRAS_TEXT];
    prim = func_801F0FEC(ot, prim, x + PORT_EXTRAS_LEFT, y, port_extras_text(text, left), which == 0 ? DIALOG_COLOR_WHITE : 1);
    prim = func_801F0FEC(ot, prim, x + PORT_EXTRAS_RIGHT, y, port_extras_text(text, right), which == 1 ? DIALOG_COLOR_WHITE : 1);
    return func_801F0FEC(ot, prim, x + 24, y, port_extras_text(text, name), DIALOG_COLOR_WHITE);
}

static void *port_extras_page(void *ot, void *prim, s32 x, s32 y) {
    MenuDisplayConfig *window = &g_menuDisplayCfg;
    s32 i;
    prim = port_extras_row(ot, prim, x, y + 5, "All extras", "Original", "Enhanced", port_extras_all());
    for (i = 0; i < port_extras_count(); i++) {
        prim = port_extras_row(ot, prim, x, y + 21 + i * 16, port_extras_name(i), "OFF", "ON", port_extras_on(i));
    }
    window->iconType = ICON_NONE;
    window->iconSubType = 0;
    window->windowBackgroundRect.x = x;
    window->windowBackgroundRect.y = y;
    window->windowBackgroundRect.w = 336;
    window->windowBackgroundRect.h = 183;
    return DrawMenuWindow(ot, prim, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

/* In the place of func_801E698C, which draws Config's own page. */
static void *port_extras_draw(CfgContext *config, void *ot, void *prim, s32 x, s32 y) {
    s32 away; /* the second page, to the right */
    if (!port_extras_there()) {
        return func_801E698C(config, ot, prim, x, y);
    }
    away = g_menuEasingTable[(ONE - port_extras.slide) / 64] * 384 / ONE;
    away = port_extras.open ? 384 - away : away;
    prim = drawIcon(ot, prim, ICON_BUTTON_L1, PORT_EXTRAS_SIGNS, 11, g_menuTint[MENU_TINT_NORMAL]);
    prim = drawIcon(ot, prim, ICON_BUTTON_R1, PORT_EXTRAS_SIGNS + 16, 11, g_menuTint[MENU_TINT_NORMAL]);
    if (away > 0) {
        prim = func_801E698C(config, ot, prim, x + away - 384, y);
    }
    if (away < 384) {
        prim = port_extras_page(ot, prim, x + away, y);
    }
    return prim;
}

#endif
