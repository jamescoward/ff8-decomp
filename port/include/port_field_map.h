/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The lower screen while the player walks: the room's floor seen from above with its exits, the player on it, and the
 * place, the party, the time and the gil beside it. The build includes this in its copy of the field's loop,
 * src/field/fe_object1.c (port/config/patches.txt). It only reads the game's memory, and draws with the game's own
 * windows, letters and icons into two layers of the lower screen (port_layer_begin, port_mem.h): one that stays as it is
 * while the player walks, and one for the player's arrow. Each is made again only when something in it has changed.
 *
 * Turning the map as the camera looks, and an arrow for the player, follow ff9-3ds port/game/field_map.c
 * (https://github.com/maurizi/ff9-3ds, commit c38de6b), GPL-3.0-or-later.
 */
#ifndef PORT_FIELD_MAP_H
#define PORT_FIELD_MAP_H

#include "battle.h"
#include "field.h"
#include "field/fe_object1.h"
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
#define PORT_MAP_H 192
#define PORT_SIDE_X PORT_MAP_W
#define PORT_SCREEN_W 320
#define PORT_SIDE_W (PORT_SCREEN_W - PORT_MAP_W)
#define PORT_PARTY_H 132
#define PORT_MAP_FRAME 4   /* a window's frame, which nothing is drawn on */
#define PORT_MAP_MARGIN 14 /* around the floor, in the map's window */

#define PORT_MAP_TITLE_ROOM 75 /* the field that the title and Game Over run in */

#define PORT_MAP_LIST_SIZE 0x1000
#define PORT_MAP_PACKET 0x40     /* the longest packet of the map itself, and more */
#define PORT_MAP_TRIANGLES 0x400 /* the largest room has half as many */
#define PORT_MAP_HEIGHTS 64      /* the floor is drawn in so many steps from the lowest triangle to the highest */

typedef struct {
    s32 right_x, right_y, up_x, up_y; /* the map's right and up on the room's floor, 4096 for 1 */
    s32 mid_u, mid_v, scale;          /* what is in the middle, and pixels for each unit of the room, 65536 for 1 */
} PortMapView;

/* What the first layer shows. A word more than its fields need would be compared too, so there are only words. */
typedef struct {
    s32 room, exits, place, minutes, gil; /* exits: a number made of where they are, or 0 when they don't show */
    s32 right_x, right_y;
    s32 member[3], hp[3], max_hp[3], status[3];
} PortMapShown;

typedef struct {
    s32 drawn, x, y, direction;
} PortMapPlayer;

static u32 *port_map_ot; /* the list: two entries, the first of them drawn first, and then its packets */
static u8 *port_map_at;

static u8 port_map_part[PORT_MAP_TRIANGLES]; /* the triangles of the floor that the map shows */

static void port_map_list(void) {
    static void *memory;
    port_map_ot = port_list_memory(&memory, PORT_MAP_LIST_SIZE);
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

static s32 port_map_root(u32 value) {
    u32 root = 0, bit = 1 << 15;
    for (; bit; bit >>= 1) {
        if ((root + bit) * (root + bit) <= value) {
            root += bit;
        }
    }
    return root;
}

/* The map is turned so that its right is the picture's right, and what is farther up in the picture is farther up on it.
 * The two rooms' cameras don't turn, and the one that a movie brings doesn't count. */
static void port_map_turn(PortMapView *map) {
    const MATRIX *m = &(*g_fieldViews)[g_fieldContext.unk1A6 != 0].m;
    const s32 up_x = m->m[2][0] - m->m[1][0], up_y = m->m[2][1] - m->m[1][1]; /* away from the camera, or up */
    s32 x = m->m[0][0], y = m->m[0][1], length = port_map_root(x * x + y * y);
    if (length < 0x400) { /* the camera lies on its side */
        x = up_y;
        y = -up_x;
        length = port_map_root(x * x + y * y);
    }
    if (length == 0) {
        x = length = 1;
        y = 0;
    }
    map->right_x = x * 4096 / length;
    map->right_y = y * 4096 / length;
    map->up_x = -map->right_y;
    map->up_y = map->right_x;
    if ((map->up_x >> 4) * up_x + (map->up_y >> 4) * up_y < 0) {
        map->up_x = -map->up_x;
        map->up_y = -map->up_y;
    }
}

static s32 port_map_x(const PortMapView *map, s32 x, s32 y) {
    const s32 u = (map->right_x * x + map->right_y * y) >> 12;
    return PORT_MAP_X + PORT_MAP_W / 2 + (((u - map->mid_u) * map->scale) >> 16);
}

static s32 port_map_y(const PortMapView *map, s32 x, s32 y) {
    const s32 v = (map->up_x * x + map->up_y * y) >> 12;
    return PORT_MAP_Y + PORT_MAP_H / 2 - (((v - map->mid_v) * map->scale) >> 16);
}

static s32 port_map_triangles(void) {
    const s32 count = (*g_fieldWalkmesh)->count;
    return count < PORT_MAP_TRIANGLES ? count : PORT_MAP_TRIANGLES;
}

/* A room's floor can have parts that aren't connected: behind an exit, on another storey, or for somebody else. The map
 * shows the one that the player is on. */
static void port_map_connected(s32 from) {
    static u16 open[PORT_MAP_TRIANGLES];
    const s32 triangles = port_map_triangles();
    s32 i, count = 0;
    for (i = 0; i < triangles; i++) {
        port_map_part[i] = from >= triangles; /* all of it, when the player isn't on it */
    }
    if (from < triangles) {
        port_map_part[from] = 1;
        open[count++] = from;
    }
    while (count) {
        const u16 *next = g_fieldWalkmeshAdjacency[open[--count]].neighbor;
        for (i = 0; i < 3; i++) {
            if (next[i] < triangles && !port_map_part[next[i]]) {
                port_map_part[next[i]] = 1;
                open[count++] = next[i];
            }
        }
    }
}

/* Fits the floor into the window. */
static void port_map_fit(PortMapView *map) {
    const s32 triangles = port_map_triangles();
    s32 i, u, v, u0 = 0x7FFFFFFF, u1 = -0x7FFFFFFF, v0 = 0x7FFFFFFF, v1 = -0x7FFFFFFF, across, up;
    for (i = 0; i < triangles * 3; i++) {
        const SVert *p = &g_fieldWalkmeshVerts[i];
        if (!port_map_part[i / 3]) {
            continue;
        }
        u = (map->right_x * p->sx + map->right_y * p->sy) >> 12;
        v = (map->up_x * p->sx + map->up_y * p->sy) >> 12;
        u0 = u < u0 ? u : u0;
        u1 = u > u1 ? u : u1;
        v0 = v < v0 ? v : v0;
        v1 = v > v1 ? v : v1;
    }
    map->mid_u = (u0 + u1) / 2;
    map->mid_v = (v0 + v1) / 2;
    across = ((PORT_MAP_W - 2 * PORT_MAP_MARGIN) << 16) / (u1 > u0 ? u1 - u0 : 1);
    up = ((PORT_MAP_H - 2 * PORT_MAP_MARGIN) << 16) / (v1 > v0 ? v1 - v0 : 1);
    map->scale = across < up ? across : up;
}

#define PORT_MAP_RGB(r, g, b) ((u32)(r) | (u32)(g) << 8 | (u32)(b) << 16)
#define PORT_MAP_EXIT PORT_MAP_RGB(232, 200, 56)

/* The floor, the lowest parts first, so that a bridge lies over what is below it. Higher parts are a little lighter.
 * The edges that no other triangle shares are drawn as lines. */
static void port_map_floor(const PortMapView *map) {
    static u16 first[PORT_MAP_HEIGHTS], next[PORT_MAP_TRIANGLES]; /* the triangles of each step, 0 after the last, or 1 more */
    const s32 triangles = port_map_triangles();
    s32 i, j, step, z0 = 0x7FFFFFFF, z1 = -0x7FFFFFFF;
    for (i = 0; i < triangles * 3; i++) {
        const s32 z = g_fieldWalkmeshVerts[i].sz;
        if (port_map_part[i / 3]) {
            z0 = z < z0 ? z : z0;
            z1 = z > z1 ? z : z1;
        }
    }
    for (step = 0; step < PORT_MAP_HEIGHTS; step++) {
        first[step] = 0;
    }
    for (i = 0; i < triangles; i++) {
        const SVert *v = &g_fieldWalkmeshVerts[i * 3];
        if (port_map_part[i]) {
            step = (v[0].sz + v[1].sz + v[2].sz - 3 * z0) * PORT_MAP_HEIGHTS / (3 * (z1 - z0) + 1);
            next[i] = first[step];
            first[step] = i + 1;
        }
    }
    for (step = 0; step < PORT_MAP_HEIGHTS; step++) {
        const s32 light = z1 - z0 >= 64 ? step / 2 : PORT_MAP_HEIGHTS / 4; /* a flat floor has one colour */
        const u32 colour = PORT_MAP_RGB(72 + light, 84 + light, 104 + light);
        for (i = first[step]; i; i = next[i - 1]) {
            const SVert *v = &g_fieldWalkmeshVerts[(i - 1) * 3];
            s32 x[3], y[3];
            for (j = 0; j < 3; j++) {
                x[j] = port_map_x(map, v[j].sx, v[j].sy);
                y[j] = port_map_y(map, v[j].sx, v[j].sy);
            }
            port_map_triangle(0, colour, x[0], y[0], x[1], y[1], x[2], y[2]);
            for (j = 0; j < 3; j++) {
                if (g_fieldWalkmeshAdjacency[i - 1].neighbor[j] == 0xFFFF) {
                    port_map_line(1, PORT_MAP_RGB(176, 184, 200), x[j], y[j], x[(j + 1) % 3], y[(j + 1) % 3]);
                }
            }
        }
        if (first[step]) {
            port_map_flush();
        }
    }
}

/* Whether a point of the map is on the floor that shows, or so many pixels beside a triangle of it. */
static s32 port_map_on_floor(const PortMapView *map, s32 x, s32 y) {
    const s32 triangles = port_map_triangles(), beside = 6;
    s32 i, j;
    for (i = 0; i < triangles; i++) {
        s32 x0 = 0x7FFF, x1 = -0x7FFF, y0 = 0x7FFF, y1 = -0x7FFF;
        for (j = 0; port_map_part[i] && j < 3; j++) {
            const SVert *v = &g_fieldWalkmeshVerts[i * 3 + j];
            const s32 at_x = port_map_x(map, v->sx, v->sy), at_y = port_map_y(map, v->sx, v->sy);
            x0 = at_x < x0 ? at_x : x0;
            x1 = at_x > x1 ? at_x : x1;
            y0 = at_y < y0 ? at_y : y0;
            y1 = at_y > y1 ? at_y : y1;
        }
        if (x >= x0 - beside && x <= x1 + beside && y >= y0 - beside && y <= y1 + beside) {
            return 1;
        }
    }
    return 0;
}

/* A bar where each exit is that the room itself knows of, and a dot where a script says that there is one
 * (opHandler_PREMAPJUMP), for the game to read the room behind it ahead. A script can make others without saying so. */
static void port_map_exits(const PortMapView *map) {
    const FieldGateway *g = g_curFieldInfo->gateways;
    s32 i;
    for (i = 0; i < 12; i++, g++) {
        s32 x0, y0, x1, y1, dx, dy, length;
        if (g->fieldId == FIELD_GATEWAY_UNUSED) {
            continue;
        }
        x0 = port_map_x(map, g->x0, g->y0);
        y0 = port_map_y(map, g->x0, g->y0);
        if (g->spawnTriIdx == FIELD_GATEWAY_NO_TRIANGLE) {
            if (!port_map_on_floor(map, x0, y0)) {
                continue;
            }
            port_map_triangle(0, PORT_MAP_EXIT, x0 - 4, y0, x0, y0 - 4, x0 + 4, y0);
            port_map_triangle(0, PORT_MAP_EXIT, x0 - 4, y0, x0 + 4, y0, x0, y0 + 4);
            continue;
        }
        x1 = port_map_x(map, g->x1, g->y1);
        y1 = port_map_y(map, g->x1, g->y1);
        if (!port_map_on_floor(map, x0, y0) && !port_map_on_floor(map, (x0 + x1) / 2, (y0 + y1) / 2)
            && !port_map_on_floor(map, x1, y1)) {
            continue; /* it belongs to a part that doesn't show */
        }
        dx = x1 - x0;
        dy = y1 - y0;
        length = port_map_root(dx * dx + dy * dy);
        if (length == 0) {
            dx = length = 1;
        }
        dx = dx * 32 / length; /* two pixels to each side, 16 for 1 */
        dy = dy * 32 / length;
        port_map_triangle(0, PORT_MAP_EXIT, x0 + (dy >> 4), y0 - (dx >> 4), x1 + (dy >> 4), y1 - (dx >> 4),
                          x0 - (dy >> 4), y0 + (dx >> 4));
        port_map_triangle(0, PORT_MAP_EXIT, x1 + (dy >> 4), y1 - (dx >> 4), x1 - (dy >> 4), y1 + (dx >> 4),
                          x0 - (dy >> 4), y0 + (dx >> 4));
    }
}

/* From here on nothing is drawn on the frame of the map's window, or outside of it. */
static void port_map_clip(void) {
    DR_AREA *area = port_map_packet(sizeof *area);
    RECT inside;
    setRECT(&inside, PORT_MAP_X + PORT_MAP_FRAME, PORT_MAP_Y + PORT_MAP_FRAME, PORT_MAP_W - 2 * PORT_MAP_FRAME,
            PORT_MAP_H - 2 * PORT_MAP_FRAME);
    SetDrawArea(area, &inside);
    addPrim(port_map_ot, area);
    port_map_flush();
}

/* A script puts its exits among the others when it gets to it, some pictures after the room has come up. */
static s32 port_map_exits_now(void) {
    const FieldGateway *g = g_curFieldInfo->gateways;
    u32 sum = 1;
    s32 i;
    for (i = 0; i < 12; i++, g++) {
        if (g->fieldId != FIELD_GATEWAY_UNUSED) {
            sum = sum * 31 + g->fieldId + g->spawnTriIdx + (g->x0 << 8) + g->y0;
        }
    }
    return sum ? sum : 1;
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

static void port_map_beside(const PortMapShown *shown) {
    s32 i;
    static u8 slash[] = {0x2C, 0}, colon[] = {0x2D, 0}; /* the game's codes for the two */
    const s32 x = PORT_SIDE_X + 8, bottom = PORT_MAP_Y + PORT_PARTY_H;
    port_map_text(8, 6, port_place_name(shown->place), DIALOG_COLOR_WHITE);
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

/* The first layer. */
static void port_map_draw(PortMapView *map, const PortMapShown *shown) {
    const s32 brightness = g_menuBrightness;
    if (port_layer_begin(PORT_LAYER_STILL, NULL, NULL) != 0) {
        return;
    }
    setMenuBrightness(0x1000);
    port_map_list();
    port_map_window(0, 0, PORT_SCREEN_W, PORT_MAP_Y);
    port_map_window(PORT_MAP_X, PORT_MAP_Y, PORT_MAP_W, PORT_MAP_H);
    port_map_flush();
    port_map_window(PORT_SIDE_X, PORT_MAP_Y, PORT_SIDE_W, PORT_PARTY_H);
    port_map_window(PORT_SIDE_X, PORT_MAP_Y + PORT_PARTY_H, PORT_SIDE_W, PORT_MAP_H - PORT_PARTY_H);
    port_map_flush();
    port_map_beside(shown);
    setMenuBrightness(brightness);

    port_map_clip();
    port_map_floor(map);
    if (shown->exits) {
        port_map_exits(map);
        port_map_flush();
    }
    port_layer_end();
}

static s32 port_map_sin(s32 direction) {
    /* a quarter of a turn in 16 steps, of 32 each; the direction has 256 */
    static const u8 quarter[17] = {0, 3, 6, 9, 12, 15, 18, 20, 23, 25, 27, 28, 30, 31, 31, 32, 32};
    const s32 step = direction >> 2 & 63;
    return step < 16 ? quarter[step] : step < 32 ? quarter[32 - step] : step < 48 ? -quarter[step - 32] : -quarter[64 - step];
}

/* The second layer: an arrow that points where the player looks. Direction 0 is against the room's y, and 64 along x. */
static void port_map_draw_player(const PortMapView *map, const PortMapPlayer *player) {
    const s32 x = port_map_sin(player->direction), y = -port_map_sin(player->direction + 64);
    const s32 dx = (map->right_x * x + map->right_y * y) >> 12, dy = -((map->up_x * x + map->up_y * y) >> 12);
    s32 outer;
    if (port_layer_begin(PORT_LAYER_MOVING, NULL, NULL) != 0) {
        return;
    }
    port_map_list();
    port_map_clip();
    for (outer = 0; player->drawn && outer < 2; outer++) { /* what is added later to an entry is drawn first: the dark edge */
        const s32 tip = 8 + outer * 3, back = 6 + outer * 2, side = 6 + outer * 2, notch = 2 + outer;
        const u32 colour = outer ? PORT_MAP_RGB(16, 16, 24) : PORT_MAP_RGB(248, 248, 248);
        const s32 tip_x = player->x + dx * tip / 32, tip_y = player->y + dy * tip / 32;
        const s32 notch_x = player->x - dx * notch / 32, notch_y = player->y - dy * notch / 32;
        port_map_triangle(0, colour, tip_x, tip_y, player->x + (-dx * back - dy * side) / 32,
                          player->y + (-dy * back + dx * side) / 32, notch_x, notch_y);
        port_map_triangle(0, colour, tip_x, tip_y, player->x + (-dx * back + dy * side) / 32,
                          player->y + (-dy * back - dx * side) / 32, notch_x, notch_y);
    }
    port_map_flush();
    port_layer_end();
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

/* Once for each picture of the field. */
static void port_field_map(void) {
    static PortMapView map;
    static PortMapShown was;
    static PortMapPlayer was_player;
    PortMapShown now;
    PortMapPlayer player;
    PortMapView view;
    const Actor *actor;
    s32 i, again;
    const s32 walks = g_fieldContext.unk015 == 0 && g_fieldContext.userControlOff == 0;
    const s32 no_room = g_fieldContext.entityIndex[0] == 0xFF || g_curFieldId == PORT_MAP_TITLE_ROOM || func_800BE274() != 0;
    if (!port_field_shown(g_curFieldId, walks, no_room, &again)) {
        return;
    }
    actor = &g_fieldActors[g_fieldContext.entityIndex[0]];
    port_map_turn(&view);
    now.room = g_curFieldId;
    now.exits = port_map_show_exits ? port_map_exits_now() : 0;
    now.place = g_gameState.locationId;
    now.minutes = g_gameState.mainData.playTimeSeconds / 60;
    now.gil = g_gameState.mainData.partyLockFlag & PARTY_LOCK_LOCKED ? g_gameState.mainData.party.dreamGil
                                                                     : g_gameState.mainData.party.gil;
    now.right_x = view.right_x;
    now.right_y = view.right_y;
    for (i = 0; i < 3; i++) {
        const s32 member = g_gameState.mainData.party.partyMembers[i];
        now.member[i] = member;
        now.hp[i] = member != PARTY_SLOT_EMPTY ? g_gameState.chars[member].currentHp : 0;
        now.status[i] = member != PARTY_SLOT_EMPTY ? g_gameState.chars[member].statusFlags : 0;
        now.max_hp[i] = member != PARTY_SLOT_EMPTY ? g_battleChars.chars[i].maxHp : 0;
    }
    /* The player has gone to another part, by a ladder or a lift. A scene can also put them out of sight for a while. */
    again |= now.room != was.room || (walks && actor->triIdx < port_map_triangles() && !port_map_part[actor->triIdx]);
    if (again) {
        port_map_connected(actor->triIdx);
    }
    if (again || !port_map_same((const s32 *)&now, (const s32 *)&was, sizeof now / sizeof(s32))) {
        port_map_fit(&view);
        map = view;
        port_map_draw(&map, &now);
        was = now;
        again = 1;
    }
    player.drawn = g_fieldContext.hideActors == 0;
    player.x = port_map_x(&map, actor->posX / 4096, actor->posY / 4096);
    player.y = port_map_y(&map, actor->posX / 4096, actor->posY / 4096);
    player.direction = actor->facingDirection & ~3;
    if (again || !port_map_same((const s32 *)&player, (const s32 *)&was_player, sizeof player / sizeof(s32))) {
        port_map_draw_player(&map, &player);
        was_player = player;
    }
}

#endif
