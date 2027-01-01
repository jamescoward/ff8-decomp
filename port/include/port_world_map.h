/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The lower screen on the world map: the game's own full map with what that marks, and beside it what the room's map has
 * (port_field_map.h). The build includes this in its copy of the world map's loop, src/world/we_object0.c
 * (port/config/patches.txt). The map's picture and the player's arrows stay in the video memory all the time, for the
 * small maps, so there is nothing to load.
 *
 * Like the room's map this only reads the game's memory, but for what the game's own test of a place changes, which is put
 * back. One layer has what stays, the other the player, the vehicles, and the piece of the map under the player, since
 * the arrow is see-through.
 *
 * What is drawn follows func_8009B954, func_8009C8E0, func_8009D214, func_8009D688 and func_800AB540.
 */
#ifndef PORT_WORLD_MAP_H
#define PORT_WORLD_MAP_H

#include "port_map_side.h"
#include "port_speed.h"

/* The game's picture is 256 by 192, and this is 25 of 32 of that. */
#define PORT_WORLD_W 200
#define PORT_WORLD_H 150
#define PORT_WORLD_X (PORT_MAP_X + (PORT_MAP_W - PORT_WORLD_W) / 2)
#define PORT_WORLD_Y (PORT_MAP_Y + (PORT_MAP_H - PORT_WORLD_H) / 2)
#define PORT_WORLD_PLACES 128
#define PORT_WORLD_DIALOGS 13 /* D_800C526C has so many slots */
#define PORT_WORLD_LOOKS 4 /* so many places for each picture, to see whether the player knows them by now */
#define PORT_WORLD_ARROW 20 /* no part of the player's arrows is farther away */
#define PORT_WORLD_LIGHT 0x1C /* the arrow and the vehicles go through 8 steps of light, 4 vblanks each */

/* The first layer comes in steps, a picture for each, since PSY-Z has to decode the textures of all of it when the world
 * comes up. The upper screen is still nearly black then. */
enum { PORT_WORLD_STEP_WINDOWS, PORT_WORLD_STEP_NUMBERS, PORT_WORLD_STEP_MAP };

typedef struct {
    s32 step;
    u32 places[PORT_WORLD_PLACES / 32]; /* a bit for each that is marked */
    PortMapBeside beside;
} PortWorldShown;

typedef struct {
    s32 x, y, looks, camera; /* looks: where the player does, and camera: the camera, or -1 when that isn't marked */
    s32 light;
    DVECTOR vehicles[3]; /* on the game's picture, -1 for none */
    s32 says, speed;
} PortWorldPlayer;

static s32 port_world_places(void) {
    const s32 count = ((s32)D_800C9880->length - 4) / (s32)sizeof(Entry12);
    return count < PORT_WORLD_PLACES ? count : PORT_WORLD_PLACES;
}

/* Whether the full map would mark the place, as collectActiveKeyEntries finds out: it has the world's script say which
 * place is there. */
static s32 port_world_known(const Entry12 *place) {
    const s32 x = D_800C4DA0, y = D_800C4DA4, answer = D_800C97A4;
    const u8 random0 = D_800C4FD3, random1 = D_800C4FD4;
    u8 key = 0;
    s32 known;
    if (*((u8 *)D_800C9728 + D_800C9728[place->key]) == 0) {
        return 0;
    }
    D_800C4DA0 = place->val0 >> 1;
    D_800C4DA4 = place->val1 >> 1;
    known = func_800BEDF0(&key) != 0 && key == place->key;
    D_800C4DA0 = x;
    D_800C4DA4 = y;
    D_800C97A4 = answer;
    D_800C4FD3 = random0;
    D_800C4FD4 = random1;
    return known;
}

/* A few places for each picture. The map changes once all have been looked at. */
static void port_world_look(PortWorldShown *now) {
    static u32 found[PORT_WORLD_PLACES / 32], places[PORT_WORLD_PLACES / 32];
    static s32 next;
    s32 i, looks;
    for (looks = 0; looks < PORT_WORLD_LOOKS && next < port_world_places(); looks++, next++) {
        if (port_world_known(&D_800C9880->entries[next])) {
            found[next / 32] |= 1u << next % 32;
        }
    }
    for (i = 0; i < PORT_WORLD_PLACES / 32; i++) {
        if (next >= port_world_places()) {
            places[i] = found[i];
            found[i] = 0;
        }
        now->places[i] = places[i];
    }
    if (next >= port_world_places()) {
        next = 0;
    }
}

static void port_world_picture(void) {
    POLY_FT4 *p = port_map_packet(sizeof *p);
    setPolyFT4(p);
    setRGB0(p, 0x80, 0x80, 0x80);
    setXYWH(p, PORT_WORLD_X, PORT_WORLD_Y, PORT_WORLD_W, PORT_WORLD_H);
    setUV4(p, 0, 0, 0xFF, 0, 0, 0xBF, 0xFF, 0xBF);
    p->clut = getClut(0x340, 0xE9);
    p->tpage = 0xC;
    addPrim(&port_map_ot[0], p);
}

static void port_world_mark(s32 x, s32 y, u32 colour) {
    TILE *tile = port_map_packet(sizeof *tile);
    *(u32 *)&tile->r0 = colour;
    setTile(tile);
    setXY0(tile, PORT_WORLD_X + x * PORT_WORLD_W / 256, PORT_WORLD_Y + y * PORT_WORLD_H / 192);
    setWH(tile, 2, 2);
    addPrim(&port_map_ot[1], tile);
}

static void port_world_ground(const PortWorldShown *shown) {
    s32 i;
    port_world_picture();
    for (i = 0; i < port_world_places(); i++) {
        if (shown->places[i / 32] >> i % 32 & 1) {
            port_world_mark(D_800C9880->entries[i].val0, D_800C9880->entries[i].val1, PORT_MAP_RGB(200, 200, 0));
        }
    }
    port_map_flush();
}

/* The first layer. */
static void port_world_draw(const PortWorldShown *shown) {
    const s32 brightness = g_menuBrightness;
    if (port_layer_begin(PORT_LAYER_STILL, NULL, NULL) != 0) {
        return;
    }
    setMenuBrightness(0x1000);
    port_map_list();
    port_map_windows();
    if (shown->step >= PORT_WORLD_STEP_NUMBERS) {
        port_map_beside(&shown->beside);
    }
    setMenuBrightness(brightness);
    if (shown->step >= PORT_WORLD_STEP_MAP) {
        port_world_ground(shown);
    }
    port_layer_end();
}

/* One of the two arrows of func_800AB540: its corners before it is turned, and its picture. */
typedef struct {
    s8 x, y;
    u8 u, v;
    u16 tpage, clut;
} PortWorldArrow;

static void port_world_arrow(const PortWorldPlayer *player, const PortWorldArrow *arrow, s32 angle, s32 light, s32 through) {
    POLY_FT4 *p = port_map_packet(sizeof *p);
    DVECTOR at[4];
    SVECTOR turn;
    MATRIX m;
    s32 i;
    turn.vx = turn.vy = 0;
    turn.vz = angle;
    RotMatrix(&turn, &m);
    for (i = 0; i < 4; i++) {
        const s32 x = arrow->x + (i & 1) * 15, y = arrow->y + (i >> 1) * 15;
        at[i].vx = player->x + ((m.m[0][0] * x + m.m[0][1] * y) >> 12);
        at[i].vy = player->y + ((m.m[1][0] * x + m.m[1][1] * y) >> 12);
    }
    setPolyFT4(p);
    setSemiTrans(p, through);
    setRGB0(p, light, light, light);
    setXY4(p, at[0].vx, at[0].vy, at[1].vx, at[1].vy, at[2].vx, at[2].vy, at[3].vx, at[3].vy);
    setUVWH(p, arrow->u, arrow->v, 15, 15);
    p->tpage = arrow->tpage;
    p->clut = arrow->clut;
    addPrim(&port_map_ot[0], p);
}

/* The second layer. */
static void port_world_draw_player(const PortWorldShown *shown, const PortWorldPlayer *player) {
    static const PortWorldArrow camera = {-13, -8, 0xC0, 0x90, 0x0D, 0x383C}, looks = {-1, -1, 0xF0, 0x70, 0x2D, 0x383B};
    const s32 bright = player->light * 8 - 0x80;
    s32 i, x0 = player->x - PORT_WORLD_ARROW, y0 = player->y - PORT_WORLD_ARROW, x1 = x0 + 2 * PORT_WORLD_ARROW,
           y1 = y0 + 2 * PORT_WORLD_ARROW;
    if (port_layer_begin(PORT_LAYER_MOVING, NULL, NULL) != 0) {
        return;
    }
    port_map_list();
    port_map_note(player->says);
    port_map_speed(player->speed);
    x0 = x0 > PORT_WORLD_X ? x0 : PORT_WORLD_X;
    y0 = y0 > PORT_WORLD_Y ? y0 : PORT_WORLD_Y;
    x1 = x1 < PORT_WORLD_X + PORT_WORLD_W ? x1 : PORT_WORLD_X + PORT_WORLD_W;
    y1 = y1 < PORT_WORLD_Y + PORT_WORLD_H ? y1 : PORT_WORLD_Y + PORT_WORLD_H;
    port_map_area(x0, y0, x1 - x0, y1 - y0);
    port_world_ground(shown);
    port_map_clip();
    if (player->camera >= 0) {
        port_world_arrow(player, &camera, player->camera, (ABS(bright) >> 1) + 0x40, 0);
        port_map_flush();
    }
    port_world_arrow(player, &looks, player->looks, 0x80, 1);
    port_map_flush();
    for (i = 0; i < 3; i++) {
        if (player->vehicles[i].vx >= 0) {
            port_world_mark(player->vehicles[i].vx, player->vehicles[i].vy,
                            PORT_MAP_RGB((0x80 - player->light * 8) & 0xF8, 0, 0));
        }
    }
    port_map_flush();
    port_layer_end();
}

/* The Ragnarok or the Garden lands or takes off, and the camera leaves the player for that. */
static s32 port_world_scene(void) {
    const s32 state = D_800D23D8.header[0];
    return state == 5 || state == 6 || state == 8 || state == 9;
}

/* A script of the world has a window open, or the player moves the hand over the full map. */
static s32 port_world_own_pace(void) {
    s32 i;
    for (i = 0; i < PORT_WORLD_DIALOGS && D_800C526C[i].field00 == -1; i++) {
    }
    return i < PORT_WORLD_DIALOGS || D_800D23D8.header[0] == 12 || port_speed_countdown();
}

/* Once for each picture of the world map. */
static void port_world_map(void) {
    static PortWorldShown was;
    static PortWorldPlayer was_player;
    const s32 scene = D_800D23D8.header[0];
    const s32 across = (D_800C9868.vx + 0x60000) & 0x3FFFF, down = (D_800C9868.vy + 0x48000 + 0x30000) % 0x30000;
    const s32 place = D_800D228C[func_800A5E40(D_800C9868.vx, D_800C9868.vy)];
    PortWorldShown now;
    PortWorldPlayer player;
    s32 again;
    port_speed_world(port_world_own_pace());
    if (!port_world_shown(!port_world_scene(), &again)) {
        return;
    }
    if (scene != 12) { /* in the full map the script's places are the pointer's */
        port_world_look(&now);
    } else {
        now = was;
    }
    port_map_beside_now(&now.beside, place ? place : PORT_MAP_NO_PLACE); /* the sea has a name of question marks */
    now.step = again ? 0 : was.step < PORT_WORLD_STEP_MAP ? was.step + 1 : was.step;
    if (again || !port_map_same((const s32 *)&now, (const s32 *)&was, sizeof now / sizeof(s32))) {
        port_world_draw(&now);
        was = now;
        again = 1;
    }
    if (now.step < PORT_WORLD_STEP_MAP) {
        if (now.step == 0 && port_layer_begin(PORT_LAYER_MOVING, NULL, NULL) == 0) {
            port_layer_end(); /* what a room or a battle left there goes */
        }
        return;
    }
    player.x = PORT_WORLD_X + (across >> 4) * PORT_WORLD_W / 0x4000;
    player.y = PORT_WORLD_Y + (down >> 4) * PORT_WORLD_H / 0x3000;
    player.looks = (D_800D2390.tail.vy - 0x600) & 0xFF0;
    player.camera = (u32)(scene - 1) >= 4 ? (D_800C9770[1].vy + 0x400) & 0xFF0 : -1;
    func_8009D760(player.vehicles);
    player.light = D_800D23D0 & PORT_WORLD_LIGHT;
    player.says = port_map_says();
    player.speed = port_speed_button();
    if (again || !port_map_same((const s32 *)&player, (const s32 *)&was_player, sizeof player / sizeof(s32))) {
        port_world_draw_player(&now, &player);
        was_player = player;
    }
}

#endif
