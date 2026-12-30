/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Battles in widescreen (port/README.md, "Widescreen battles"): the scene is drawn 400 by 240, one pixel for one, with the PS1's
 * picture of 320 by 216 in its middle.
 *
 * PSY-Z draws each of the battle's two pictures as the middle of a larger one (Psyz_WideSetFrame), so whatever the game puts
 * past its edges shows there, and the PS1's picture stays as it is for all that reads the video memory. What ends at the old
 * edges only because the picture did is carried on here, a primitive at a time (wide_prim): the middle never changes.
 *
 * How washes and copies of the screen are told and carried on follows ff9-3ds port/psx/wide.c
 * (https://github.com/maurizi/ff9-3ds, commit c7566b9), GPL-3.0-or-later.
 */
#include <libgpu.h>
#include <psyz/video.h>

#include "runtime.h"

int port_wide_on, port_wide_beside, port_wide_above;

#define W PORT_BETWEEN_W
#define H PORT_BETWEEN_H
#define LEFT (-(PSYZ_WIDE_W - W) / 2) /* the larger picture's edges, as the PS1's picture counts */
#define TOP (-(PSYZ_WIDE_H - H) / 2)
#define RIGHT (W - LEFT)
#define BOTTOM (H - TOP)
#define WASH 8 /* pixels: what is smaller and touches the edge does so by chance, like a star */
#define SEMI 0x02
#define TEXTURED 0x04
#define FOURTH 0x08 /* of a polygon's corners */
#define SHADED 0x10

static int wide_now, wide_before; /* the picture that is drawn, and the one before it */

/* An upright rectangle, or a quad. The corners are in the order of a POLY_FT4, and count from the PS1's picture. */
typedef struct {
    int x[4], y[4], u[4], v[4];
    uint32_t color[4];
} Quad;

static int signed_11(uint32_t value) {
    return (int)((value & 0x7FF) ^ 0x400) - 0x400;
}

static uint32_t pack(int x, int y) {
    return (uint32_t)y << 16 | ((uint32_t)x & 0xFFFF);
}

/* A flat rectangle, blended or not. */
static void fill(const PsyzWideDraw *draw, uint32_t color, int semi, int x0, int y0, int x1, int y1) {
    u_long words[3];
    if (x0 < x1 && y0 < y1) {
        words[0] = (color & 0xFFFFFF) | (0x60u | (semi ? SEMI : 0)) << 24;
        words[1] = pack(x0 + draw->x - draw->offset_x, y0 + draw->y - draw->offset_y);
        words[2] = pack(x1 - x0, y1 - y0);
        Psyz_WidePrim(words, 3);
    }
}

/* Whether an upright rectangle from a to b, along one axis, is one that goes on past the edge at 0, or at size. */
static int over_start(int a, int b) {
    return a <= 0 && b > 0 && (a < 0 || b - a >= WASH);
}

static int over_end(int a, int b, int size) {
    return b >= size && a < size && (b > size || b - a >= WASH);
}

/* A wash or a flash: what reaches the old edge goes on to the new one. */
static int wash(const PsyzWideDraw *draw, uint32_t color, int semi, int x0, int y0, int x1, int y1) {
    const int l = over_start(x0, x1), r = over_end(x0, x1, W), t = over_start(y0, y1), b = over_end(y0, y1, H);
    if (!l && !r && !t && !b) {
        return 0;
    }
    fill(draw, color, semi, l && x0 > LEFT ? LEFT : x0, t && y0 > TOP ? TOP : y0, r && x1 < RIGHT ? RIGHT : x1,
         b && y1 < BOTTOM ? BOTTOM : y1);
    return 1;
}

/* Has the rectangle's left, right, top and bottom edge at x[0], x[1], y[0] and y[1], or returns 0 when it is a quad of another kind.
 * at says which of the four corners is at the left and top, the right and top, and so on. */
static int upright(const Quad *q, int x[2], int y[2], int at[4]) {
    int i, seen = 0;
    x[0] = x[1] = q->x[0];
    y[0] = y[1] = q->y[0];
    for (i = 1; i < 4; i++) {
        x[0] = q->x[i] < x[0] ? q->x[i] : x[0];
        x[1] = q->x[i] > x[1] ? q->x[i] : x[1];
        y[0] = q->y[i] < y[0] ? q->y[i] : y[0];
        y[1] = q->y[i] > y[1] ? q->y[i] : y[1];
    }
    if (x[0] == x[1] || y[0] == y[1]) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        const int right = q->x[i] == x[1], low = q->y[i] == y[1];
        if ((!right && q->x[i] != x[0]) || (!low && q->y[i] != y[0])) {
            return 0;
        }
        at[low * 2 + right] = i;
        seen |= 1 << (low * 2 + right);
    }
    return seen == 15;
}

/* A shaded rectangle at the edge: beside it go strips in the colors of its corners. */
static void shaded_wash(const PsyzWideDraw *draw, const Quad *q, int semi) {
    int x[2], y[2], at[4], xs[4], ys[4], i, j, k;
    if (!upright(q, x, y, at)) {
        return;
    }
    xs[0] = over_start(x[0], x[1]) && x[0] > LEFT ? LEFT : x[0];
    xs[1] = x[0];
    xs[2] = x[1];
    xs[3] = over_end(x[0], x[1], W) && x[1] < RIGHT ? RIGHT : x[1];
    ys[0] = over_start(y[0], y[1]) && y[0] > TOP ? TOP : y[0];
    ys[1] = y[0];
    ys[2] = y[1];
    ys[3] = over_end(y[0], y[1], H) && y[1] < BOTTOM ? BOTTOM : y[1];
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            u_long words[8];
            if ((i == 1 && j == 1) || xs[i] == xs[i + 1] || ys[j] == ys[j + 1]) {
                continue;
            }
            for (k = 0; k < 4; k++) {
                const int cx = i + (k & 1), cy = j + (k >> 1);
                words[k * 2] = q->color[at[(cy >= 2) * 2 + (cx >= 2)]] & 0xFFFFFF;
                words[k * 2 + 1] = pack(xs[cx] + draw->x - draw->offset_x, ys[cy] + draw->y - draw->offset_y);
            }
            words[0] |= (0x38u | (semi ? SEMI : 0)) << 24;
            Psyz_WidePrim(words, 8);
        }
    }
}

/* The battle's picture that a place in the video memory is in, or -1. */
static int picture_at(int x, int y) {
    return y < 0 || y >= H || x < 0 || x >= 2 * W ? -1 : x / W;
}

/* A part of the last picture, or of this one, that is drawn again up to the old edge: beside it goes what the larger picture has there, at the
 * same scale. */
static void copy(const Quad *q, int semi, unsigned int tpage) {
    const int page_x = (int)(tpage & 15) * 64, page_y = (int)(tpage & 0x10) * 16;
    int x[2], y[2], at[4], xs[4], ys[4], i, j, k, n = 0, from;
    float du, dv;
    PsyzWideVertex v[8 * 4];
    if (!upright(q, x, y, at) || q->u[at[0]] != q->u[at[2]] || q->u[at[1]] != q->u[at[3]] || q->v[at[0]] != q->v[at[1]] ||
        q->v[at[2]] != q->v[at[3]]) {
        return;
    }
    from = picture_at(page_x + (q->u[at[0]] + q->u[at[1]]) / 2, page_y + (q->v[at[0]] + q->v[at[2]]) / 2);
    if (from < 0) {
        return;
    }
    xs[0] = over_start(x[0], x[1]) && x[0] > LEFT ? LEFT : x[0];
    xs[1] = x[0];
    xs[2] = x[1];
    xs[3] = over_end(x[0], x[1], W) && x[1] < RIGHT ? RIGHT : x[1];
    ys[0] = over_start(y[0], y[1]) && y[0] > TOP ? TOP : y[0];
    ys[1] = y[0];
    ys[2] = y[1];
    ys[3] = over_end(y[0], y[1], H) && y[1] < BOTTOM ? BOTTOM : y[1];
    du = (float)(q->u[at[1]] - q->u[at[0]]) / (float)(x[1] - x[0]);
    dv = (float)(q->v[at[2]] - q->v[at[0]]) / (float)(y[1] - y[0]);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            if ((i == 1 && j == 1) || xs[i] == xs[i + 1] || ys[j] == ys[j + 1]) {
                continue;
            }
            for (k = 0; k < 4; k++) {
                const int cx = i + (k & 1), cy = j + (k >> 1);
                const uint32_t color = q->color[at[(cy >= 2) * 2 + (cx >= 2)]];
                v[n].x = (float)xs[cx];
                v[n].y = (float)ys[cy];
                v[n].u = (float)(page_x - from * W + q->u[at[0]]) + (float)(xs[cx] - x[0]) * du;
                v[n].v = (float)(page_y + q->v[at[0]]) + (float)(ys[cy] - y[0]) * dv;
                v[n].r = (unsigned char)color;
                v[n].g = (unsigned char)(color >> 8);
                v[n].b = (unsigned char)(color >> 16);
                n++;
            }
        }
    }
    if (n) {
        Psyz_WideQuads(from, v, n / 4, semi ? PSYZ_WIDE_BLEND | (int)(tpage >> 5 & 3) : 0);
    }
}

/* PSY-Z calls this before it draws a primitive to the larger picture. */
static int wide_prim(const u_long *words, int len, const PsyzWideDraw *draw) {
    const unsigned int code = (unsigned int)(words[0] >> 24) & 0xFF;
    const int semi = (code & SEMI) != 0, textured = (code & TEXTURED) != 0;
    const int off_x = draw->offset_x - draw->x, off_y = draw->offset_y - draw->y;
    unsigned int tpage = draw->tpage;
    Quad q;
    int i, at = 1;
    if (code >> 5 == 3) {
        int x = signed_11((uint32_t)words[1]) + off_x, y = signed_11((uint32_t)words[1] >> 16) + off_y, w, h;
        const int size = code >> 3 & 3;
        if (textured && (tpage & 0x180) != 0x100) {
            return 0;
        }
        if (len < 2 + textured + !size) {
            return 0;
        }
        w = size ? (size == 1 ? 1 : 8 * (size - 1)) : (int)(words[2 + textured] & 0x3FF);
        h = size ? w : (int)(words[2 + textured] >> 16 & 0x1FF);
        if (!textured) {
            return wash(draw, (uint32_t)words[0], semi, x, y, x + w, y + h);
        }
        for (i = 0; i < 4; i++) {
            q.x[i] = x + (i & 1 ? w : 0);
            q.y[i] = y + (i & 2 ? h : 0);
            q.u[i] = (int)(words[2] & 0xFF) + (i & 1 ? w : 0);
            q.v[i] = (int)(words[2] >> 8 & 0xFF) + (i & 2 ? h : 0);
            q.color[i] = code & 1 ? 0x808080 : (uint32_t)words[0];
        }
        copy(&q, semi, tpage);
        return 0;
    }
    if ((code & (0xE0 | FOURTH)) != (0x20 | FOURTH) || len < 1 + 4 * (1 + textured) + (code & SHADED ? 3 : 0)) {
        return 0;
    }
    if (textured) {
        tpage = (unsigned int)words[code & SHADED ? 5 : 4] >> 16;
        if ((tpage & 0x180) != 0x100) {
            return 0;
        }
    }
    for (i = 0; i < 4; i++) {
        q.color[i] = textured && code & 1 ? 0x808080 : i && code & SHADED ? (uint32_t)words[at++] : i ? q.color[0] : (uint32_t)words[0];
        q.x[i] = signed_11((uint32_t)words[at]) + off_x;
        q.y[i] = signed_11((uint32_t)words[at++] >> 16) + off_y;
        if (textured) {
            q.u[i] = (int)(words[at] & 0xFF);
            q.v[i] = (int)(words[at++] >> 8 & 0xFF);
        }
    }
    if (textured) {
        copy(&q, semi, tpage);
    } else if (code & SHADED) {
        shaded_wash(draw, &q, semi);
    } else {
        int x[2], y[2], corner[4];
        return upright(&q, x, y, corner) && wash(draw, q.color[0], semi, x[0], y[0], x[1], y[1]);
    }
    return 0;
}

int port_wide_between(void) {
    return wide_now && wide_before;
}

/* The battle begins one of its two pictures. */
void port_wide_begin(int x, int y) {
    const int want = port_wide_on && port_battle_below();
    Psyz_WideSetHook(wide_prim);
    if (Psyz_WideSetFrame(x / W, x, y, want ? W : 0, H) != 0 && want) {
        port_log("wide: it can't be drawn\n");
        port_wide_on = 0;
    }
    port_wide_beside = port_wide_on && want ? -LEFT : 0;
    port_wide_above = port_wide_on && want ? -TOP : 0;
    wide_before = wide_now;
    if (wide_now != (want && port_wide_on)) {
        wide_now = !wide_now;
        port_log("wide: %s\n", wide_now ? "on" : "off");
    }
}
