/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * What the maps of a room (port_field_map.h) and of the world (port_world_map.h) on the lower screen have in common: the
 * windows, with the place above the map and the party, the time and the gil beside it, and the list that they are drawn
 * from, with the game's own windows, letters and icons.
 */
#ifndef PORT_MAP_SIDE_H
#define PORT_MAP_SIDE_H

#include "battle.h"
#include "game.h"
#include "gamestate.h"
#include "menu_tint.h"
#include "numstr.h"
#include "psxsdk/libgpu.h"
#include "ui/icon.h"
#include "ui/text.h"
#include "ui/window.h"

/* The windows: the place above the map, the party and the numbers beside it. */
#define PORT_MAP_X 0
#define PORT_MAP_Y 24
#define PORT_MAP_W 210
#define PORT_MAP_H 216
#define PORT_SIDE_X PORT_MAP_W
#define PORT_SCREEN_W 320
#define PORT_SIDE_W (PORT_SCREEN_W - PORT_MAP_W)
#define PORT_PARTY_H 132
#define PORT_MAP_FRAME 4 /* a window's frame, which nothing is drawn on */

#define PORT_MAP_PACKET 0x40 /* the longest packet of the map itself, and more */
#define PORT_MAP_RGB(r, g, b) ((u32)(r) | (u32)(g) << 8 | (u32)(b) << 16)

#define PORT_MAP_NO_PLACE -1

/* What is beside a map. A word more than its fields need would be compared too, so there are only words. */
typedef struct {
    s32 place, minutes, gil;
    s32 member[3], hp[3], max_hp[3], status[3];
} PortMapBeside;

static u32 *port_map_ot; /* the list: two entries, the first of them drawn first, and then its packets */
static u8 *port_map_at;

static void port_map_list(void) {
    port_map_ot = port_map_list_memory();
    ClearOTag(port_map_ot, 2);
    port_map_at = (u8 *)&port_map_ot[2];
}

static void port_map_flush(void) {
    port_layer_draw(port_map_ot);
    port_map_list();
}

/* Room for one more packet of the map's, whose lists are long: what there is goes off first when it is full. */
static void *port_map_packet(s32 size) {
    void *p;
    if (port_map_at + PORT_MAP_PACKET > (u8 *)port_map_ot + PORT_MAP_LIST_SIZE) {
        port_map_flush();
    }
    p = port_map_at;
    port_map_at += size;
    return p;
}

static void port_map_triangle(s32 entry, u32 colour, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2) {
    POLY_F3 *p = port_map_packet(sizeof *p);
    *(u32 *)&p->r0 = colour;
    setlen(p, 4);
    setcode(p, 0x20);
    setXY3(p, x0, y0, x1, y1, x2, y2);
    addPrim(&port_map_ot[entry], p);
}

static void port_map_line(s32 entry, u32 colour, s32 x0, s32 y0, s32 x1, s32 y1) {
    LINE_F2 *p = port_map_packet(sizeof *p);
    *(u32 *)&p->r0 = colour;
    setLineF2(p);
    setXY2(p, x0, y0, x1, y1);
    addPrim(&port_map_ot[entry], p);
}

/* From here on nothing is drawn outside of that part of the screen. */
static void port_map_area(s32 x, s32 y, s32 w, s32 h) {
    DR_AREA *area = port_map_packet(sizeof *area);
    RECT inside;
    setRECT(&inside, x, y, w, h);
    SetDrawArea(area, &inside);
    addPrim(port_map_ot, area);
    port_map_flush();
}

/* Nor on the frame of the map's window. */
static void port_map_clip(void) {
    port_map_area(PORT_MAP_X + PORT_MAP_FRAME, PORT_MAP_Y + PORT_MAP_FRAME, PORT_MAP_W - 2 * PORT_MAP_FRAME,
                  PORT_MAP_H - 2 * PORT_MAP_FRAME);
}

static void port_map_window(s32 x, s32 y, s32 w, s32 h) {
    RECT r;
    setRECT(&r, x, y, w, h);
    port_map_at = (u8 *)func_8002B898(port_map_ot, (DR_AREA *)port_map_at, &r, g_menuTint[MENU_TINT_NORMAL]);
    /* The background's pattern repeats, so it can be drawn in slices: PSY-Z then needs 32 lines of it, not all. */
    for (; h > 0; h -= 32) {
        r.h = h < 32 ? h : 32;
        port_map_at = (u8 *)func_8002B8BC(port_map_ot, (DR_AREA *)port_map_at, &r, g_menuTint[MENU_TINT_NORMAL], 0);
        r.y += 32;
    }
}

static void port_map_text(s32 x, s32 y, u8 *text, s32 colour) {
    u8 decoded[256];
    decodeMessage(text, decoded, -1);
    port_map_at = (u8 *)drawDecodedText((P_TAG *)&port_map_ot[1], (TSPRT *)port_map_at, x, y, decoded, colour);
}

static void port_map_digits(s32 x, s32 y, u8 *text, s32 colour) {
    port_map_at = func_8002C56C(&port_map_ot[1], port_map_at, x, y, text, colour);
}

/* A number right-aligned in so many of the menu's digits, and at least the last `least` of them. */
static void port_map_number(s32 x, s32 y, u32 value, s32 digits, s32 least, s32 colour) {
    u8 text[12];
    s32 i;
    for (i = digits - 1; i >= 0; i--, value /= 10) {
        if (value == 0 && i < digits - least) {
            break;
        }
        text[i] = g_numberFormat.digits[0] + value % 10;
    }
    text[digits] = 0;
    port_map_digits(x + (i + 1) * 8, y, &text[i + 1], colour);
}

/* One of the labels that the menus draw in the colour of the text beside them. */
static void port_map_label(s32 x, s32 y, s32 icon, s32 colour) {
    port_map_at = drawIconClut(&port_map_ot[1], port_map_at, icon, x, y, g_menuTint[MENU_TINT_NORMAL], colour * 64 + 2);
}

static void port_map_icon(s32 x, s32 y, s32 icon) {
    port_map_at = drawIcon(&port_map_ot[1], port_map_at, icon, x, y, g_menuTint[MENU_TINT_NORMAL]);
}

static void port_map_windows(void) {
    port_map_window(0, 0, PORT_SCREEN_W, PORT_MAP_Y);
    port_map_window(PORT_MAP_X, PORT_MAP_Y, PORT_MAP_W, PORT_MAP_H);
    port_map_flush();
    port_map_window(PORT_SIDE_X, PORT_MAP_Y, PORT_SIDE_W, PORT_PARTY_H);
    port_map_window(PORT_SIDE_X, PORT_MAP_Y + PORT_PARTY_H, PORT_SIDE_W, PORT_MAP_H - PORT_PARTY_H);
    port_map_flush();
}

static void port_map_beside(const PortMapBeside *shown) {
    s32 i;
    static u8 slash[] = {0x2C, 0}, colon[] = {0x2D, 0}; /* the game's codes for the two */
    const s32 x = PORT_SIDE_X + 8, bottom = PORT_MAP_Y + PORT_PARTY_H;
    if (shown->place != PORT_MAP_NO_PLACE) {
        port_map_text(8, 6, port_place_name(shown->place), DIALOG_COLOR_WHITE);
    }
    port_map_flush();
    for (i = 0; i < 3; i++) {
        const s32 y = PORT_MAP_Y + 8 + i * 40;
        if (shown->member[i] != PARTY_SLOT_EMPTY) {
            /* the main menu's colours: func_801F5150 and func_801F3FB4 */
            const s32 colour = shown->hp[i] <= 0                     ? DIALOG_COLOR_GRAY
                               : shown->status[i] & 0xFE             ? 5
                               : shown->hp[i] < shown->max_hp[i] / 4 ? DIALOG_COLOR_YELLOW
                                                                     : DIALOG_COLOR_WHITE;
            port_map_text(x, y, getCharName(shown->member[i]), colour);
            port_map_number(x + 20, y + 16, shown->hp[i], 4, 1, colour);
            port_map_digits(x + 53, y + 16, slash, colour);
            port_map_number(x + 62, y + 16, shown->max_hp[i], 4, 1, colour);
            port_map_label(x, y + 16, ICON_HP_YELLOW, colour);
        }
    }
    port_map_flush();
    port_map_label(x, bottom + 10, ICON_PLAY, DIALOG_COLOR_WHITE);
    port_map_number(x + 32, bottom + 10, shown->minutes / 60, 3, 1, DIALOG_COLOR_WHITE);
    port_map_digits(x + 56, bottom + 10, colon, DIALOG_COLOR_WHITE);
    port_map_number(x + 62, bottom + 10, shown->minutes % 60, 2, 2, DIALOG_COLOR_WHITE);
    port_map_number(x, bottom + 32, shown->gil, 8, 1, DIALOG_COLOR_WHITE);
    port_map_icon(x + 66, bottom + 32, ICON_GIL);
    port_map_flush();
}

/* What is said about an autosave, below the gil. It is in the layer that moves, so that the map isn't drawn again for it. */
static void port_map_note(s32 says) {
    static const char *const lines[][2] = {[PORT_SAYS_FAILED] = {"Autosave", "failed"}, [PORT_SAYS_SAVING] = {"Saving...", ""}};
    u8 text[16];
    s32 i;
    if (says == PORT_SAYS_NOTHING) {
        return;
    }
    port_map_area(PORT_SIDE_X, PORT_MAP_Y, PORT_SIDE_W, PORT_MAP_H);
    for (i = 0; i < 2; i++) {
        port_map_text(PORT_SIDE_X + 8, PORT_MAP_Y + PORT_PARTY_H + 53 + i * 13, port_letters(text, lines[says][i]),
                      says == PORT_SAYS_FAILED ? DIALOG_COLOR_YELLOW : DIALOG_COLOR_WHITE);
    }
    port_map_flush();
}

/* The button for three times the speed, where it is below a battle's windows too. */
#define PORT_MAP_SPEED_X 264
#define PORT_MAP_SPEED_Y 217
#define PORT_MAP_SPEED_W 52
#define PORT_MAP_SPEED_H 22

static void port_map_speed(s32 speed) {
    u8 text[8];
    if (speed == PORT_SPEED_NO_BUTTON) {
        return;
    }
    port_map_area(PORT_SIDE_X, PORT_MAP_Y, PORT_SIDE_W, PORT_MAP_H);
    port_map_window(PORT_MAP_SPEED_X, PORT_MAP_SPEED_Y, PORT_MAP_SPEED_W, PORT_MAP_SPEED_H);
    port_map_text(PORT_MAP_SPEED_X + 18, PORT_MAP_SPEED_Y + 6, port_letters(text, speed == PORT_SPEED_FAST ? "3x" : "1x"),
                  speed == PORT_SPEED_FAST ? DIALOG_COLOR_YELLOW : DIALOG_COLOR_WHITE);
    port_map_flush();
}

static s32 port_map_same(const s32 *a, const s32 *b, s32 words) {
    s32 i;
    for (i = 0; i < words; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

static void port_map_beside_now(PortMapBeside *now, s32 place) {
    s32 i;
    now->place = place;
    now->minutes = g_gameState.mainData.playTimeSeconds / 60;
    now->gil = g_gameState.mainData.partyLockFlag & PARTY_LOCK_LOCKED ? g_gameState.mainData.party.dreamGil
                                                                      : g_gameState.mainData.party.gil;
    for (i = 0; i < 3; i++) {
        const s32 member = g_gameState.mainData.party.partyMembers[i];
        now->member[i] = member;
        now->hp[i] = member != PARTY_SLOT_EMPTY ? g_gameState.chars[member].currentHp : 0;
        now->status[i] = member != PARTY_SLOT_EMPTY ? g_gameState.chars[member].statusFlags : 0;
        now->max_hp[i] = member != PARTY_SLOT_EMPTY ? g_battleChars.chars[i].maxHp : 0;
    }
}

#endif
