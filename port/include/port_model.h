/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The character on the upper screen as a battle shows them, with their weapon, while a menu that is about them is on the lower one. The
 * build includes this in its copies of src/menu/menusts/menusts.c and src/menu/menushop/menushop2.c (port/config/patches.txt).
 *
 * port/runtime/model.c reads the model and draws it. Here is what is around it, with the game's windows and letters: the name of the
 * character and of the weapon above, and an empty window for the model. Only g_gameState and g_kernel are read.
 */
#ifndef PORT_MODEL_H
#define PORT_MODEL_H

#include "kernel.h"
#include "port_map_side.h"

#define PORT_MODEL_WINDOW_W 208
#define PORT_MODEL_WINDOW_X ((PORT_UPPER_W - PORT_MODEL_WINDOW_W) / 2)
#define PORT_MODEL_NAME_H 25
#define PORT_MODEL_PICTURE_X (PORT_MODEL_WINDOW_X + (PORT_MODEL_WINDOW_W - PORT_MODEL_W) / 2)
#define PORT_MODEL_PICTURE_H (PORT_UPPER_H - PORT_MODEL_NAME_H - 2 * PORT_MAP_FRAME)

/* There are only words in these, so that all of it can be compared. */
typedef struct {
    s32 brightness, character, variant, weapon;
} PortModelShown;

static void port_model_picture(const PortModelShown *s) {
    u8 *weapon = getWeaponName(s->weapon);
    port_map_list();
    port_map_window(PORT_MODEL_WINDOW_X, 0, PORT_MODEL_WINDOW_W, PORT_MODEL_NAME_H);
    port_map_window(PORT_MODEL_WINDOW_X, PORT_MODEL_NAME_H, PORT_MODEL_WINDOW_W, PORT_UPPER_H - PORT_MODEL_NAME_H);
    port_map_flush();
    port_map_text(PORT_MODEL_WINDOW_X + 10, 7, getCharName(s->character), 7);
    port_map_text(PORT_MODEL_WINDOW_X + PORT_MODEL_WINDOW_W - 10 - (s32)getFirstLineWidth(weapon), 7, weapon, 7);
    port_map_flush();
}

/* Once for each picture of the menu. weapon is one of the game's 33, not of the character's own. */
static void port_model_draw(s32 who, s32 weapon, s32 brightness) {
    static struct {
        PortModelShown shown;
        s32 ready, step; /* for tests */
    } told;
    PortModelShown now;
    if (!port_upper_shows()) {
        return;
    }
    now.brightness = brightness;
    now.character = g_gameState.chars[who].characterId;
    now.variant = g_gameState.chars[who].modelVariant;
    now.weapon = weapon;
    told.ready = port_model_show(now.character, now.variant, g_kernel.weapons[weapon].tier, PORT_MODEL_PICTURE_X, PORT_MODEL_NAME_H + PORT_MAP_FRAME,
                                 PORT_MODEL_W, PORT_MODEL_PICTURE_H, brightness);
    told.step = port_model_step();
    port_upper_tell((const int *)&told, sizeof told / 4);
    if (!port_upper_show()) {
        port_layer_again(PORT_LAYER_UPPER); /* the letters may have changed since the menu was open last */
    } else if (port_map_same((const s32 *)&now, (const s32 *)&told.shown, sizeof now / 4)) {
        return;
    }
    told.shown = now;
    if (port_layer_begin(PORT_LAYER_UPPER, NULL, NULL) == 0) {
        port_model_picture(&now);
        port_layer_end();
    }
}

#endif
