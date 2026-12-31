/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * What the 3DS shows on its lower screen in a room or a battle, for tests on the host, which has no such screen
 * (port_layer_begin, port_mem.h). Each layer is drawn into the video memory for a moment, read back, and what was there is put back. That is
 * slow, so nothing is drawn before somebody asks for a picture. Packets that the game itself draws stay in its picture.
 */
#include <stdlib.h>
#include <string.h>

#include <libgpu.h>
#include <psyz/video.h>

#include "../runtime.h"

#define DRAWN 0x8000 /* the bit that the GPU is told to set in what it draws, and that an empty layer hasn't */

static unsigned short layers[PORT_LAYER_COUNT][PORT_UPPER_H * PORT_UPPER_W];
static unsigned short behind[PORT_UPPER_H * PORT_UPPER_W];
static unsigned char *between; /* its picture when it is wide: 3 bytes for each pixel */
static int wanted, open_layer, open_now;
static DRAWENV before;

static RECT screen(int layer) {
    const int upper = layer == PORT_LAYER_UPPER;
    RECT r;
    if (layer == PORT_LAYER_BETWEEN) {
        /* In the buffer that isn't shown: a fade reads the other one. */
        setRECT(&r, before.clip.x < PORT_BETWEEN_W ? 0 : PORT_BETWEEN_W, 0, PORT_BETWEEN_W, PORT_BETWEEN_H);
        return r;
    }
    /* the game keeps palettes from line 224 on: plat_layer_drew has the lower screen's last lines */
    setRECT(&r, 0, 0, upper ? PORT_UPPER_W : PORT_BOTTOM_W, upper ? PORT_UPPER_H : PORT_BOTTOM_STRIP);
    return r;
}

/* What is see-through mixes with black in a layer, as on the 3DS. */
static void mark_drawn(int on) {
    DR_STP mark;
    SetDrawStp(&mark, on);
    DrawPrim(&mark);
}

/* The map fills the lower screen, whose last lines don't fit above the palettes. So each list is drawn again beside the first picture, and so
 * many lines higher. */
enum { HIGHER = 40, FOOT_X = PORT_BOTTOM_W, FOOT_Y = PORT_BOTTOM_STRIP - HIGHER, FOOT_H = PORT_BOTTOM_H - PORT_BOTTOM_STRIP };
static unsigned short behind_foot[PORT_BOTTOM_STRIP * PORT_BOTTOM_W];
static RECT clip; /* what the layer's own packets leave of its picture, as they say it */

static void aim(int x, int y, const RECT *r) {
    u_short offset[2] = {(u_short)x, (u_short)y};
    const int top = r->y + y > 0 ? r->y + y : 0;
    RECT inside;
    DR_AREA area;
    DR_OFFSET at;
    setRECT(&inside, r->x + x, top, r->w, r->y + y + r->h - top);
    inside.h = inside.h < 0 ? 0 : inside.h > PORT_BOTTOM_STRIP - top ? PORT_BOTTOM_STRIP - top : inside.h;
    SetDrawArea(&area, &inside);
    DrawPrim(&area);
    SetDrawOffset(&at, offset);
    DrawPrim(&at);
}

static RECT foot(void) {
    RECT r;
    setRECT(&r, FOOT_X, 0, PORT_BOTTOM_W, PORT_BOTTOM_STRIP);
    return r;
}

void plat_layer_drew(void *list) {
    RECT was = clip;
    P_TAG *p;
    if (!open_now || open_layer >= PORT_LAYER_UPPER) {
        return;
    }
    for (p = list; p; p = isendprim(p) ? NULL : nextPrim(p)) {
        PSYZ_GPU_WORD *code = ((DR_AREA *)p)->code;
        if (getlen(p) == 2 && code[0] >> 24 == 0xE3) {
            const int x0 = code[0] & 0x3FF, y0 = code[0] >> 10 & 0x1FF, x1 = code[1] & 0x3FF, y1 = code[1] >> 10 & 0x1FF;
            const int top = y0 > HIGHER ? y0 - HIGHER : 0, last = y1 > HIGHER ? y1 - HIGHER : 0;
            setRECT(&clip, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
            code[0] = 0xE3000000 | (unsigned int)(x0 + FOOT_X) | (unsigned int)top << 10;
            code[1] = 0xE4000000 | (unsigned int)(x1 + FOOT_X) | (unsigned int)last << 10;
        }
    }
    aim(FOOT_X, -HIGHER, &was);
    DrawOTag(list);
    aim(0, 0, &clip);
}

int plat_layer_begin(int layer, const void *from, const void *to) {
    DRAWENV env;
    RECT all;
    if (!wanted || from) {
        return -1;
    }
    open_layer = layer;
    GetDrawEnv(&before);
    all = screen(layer);
    StoreImage(&all, (u_long *)behind);
    if (port_wide_between() || layer != PORT_LAYER_BETWEEN) {
        /* In front of the battle's own wide picture at this place, which so stays as it is. Without one this is refused or goes unseen. */
        Psyz_WideSetFrame(PSYZ_WIDE_FRAMES - 1, all.x, all.y, PORT_BETWEEN_W, PORT_BETWEEN_H);
    }
    ClearImage(&all, 0, 0, 0);
    SetDefDrawEnv(&env, all.x, all.y, all.w, all.h);
    env.dtd = 0;
    PutDrawEnv(&env);
    if (layer < PORT_LAYER_UPPER) {
        RECT beside = foot();
        StoreImage(&beside, (u_long *)behind_foot);
        ClearImage(&beside, 0, 0, 0);
        setRECT(&clip, 0, 0, PORT_BOTTOM_W, PORT_BOTTOM_H);
    }
    mark_drawn(1);
    open_now = 1;
    return 0;
}

void plat_layer_end(void) {
    RECT all = screen(open_layer);
    mark_drawn(0);
    open_now = 0;
    StoreImage(&all, (u_long *)layers[open_layer]);
    if (open_layer < PORT_LAYER_UPPER) {
        RECT last, beside = foot();
        setRECT(&last, FOOT_X, FOOT_Y, PORT_BOTTOM_W, FOOT_H);
        StoreImage(&last, (u_long *)&layers[open_layer][PORT_BOTTOM_STRIP * PORT_BOTTOM_W]);
        LoadImage(&beside, (u_long *)behind_foot);
    }
    if (open_layer == PORT_LAYER_BETWEEN) {
        free(between);
        between = Psyz_WideAllocCaptured(PSYZ_WIDE_FRAMES - 1);
    }
    LoadImage(&all, (u_long *)behind);
    Psyz_WideSetFrame(PSYZ_WIDE_FRAMES - 1, 0, 0, 0, 0);
    before.isbg = 0; /* the battle draws a layer in the middle of its picture, and goes on with that */
    PutDrawEnv(&before);
}

int plat_present_now(void) {
    return -1;
}

int plat_present_later(int layer, unsigned int vblank) {
    (void)layer;
    (void)vblank;
    return -1;
}

int plat_forget_later(void) {
    return -1;
}

int plat_between_x(void) {
    return screen(PORT_LAYER_BETWEEN).x;
}

unsigned char *plat_between_picture(int *w, int *h) {
    unsigned char *rgb = malloc(PSYZ_WIDE_W * PSYZ_WIDE_H * 3);
    int at, i;
    if (rgb && between) {
        *w = PSYZ_WIDE_W;
        *h = PSYZ_WIDE_H;
        return memcpy(rgb, between, PSYZ_WIDE_W * PSYZ_WIDE_H * 3);
    }
    for (at = 0; rgb && at < PORT_BETWEEN_W * PORT_BETWEEN_H; at++) {
        for (i = 0; i < 3; i++) {
            rgb[at * 3 + i] = (unsigned char)((layers[PORT_LAYER_BETWEEN][at] >> 5 * i & 31) << 3);
        }
    }
    *w = PORT_BETWEEN_W;
    *h = PORT_BETWEEN_H;
    return rgb;
}

int plat_layer_there(void) {
    return wanted;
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
            for (button = 0; button < PORT_BUTTON_COUNT; button++) {
                left = port_bottom_button_x(button, &width);
                if (y >= PORT_BOTTOM_STRIP && x >= left && x < left + width && port_button_shows(button)
                    && port_bottom_strip(button)) {
                    c = port_bottom_strip(button)[(y - PORT_BOTTOM_STRIP) * PORT_STRIP_W + x];
                }
            }
            if (y >= PORT_BOTTOM_STRIP && port_bottom_said(&left, &width) && x >= left && x < left + width) {
                c = port_bottom_said(&left, &width)[(y - PORT_BOTTOM_STRIP) * PORT_STRIP_W + x];
            }
            for (i = 0; i < PORT_LAYER_UPPER; i++) {
                const unsigned short above = port_layer_shows(i) ? layers[i][y * PORT_BOTTOM_W + x] : 0;
                c = above & DRAWN ? above : c;
            }
            for (i = 0; i < 3; i++) {
                rgb[(y * PORT_BOTTOM_W + x) * 3 + i] = (unsigned char)((c >> 5 * i & 31) << 3);
            }
        }
    }
    return rgb;
}

static struct {
    int x, y, w, h;
    const unsigned short *pixels;
} upper_model;

void plat_upper_model(int x, int y, int w, int h, const unsigned short *pixels) {
    upper_model.x = x;
    upper_model.y = y;
    upper_model.w = w;
    upper_model.h = h;
    upper_model.pixels = pixels;
}

unsigned char *plat_upper_picture(void) {
    unsigned char *rgb = malloc(PORT_UPPER_W * PORT_UPPER_H * 3);
    int at, i;
    if (!wanted) {
        plat_lower_always();
    }
    for (at = 0; rgb && at < PORT_UPPER_W * PORT_UPPER_H; at++) {
        const int x = at % PORT_UPPER_W - upper_model.x, y = at / PORT_UPPER_W - upper_model.y;
        unsigned short c = port_bottom.above ? layers[PORT_LAYER_UPPER][at] : 0;
        if (port_bottom.above && upper_model.pixels && x >= 0 && x < upper_model.w && y >= 0 && y < upper_model.h &&
            upper_model.pixels[y * upper_model.w + x]) {
            c = upper_model.pixels[y * upper_model.w + x];
        }
        for (i = 0; i < 3; i++) {
            rgb[at * 3 + i] = (unsigned char)((c >> 5 * i & 31) << 3);
        }
    }
    return rgb;
}
