/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The title on two screens: its picture is on the upper one, and its lines are on the lower one, each in a window that is large
 * enough to tap. What opens from them, the lists of saves, is on the lower screen alone, as every menu is, and the upper
 * one keeps the picture, dimmed. The build includes this in its copy of src/menu/menusav/menusav.c (port/config/patches.txt).
 * Without a lower screen the title is drawn as in the original.
 */
#ifndef PORT_TITLE_H
#define PORT_TITLE_H

#define PORT_TITLE_X 60
#define PORT_TITLE_W 200
#define PORT_TITLE_H 44
#define PORT_TITLE_PITCH 56
#define PORT_TITLE_SCREEN_W 320
#define PORT_TITLE_SCREEN_H 216 /* the strip with Log is below */
#define PORT_TITLE_ART_Y 39     /* the picture has 145 lines of the screen's 224: in the middle, without the lines below it */

static s32 port_title_row_y(s32 row) {
    const s32 rows = port_autosave_rows();
    return (PORT_TITLE_SCREEN_H - rows * PORT_TITLE_PITCH + PORT_TITLE_PITCH - PORT_TITLE_H) / 2 + row * PORT_TITLE_PITCH;
}


static void port_title_row(const SaveMenuCtx *ctx, s32 row) {
    u32 *ot = port_map_list_memory();
    void *prim = &ot[2];
    u8 *text = row == PORT_AUTOSAVE_ROW ? port_autosave_label : GetSaveMenuLabel(row ? SAVE_TEXT_CONTINUE : SAVE_TEXT_NEW_GAME);
    const s32 y = port_title_row_y(row), x = PORT_TITLE_X + (PORT_TITLE_W - (s32)getFirstLineWidth(text)) / 2;
    s32 h;
    RECT r;
    ClearOTag(ot, 2);
    if (row == ctx->titleCursor) {
        prim = drawIcon(&ot[1], prim, ICON_CHOICE_CURSOR, x - 28, y + 19, g_menuTint[MENU_TINT_NORMAL]);
    }
    prim = func_801F0FEC(&ot[1], prim, x, y + 16, text, row == 1 && !ctx->anyCardReady ? DIALOG_COLOR_GRAY : DIALOG_COLOR_WHITE);
    setRECT(&r, PORT_TITLE_X, y, PORT_TITLE_W, PORT_TITLE_H);
    prim = func_8002B898(ot, prim, &r, g_menuTint[MENU_TINT_NORMAL]);
    for (h = PORT_TITLE_H; h > 0; h -= 32) { /* the background in slices, as in port_map_window (port_map_side.h) */
        r.h = h < 32 ? h : 32;
        prim = func_8002B8BC(ot, prim, &r, g_menuTint[MENU_TINT_NORMAL], 0);
        r.y += 32;
    }
    port_layer_draw(ot);
}

/* Once for each picture of the title and of what opens from it, before anything of it is drawn. */
static void port_title_picture(const SaveMenuCtx *ctx) {
    static s32 was[4];
    s32 now[4], row, again;
    if (ctx->isLoading != 1) {
        return;
    }
    again = port_title_now(ctx->layout == SAVE_MENU_LAYOUT_TITLE);
    if (!port_title_below()) {
        return;
    }
    if (again) { /* another layer may be left over from the game before */
        port_layer_again(PORT_LAYER_STILL);
        port_layer_again(PORT_LAYER_MOVING);
        if (port_layer_begin(PORT_LAYER_MOVING, NULL, NULL) == 0) {
            port_layer_end();
        }
    }
    now[0] = ctx->titleCursor;
    now[1] = ctx->brightness;
    now[2] = ctx->anyCardReady;
    now[3] = port_autosave_rows();
    for (row = 0; row < 4; row++) {
        again |= now[row] != was[row];
        was[row] = now[row];
    }
    if (again && port_layer_begin(PORT_LAYER_STILL, NULL, NULL) == 0) {
        const s32 brightness = g_menuBrightness;
        setMenuBrightness(ctx->brightness);
        for (row = 0; ctx->brightness > 0 && row < port_autosave_rows(); row++) {
            port_title_row(ctx, row);
        }
        setMenuBrightness(brightness);
        port_layer_end();
    }
}

/* The stylus on the lines: the hand goes to the one under it, and lifting it there confirms. Returns the buttons with that. */
static s32 port_title_touch(SaveMenuCtx *ctx, s32 fresh) {
    s32 x, y, row, touch;
    port_touch_claim();
    touch = port_touch_picture(&x, &y);
    x = x * PORT_TITLE_SCREEN_W / 384;
    for (row = 0; touch != PORT_TOUCH_NONE && row < port_autosave_rows(); row++) {
        const s32 top = port_title_row_y(row);
        if (x >= PORT_TITLE_X && x < PORT_TITLE_X + PORT_TITLE_W && y >= top && y < top + PORT_TITLE_H) {
            if (ctx->titleCursor != row) {
                sendSpuCommand(1);
                ctx->titleCursor = row;
            }
            return touch == PORT_TOUCH_TAP ? fresh | PADRdown : fresh;
        }
    }
    return fresh;
}

#endif
