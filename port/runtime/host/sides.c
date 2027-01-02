/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The 3DS's upper screen, for tests on the host, which has none: the game's picture in the middle of 400 by 240 pixels, and the soft
 * sides around it (port/runtime/sides.c). The 3DS's GPU makes them in PSY-Z (UpdateSides in its 3ds_gpu.c). This is the same sum
 * in floats, written from its description, so that the two can be compared.
 *
 *   --screens FROM-TO:FILE   write the upper screen at each of these vblanks to FILE, one binary PPM after another
 */
#include <stdio.h>
#include <stdlib.h>

#include <libgpu.h>
#include <psyz/video.h>

#include "../runtime.h"

enum { SCREEN_W = 400, SCREEN_H = 240, SMALL_W = 64, SMALL_H = 32 };
#define PACE 3.0f /* of 255 a vblank */
#define BEFORE 90 /* so many vblanks earlier it begins, since the sides follow what was there before */

typedef float Small[SMALL_H][SMALL_W][3];

static FILE *file;
static unsigned int first, last;
static int inner, outer, cut;
static int picture_w = 320, picture_h = 224;

int plat_screens_open(const char *arg) {
    int used = 0;
    if (sscanf(arg, "%u-%u:%n", &first, &last, &used) != 2 || !used || !arg[used] || last < first) {
        return -1;
    }
    file = fopen(arg + used, "wb");
    return file ? 0 : -1;
}

void plat_sides(int beside, int at_edge, int at_once) {
    inner = beside;
    outer = at_edge;
    cut |= at_once;
}

void plat_upper_area(int *x, int *y, int *w, int *h) {
    *w = picture_w < SCREEN_W ? picture_w : SCREEN_W;
    *h = picture_h < SCREEN_H ? picture_h : SCREEN_H;
    *x = (SCREEN_W - *w) / 2;
    *y = (SCREEN_H - *h) / 2;
}

static int limit(int v, int size) {
    return v < 0 ? 0 : v >= size ? size - 1 : v;
}

static float at_most(float v, float most) {
    return v < most ? v : most;
}

static float at_least(float v, float least) {
    return v > least ? v : least;
}

/* Each of the small picture's pixels is the average of the part of the large one that it stands for. */
static void shrink(Small to, const unsigned char *rgb, int w, int h) {
    int x, y, i, j, c;
    for (y = 0; y < SMALL_H; y++) {
        for (x = 0; x < SMALL_W; x++) {
            const int x0 = x * w / SMALL_W, x1 = (x + 1) * w / SMALL_W, y0 = y * h / SMALL_H, y1 = (y + 1) * h / SMALL_H;
            for (c = 0; c < 3; c++) {
                float sum = 0;
                for (j = y0; j < y1; j++) {
                    for (i = x0; i < x1; i++) {
                        sum += rgb[(j * w + i) * 3 + c];
                    }
                }
                to[y][x][c] = sum / (float)((x1 - x0) * (y1 - y0));
            }
        }
    }
}

static void blur(Small to, Small from, int down) {
    static const float across[] = {64, 53, 36, 20, 9, 3}, along[] = {64, 45, 16, 3};
    const float *bell = down ? along : across;
    const int n = down ? 4 : 6;
    int x, y, c, i;
    for (y = 0; y < SMALL_H; y++) {
        for (x = 0; x < SMALL_W; x++) {
            for (c = 0; c < 3; c++) {
                float sum = 0, weights = 0;
                for (i = 0; i < 4 * n; i++) {
                    /* each weight is for a pair: 2k and 2k + 1 to one side, and the same to the other */
                    const int k = i / 4, away = (k * 2 + (i & 1)) * (i & 2 ? -1 : 1);
                    sum += bell[k] * (down ? from[limit(y + away, SMALL_H)][x][c] : from[y][limit(x + away, SMALL_W)][c]);
                    weights += bell[k];
                }
                to[y][x][c] = sum / weights;
            }
        }
    }
}

static float between(Small from, float u, float v, int c) {
    const float x = at_least(u - 0.5f, 0), y = at_least(v - 0.5f, 0);
    const int x0 = limit((int)x, SMALL_W), y0 = limit((int)y, SMALL_H), x1 = limit(x0 + 1, SMALL_W), y1 = limit(y0 + 1, SMALL_H);
    const float right = x - (float)x0, below = y - (float)y0;
    return (from[y0][x0][c] * (1 - right) + from[y0][x1][c] * right) * (1 - below) +
           (from[y1][x0][c] * (1 - right) + from[y1][x1][c] * right) * below;
}

/* How far outside of the picture, and which place in it that shows. */
static int outside(int at, int size, int *mirrored) {
    *mirrored = at < 0 ? -1 - at : at >= size ? 2 * size - 1 - at : at;
    return at < 0 ? -at : at >= size ? at - size + 1 : 0;
}

void plat_screens_vsync(void) {
    static Small now, spare, shown;
    static unsigned char screen[SCREEN_H][SCREEN_W][3];
    static int there;
    int w, h, x, y, c, left, top, pw, ph;
    unsigned char *rgb;
    if (!file || port_script_vblank() + BEFORE < first || port_script_vblank() > last) {
        return;
    }
    rgb = port_smooth_shows() ? plat_between_picture(&w, &h) : NULL;
    if (!rgb && (rgb = Psyz_WideAllocCaptured(-1)) != NULL) {
        w = PSYZ_WIDE_W;
        h = PSYZ_WIDE_H;
    }
    if (!rgb) {
        rgb = Psyz_VideoAllocCapturedFrame(&w, &h);
    }
    if (!rgb) {
        return;
    }
    picture_w = w;
    picture_h = h;
    plat_upper_area(&left, &top, &pw, &ph);
    if (!inner && !outer) {
        there = 0;
    } else {
        shrink(now, rgb, w, h);
        blur(spare, now, 0);
        blur(now, spare, 1);
        for (y = 0; y < SMALL_H; y++) {
            for (x = 0; x < SMALL_W; x++) {
                for (c = 0; c < 3; c++) {
                    const float goal = now[y][x][c], old = shown[y][x][c];
                    float v = goal;
                    if (there && !cut) {
                        v = at_least(at_most(goal, old + PACE), old - PACE);
                        v = at_least(at_most(v, goal * 1.25f + PACE), goal * 0.75f - PACE);
                    }
                    shown[y][x][c] = v;
                }
            }
        }
        there = 1;
    }
    cut = 0;
    for (y = 0; y < SCREEN_H; y++) {
        for (x = 0; x < SCREEN_W; x++) {
            int mx, my;
            const int dx = outside(x - left, pw, &mx), dy = outside(y - top, ph, &my);
            /* the brightness goes from the one to the other in straight lines */
            const float share_x = left ? (float)dx / (float)left : 0, share_y = top ? (float)dy / (float)top : 0;
            const float share = dx && dy ? at_least(share_x, share_y) : share_x + share_y;
            const float light = ((float)inner + (float)(outer - inner) * share) / 255;
            for (c = 0; c < 3; c++) {
                screen[y][x][c] = !dx && !dy ? rgb[((y - top) * h / ph * w + (x - left) * w / pw) * 3 + c]
                                  : there    ? (unsigned char)(light * between(shown, ((float)mx + 0.5f) * SMALL_W / (float)pw,
                                                                               ((float)my + 0.5f) * SMALL_H / (float)ph, c))
                                             : 0;
            }
        }
    }
    free(rgb);
    if (port_script_vblank() < first) {
        return;
    }
    fprintf(file, "P6\n%d %d\n255\n", SCREEN_W, SCREEN_H);
    fwrite(screen, 1, sizeof screen, file);
    fflush(file);
}

/* For --black-check: the picture that was shown last, as black.c gets it on the 3DS. Nothing can be hidden here. */
int plat_upper_seen(PortUpper *out) {
    static const PortUpper nothing;
    DISPENV env;
    unsigned char *rgb;
    int w, h, x, y, count = 0;
    *out = nothing;
    if (!port_black_counts || port_sides_film_plays()) { /* PSY-Z's captures of 24-bit pictures can crash here */
        return -1;
    }
    rgb = Psyz_WideAllocCaptured(-1);
    w = PSYZ_WIDE_W;
    h = PSYZ_WIDE_H;
    if (!rgb && !(rgb = Psyz_VideoAllocCapturedFrame(&w, &h))) {
        return -1;
    }
    GetDispEnv(&env);
    out->x = env.disp.x;
    out->y = env.disp.y;
    for (x = w / 16; x < w; x += w / 8) {
        for (y = 8; y < h; y += 16, count++) {
            const unsigned char *p = &rgb[(y * w + x) * 3];
            const int light = p[0] > p[1] ? p[0] > p[2] ? p[0] : p[2] : p[1] > p[2] ? p[1] : p[2];
            out->most = light > out->most ? light : out->most;
            out->mean += light;
        }
    }
    free(rgb);
    if (!count) {
        return -1;
    }
    out->mean /= count;
    return 0;
}

void plat_upper_hide(void) {}

int plat_upper_memory_black(void) {
    return -1;
}

void plat_upper_lose(int how) {
    (void)how;
}
