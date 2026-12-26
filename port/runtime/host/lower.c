/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * What the 3DS shows on its lower screen in a room, for tests on the host, which has no such screen (port_layer_begin,
 * port_mem.h). Each layer is drawn into the video memory for a moment, read back, and what was there is put back. That is
 * slow, so nothing is drawn before somebody asks for a picture. Packets that the game itself draws stay in its picture.
 */
#include <stdlib.h>

#include <libgpu.h>

#include "../runtime.h"

#define EMPTY 0x7C1F /* a pixel that no layer has, in a colour the game doesn't use */

static unsigned short layers[PORT_LAYER_COUNT][PORT_BOTTOM_STRIP * PORT_BOTTOM_W];
static unsigned short behind[PORT_BOTTOM_STRIP * PORT_BOTTOM_W];
static int wanted, open_layer;

static RECT screen(void) {
    RECT r;
    setRECT(&r, 0, 0, PORT_BOTTOM_W, PORT_BOTTOM_STRIP); /* the game keeps palettes from line 224 on */
    return r;
}

int plat_layer_begin(int layer, const void *from, const void *to) {
    DRAWENV env;
    RECT all = screen();
    if (!wanted || from) {
        return -1;
    }
    open_layer = layer;
    StoreImage(&all, (u_long *)behind);
    ClearImage(&all, 248, 0, 248);
    SetDefDrawEnv(&env, 0, 0, PORT_BOTTOM_W, PORT_BOTTOM_STRIP);
    env.dtd = 0;
    PutDrawEnv(&env);
    return 0;
}

void plat_layer_end(void) {
    RECT all = screen();
    StoreImage(&all, (u_long *)layers[open_layer]);
    LoadImage(&all, (u_long *)behind);
}

void plat_layer_again(int layer) {
    /* every layer that is drawn here is drawn whole */
    (void)layer;
}

void plat_lower_always(void) {
    wanted = 1;
    port_map_again();
}

unsigned char *plat_lower_picture(void) {
    unsigned char *rgb = malloc(PORT_BOTTOM_W * PORT_BOTTOM_H * 3);
    int x, y, i, left, width, button;
    if (!wanted) {
        plat_lower_always();
    }
    for (y = 0; rgb && y < PORT_BOTTOM_H; y++) {
        for (x = 0; x < PORT_BOTTOM_W; x++) {
            unsigned short c = 0;
            for (i = 0; port_map_shows() && y < PORT_BOTTOM_STRIP && i < PORT_LAYER_COUNT; i++) {
                const unsigned short above = layers[i][y * PORT_BOTTOM_W + x];
                c = (above & 0x7FFF) != EMPTY ? above : c;
            }
            for (button = 0; button < PORT_BUTTON_COUNT; button++) {
                left = port_bottom_button_x(button, &width);
                if (y >= PORT_BOTTOM_STRIP && x >= left && x < left + width && port_button_shows(button)
                    && port_bottom_strip(button)) {
                    c = port_bottom_strip(button)[(y - PORT_BOTTOM_STRIP) * PORT_STRIP_W + x];
                }
            }
            for (i = 0; i < 3; i++) {
                rgb[(y * PORT_BOTTOM_W + x) * 3 + i] = (unsigned char)((c >> 5 * i & 31) << 3);
            }
        }
    }
    return rgb;
}
