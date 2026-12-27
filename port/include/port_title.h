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

/* A new game first asks how to play, in the place of the lines, when a person plays. */
enum { PORT_NEW_GAME_ASK = 0x68 }; /* a state of the save menu, beside those in port_autosave_menu.h */
#define PORT_ASK_X 10
#define PORT_ASK_W 300
#define PORT_ASK_LINE_H 26 /* the windows with one line, above and below */
#define PORT_ASK_Y 42      /* the two choices */
#define PORT_ASK_H 58
#define PORT_ASK_PITCH 66

static const char port_ask_question[] = "How do you want to play?", port_ask_later[] = "You can change this later in Config";
static const char *const port_ask_name[2] = {"Original", "Enhanced"};
static const char *const port_ask_help[2] = {"The game as it was", "With autosaves and maps and more"};
static s32 port_asking, port_ask_choice;

/* In the place of port_autosave_title, as the title begins. */
static s32 port_title_begin(void) {
    port_asking = 0;
    return port_autosave_title();
}

/* The state that NEW GAME goes to. */
static s32 port_new_game(void) {
    if (!port_extras_asks()) {
        return SAVE_MENU_START_NEW_GAME;
    }
    sendSpuCommand(2);
    port_asking = 1;
    port_ask_choice = port_extras_chosen();
    port_touch_ask(1);
    return PORT_NEW_GAME_ASK;
}

/* The question's own state. Returns the next one. */
static s32 port_ask_update(SaveMenuCtx *ctx, s32 repeat, s32 fresh) {
    s32 x, y, row, touch;
    port_touch_claim();
    touch = port_touch_picture(&x, &y);
    for (row = 0; touch != PORT_TOUCH_NONE && row < 2; row++) {
        const s32 top = PORT_ASK_Y + row * PORT_ASK_PITCH;
        if (y >= top && y < top + PORT_ASK_H) {
            if (port_ask_choice != row) {
                sendSpuCommand(1);
                port_ask_choice = row;
            }
            fresh |= touch == PORT_TOUCH_TAP ? PADRdown : 0;
        }
    }
    port_ask_choice = func_801F6768(repeat, 2, port_ask_choice);
    if (fresh & PADRup) {
        sendSpuCommand(3);
        port_asking = 0;
        port_touch_ask(0);
        return SAVE_MENU_TITLE_INPUT;
    }
    if (fresh & PADRdown) {
        port_touch_ask(0);
        port_extras_answer(port_ask_choice);
        return SAVE_MENU_START_NEW_GAME;
    }
    return PORT_NEW_GAME_ASK;
}

/* A line in the middle of a screen that is so wide, with the hand before it when it is the chosen one. */
static void *port_ask_text(void *ot, void *prim, s32 width, s32 y, const char *line, s32 hand) {
    u8 text[48];
    const s32 x = (width - (s32)getFirstLineWidth(port_letters(text, line))) / 2;
    if (hand) {
        prim = drawIcon(ot, prim, ICON_CHOICE_CURSOR, x - 28, y + 3, g_menuTint[MENU_TINT_NORMAL]);
    }
    return func_801F0FEC(ot, prim, x, y, text, DIALOG_COLOR_WHITE);
}

/* On the PS1's one picture, below the title's, as its lines are there. */
static void *port_ask_draw(void *ot, void *prim) {
    s32 row;
    prim = port_ask_text(ot, prim, 384, 147, port_ask_question, 0);
    for (row = 0; row < 2; row++) {
        prim = port_ask_text(ot, prim, 384, 164 + row * 16, port_ask_name[row], row == port_ask_choice);
    }
    prim = port_ask_text(ot, prim, 384, 197, port_ask_help[port_ask_choice], 0);
    return port_ask_text(ot, prim, 384, 211, port_ask_later, 0);
}

/* A window on the lower screen with one line or two. */
static void port_title_window(s32 x, s32 y, s32 w, s32 height, u32 *ot, void *prim) {
    s32 h;
    RECT r;
    setRECT(&r, x, y, w, height);
    prim = func_8002B898(ot, prim, &r, g_menuTint[MENU_TINT_NORMAL]);
    for (h = height; h > 0; h -= 32) { /* the background in slices, as in port_map_window (port_map_side.h) */
        r.h = h < 32 ? h : 32;
        prim = func_8002B8BC(ot, prim, &r, g_menuTint[MENU_TINT_NORMAL], 0);
        r.y += 32;
    }
    port_layer_draw(ot);
}

static void port_ask_window(s32 y, s32 height, s32 hand, const char *first, const char *second) {
    u32 *ot = port_map_list_memory();
    void *prim = &ot[2];
    ClearOTag(ot, 2);
    prim = port_ask_text(&ot[1], prim, PORT_TITLE_SCREEN_W, y + (second ? 13 : 8), first, hand);
    if (second) {
        prim = port_ask_text(&ot[1], prim, PORT_TITLE_SCREEN_W, y + 33, second, 0);
    }
    port_title_window(PORT_ASK_X, y, PORT_ASK_W, height, ot, prim);
}

static void port_ask_below(void) {
    s32 row;
    port_ask_window(PORT_ASK_Y - PORT_ASK_LINE_H - 8, PORT_ASK_LINE_H, 0, port_ask_question, NULL);
    for (row = 0; row < 2; row++) {
        port_ask_window(PORT_ASK_Y + row * PORT_ASK_PITCH, PORT_ASK_H, row == port_ask_choice, port_ask_name[row], port_ask_help[row]);
    }
    port_ask_window(PORT_ASK_Y + 2 * PORT_ASK_PITCH, PORT_ASK_LINE_H, 0, port_ask_later, NULL);
}

static s32 port_title_row_y(s32 row) {
    const s32 rows = port_autosave_rows();
    return (PORT_TITLE_SCREEN_H - rows * PORT_TITLE_PITCH + PORT_TITLE_PITCH - PORT_TITLE_H) / 2 + row * PORT_TITLE_PITCH;
}

static void port_title_row(const SaveMenuCtx *ctx, s32 row) {
    u32 *ot = port_map_list_memory();
    void *prim = &ot[2];
    u8 *text = row == PORT_AUTOSAVE_ROW ? port_autosave_label : GetSaveMenuLabel(row ? SAVE_TEXT_CONTINUE : SAVE_TEXT_NEW_GAME);
    const s32 y = port_title_row_y(row), x = PORT_TITLE_X + (PORT_TITLE_W - (s32)getFirstLineWidth(text)) / 2;
    ClearOTag(ot, 2);
    if (row == ctx->titleCursor) {
        prim = drawIcon(&ot[1], prim, ICON_CHOICE_CURSOR, x - 28, y + 19, g_menuTint[MENU_TINT_NORMAL]);
    }
    prim = func_801F0FEC(&ot[1], prim, x, y + 16, text, row == 1 && !ctx->anyCardReady ? DIALOG_COLOR_GRAY : DIALOG_COLOR_WHITE);
    port_title_window(PORT_TITLE_X, y, PORT_TITLE_W, PORT_TITLE_H, ot, prim);
}

/* Once for each picture of the title and of what opens from it, before anything of it is drawn. */
static void port_title_picture(const SaveMenuCtx *ctx) {
    static s32 was[5];
    s32 now[5], row, again;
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
    now[4] = port_asking * (1 + port_ask_choice);
    for (row = 0; row < 5; row++) {
        again |= now[row] != was[row];
        was[row] = now[row];
    }
    if (again && port_layer_begin(PORT_LAYER_STILL, NULL, NULL) == 0) {
        const s32 brightness = g_menuBrightness;
        setMenuBrightness(ctx->brightness);
        if (port_asking && ctx->brightness > 0) {
            port_ask_below();
        }
        for (row = 0; !port_asking && ctx->brightness > 0 && row < port_autosave_rows(); row++) {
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
