/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Battles in widescreen (port/README.md, "Widescreen battles"): the scene is drawn 400 by 240, one pixel for one, with the PS1's
 * picture of 320 by 216 in its middle.
 *
 * PSY-Z draws each of the battle's two pictures as the middle of a larger one (Psyz_WideSetFrame), so whatever the game puts
 * past its edges shows there, and the PS1's picture stays as it is for all that reads the video memory. What ends at the old
 * edges only because the picture did is carried on here, a primitive at a time (wide_prim). The middle only changes in a few
 * effects that are mended by their number.
 *
 * How washes and copies of the screen are told and carried on follows ff9-3ds port/psx/wide.c
 * (https://github.com/maurizi/ff9-3ds, commit c7566b9), GPL-3.0-or-later.
 */
#include <libgpu.h>
#include <psyz/gte.h>
#include <psyz/video.h>

#include "runtime.h"

int port_wide_on, port_wide_beside, port_wide_above;

#define W PORT_BETWEEN_W
#define H high
#define LEFT (-(PSYZ_WIDE_W - W) / 2) /* the larger picture's edges, as the PS1's picture counts */
#define TOP (-(PSYZ_WIDE_H - H) / 2)
#define RIGHT (W - LEFT)
#define BOTTOM (H - TOP)
#define WASH 8 /* pixels: what is smaller and touches the edge does so by chance, like a star */
#define WAVE 24 /* pixels: as far as the edge of a picture that is waved comes in */
#define SEMI 0x02
#define TEXTURED 0x04
#define FOURTH 0x08 /* of a polygon's corners */
#define SHADED 0x10

static int high = PORT_BETWEEN_H; /* of the PS1's picture: a battle's, or the world map's 224 */
static int second = W;            /* where the second of the two pictures is */
static int wide_now, wide_before; /* the picture that is drawn, and the one before it */

#define OTHER 2 /* the third wide frame: where an effect draws the scene, to put it on the screen as a texture */
static struct {
    int there, x, y, used; /* in which picture last */
} other;
#define FIGHTERS 7
static const MATRIX *camera; /* the game's */
static int pictures = 2;
static struct {
    int seen;  /* in which picture their shadow was drawn last */
    int since; /* they have been beside the old picture since that one, or 0 */
    int beside, x, y, first_x, first_y;
} fighter[FIGHTERS];

static int ends;   /* another part of the game is there, but hasn't drawn yet */
static int swirls; /* the swirl into a battle, from the world map */
enum { MAP_H = 224, KEPT_X = 384, KEPT_Y = 256 }; /* src/btl_transition.c */
enum { ROOM_X = 512 };                              /* a room's second picture (src/field/fe_object1.c) */

static int from_x, from_y; /* where the corners of what is drawn count from, in the larger picture */

static void draw_words(const u_long *words, int len) {
    Psyz_WidePrim(words, len);
    port_wide_drew(words, from_x, from_y);
}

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

/* What is smaller and touches the edge does so by chance, but for the bars of the swirl into a battle. */
static int thick(void) {
    return swirls ? 1 : WASH;
}

/* Whether an upright rectangle from a to b, along one axis, is one that goes on past the edge at 0, or at size. */
static int over_start(int a, int b) {
    return a <= 0 && b > 0 && (a < 0 || b - a >= thick());
}

static int over_end(int a, int b, int size) {
    return b >= size && a < size && (b > size || b - a >= thick());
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

/* The battle's picture, or an effect's, that a place in the video memory is in, or -1. */
static int picture_at(int x, int y) {
    if (other.there && x >= other.x && x < other.x + W && y >= other.y && y < other.y + H) {
        return OTHER;
    }
    return y < 0 || y >= H || x < 0 || x >= second + W || (x >= W && x < second) ? -1 : x >= second;
}

static void picture_elsewhere(int x, int y) {
    if (Psyz_WideSetFrame(OTHER, x, y, W, H) == 0) {
        if (!other.there || other.x != x || other.y != y) {
            port_log("wide: the scene is drawn at %d, %d\n", x, y);
        }
        other.there = 1;
        other.x = x;
        other.y = y;
        other.used = pictures;
    }
}

/* PSY-Z calls this for a drawing area that is in neither of the battle's pictures. Some effects draw the whole scene there. */
static void wide_area(int x0, int y0, int x1, int y1) {
    if (wide_now && x1 - x0 + 1 == W && y1 - y0 + 1 >= H && (y0 >= 256 || x0 >= 2 * W)) {
        picture_elsewhere(x0, y0);
    }
}

typedef struct {
    float x, y, u, v;
} Spot;

/* Whether a corner has the edge of what is copied, and that just where it was. */
static int stands_still(float at, float from, int size) {
    return (from <= 2 || from >= (float)size - 2) && at - from <= 2 && from - at <= 2;
}

/* The spot beyond an edge's corner where x (or y) is what it says. The texture goes on at the scale that it has from the inner corner to that one.
 * But where the edge of a copy stands still while the rest is waved, the next corner says nothing, and it goes on as it is. */
static Spot go_on(const Spot *edge, const Spot *in, float to, int down) {
    Spot out = *edge;
    const float at = down ? edge->y : edge->x, from = down ? edge->v : edge->u;
    const float d = down ? in->y - edge->y : in->x - edge->x;
    float scale = stands_still(at, from, down ? H : W) || d == 0 ? 1 : (down ? in->v - edge->v : in->u - edge->u) / d;
    float there;
    scale = scale > 2 ? 2 : scale < -2 ? -2 : scale;
    there = from + (to - at) * scale;
    if (down) {
        out.y = to;
        out.v = there < TOP ? TOP : there > BOTTOM ? BOTTOM : there;
    } else {
        out.x = to;
        out.u = there < LEFT ? LEFT : there > RIGHT ? RIGHT : there;
    }
    return out;
}

/* Whether one side of a copy, from a to b, goes on past the old edge: at 0, or at size when it is the far one. at and from say where its corners are
 * and what they show, and in where the other two are. In a picture that is waved the side can be a little inside, or the rest of the quad outside, but
 * then it shows the edge of what is copied. */
static int goes_on(float at_a, float at_b, float from_a, float from_b, float in_a, float in_b, int far, int size) {
    const int end = (size == W ? PSYZ_WIDE_W - W : PSYZ_WIDE_H - H) / 2;
    int its_edge;
    if (far) {
        at_a = (float)size - at_a;
        at_b = (float)size - at_b;
        from_a = (float)size - from_a;
        from_b = (float)size - from_b;
        in_a = (float)size - in_a;
        in_b = (float)size - in_b;
    }
    its_edge = from_a <= 2 && from_b <= 2 && at_a <= WAVE && at_b <= WAVE;
    return (at_a > (float)-end || at_b > (float)-end) && (its_edge || (at_a <= 0 && at_b <= 0 && in_a > 0 && in_b > 0));
}

/* A part of the last picture, of this one or of one that an effect draws elsewhere, as a texture. It comes from the larger picture, and what
 * ends at the old edge goes on past it, also in a grid that is waved or zoomed. Returns 0 when it has to come from the video memory. */
static int copy(const PsyzWideDraw *draw, const Quad *q, int semi, int plain, unsigned int tpage) {
    static const int cells[9] = {5, 0, 1, 2, 4, 6, 8, 9, 10}; /* the quad itself, and what is around it */
    const int page_x = (int)(tpage & 15) * 64, page_y = (int)(tpage & 0x10) * 16;
    const int from = picture_at(page_x + (q->u[0] + q->u[3]) / 2, page_y + (q->v[0] + q->v[3]) / 2);
    const int from_x = page_x - (from == OTHER ? other.x : from * second), from_y = page_y - (from == OTHER ? other.y : 0);
    /* the corners by where they are: left and right, top and bottom. A wave can fold a quad over at an edge that stands still. */
    int flip_x = q->x[0] + q->x[2] > q->x[1] + q->x[3], flip_y = q->y[0] + q->y[1] > q->y[2] + q->y[3], turn;
    PsyzWideVertex v[10 * 4];
    Spot spots[16];
    int i, k, n = 0, left, right, top, bottom, whole = 1, mirror = 0;
    if (from < 0) {
        return 0;
    }
    if (from == OTHER && other.used < pictures) {
        other.used = pictures;
    }
    for (i = 0; i < 4; i++) {
        if (stands_still((float)q->x[i], (float)(from_x + q->u[i]), W)) {
            flip_x = q->u[0] + q->u[2] > q->u[1] + q->u[3];
        }
        if (stands_still((float)q->y[i], (float)(from_y + q->v[i]), H)) {
            flip_y = q->v[0] + q->v[1] > q->v[2] + q->v[3];
        }
    }
    turn = flip_x | flip_y << 1;
    for (i = 0; i < 4; i++) {
        Spot *at = &spots[5 + ((i ^ turn) & 1) + ((i ^ turn) >> 1) * 4];
        at->x = (float)q->x[i];
        at->y = (float)q->y[i];
        at->u = (float)(from_x + q->u[i]);
        at->v = (float)(from_y + q->v[i]);
    }
    if (spots[9].v > BOTTOM && spots[5].v < BOTTOM && spots[5].v == spots[6].v && spots[9].v == spots[10].v) {
        /* More lines than the picture has, which the PS1 never shows: the rest is something else. */
        const float part = (BOTTOM - spots[5].v) / (spots[9].v - spots[5].v);
        for (i = 9; i <= 10; i++) {
            spots[i].y = spots[i - 4].y + (spots[i].y - spots[i - 4].y) * part;
            spots[i].v = BOTTOM;
        }
    }
    for (i = 5; i <= 10; i += i == 6 ? 3 : 1) {
        whole &= spots[i].u >= LEFT && spots[i].u <= RIGHT && spots[i].v >= TOP && spots[i].v <= BOTTOM;
    }
#define GOES_ON(a, b, c, d, m, n, far, size) \
    goes_on(spots[a].m, spots[b].m, spots[a].n, spots[b].n, spots[c].m, spots[d].m, far, size)
    left = GOES_ON(5, 9, 6, 10, x, u, 0, W);
    right = GOES_ON(6, 10, 5, 9, x, u, 1, W);
    top = GOES_ON(5, 6, 9, 10, y, v, 0, H);
    bottom = GOES_ON(9, 10, 5, 6, y, v, 1, H);
#undef GOES_ON
    if (swirls && semi) { /* its strips go on past the edges as they are, but for the one that shows the picture's own edge */
        left = left && spots[5].u <= 2;
        right = right && spots[6].u >= (float)W - 2;
    }
    if (spots[6].x - spots[5].x == 1 && spots[5].x == spots[5].u && spots[9].x == spots[5].x) {
        /* One column of the picture, which moves on its own. What is beside the old picture does as the columns inside of the edge do. */
        const int x = (int)spots[5].x;
        mirror = x < -LEFT ? -1 - 2 * x : x >= W + LEFT ? 2 * (W - x) - 1 : 0;
        left = right = 0;
    }
    for (i = 4; i < 12; i += 4) {
        spots[i] = go_on(&spots[i + 1], &spots[i + 2], LEFT, 0);
        spots[i + 3] = go_on(&spots[i + 2], &spots[i + 1], RIGHT, 0);
    }
    for (i = 0; i < 4; i++) {
        spots[i] = go_on(&spots[4 + i], &spots[8 + i], TOP, 1);
        spots[12 + i] = go_on(&spots[8 + i], &spots[4 + i], BOTTOM, 1);
    }
    for (i = whole ? 0 : 1; i < 9; i++) {
        const int at = cells[i], column = at & 3, row = at >> 2;
        if ((column == 0 && !left) || (column == 2 && !right) || (row == 0 && !top) || (row == 2 && !bottom)) {
            continue;
        }
        for (k = 0; k < 4; k++, n++) {
            /* The quad itself keeps the order of its corners, and with that where the PS1 cuts it in two. */
            const int c = i ? k : k ^ turn, x = column + (c & 1), y = row + (c >> 1);
            const uint32_t color = q->color[((x >= 2) | (y >= 2) << 1) ^ turn];
            v[n].x = spots[y * 4 + x].x;
            v[n].y = spots[y * 4 + x].y;
            v[n].u = spots[y * 4 + x].u;
            v[n].v = spots[y * 4 + x].v;
            v[n].r = (unsigned char)color;
            v[n].g = (unsigned char)(color >> 8);
            v[n].b = (unsigned char)(color >> 16);
        }
    }
    for (k = 0; k < 4 && mirror; k++, n++) {
        const int c = k ^ turn;
        const Spot *at = &spots[1 + (c & 1) + (c & 2 ? (bottom ? 12 : 8) : (top ? 0 : 4))];
        v[n].x = at->x + (float)mirror;
        v[n].y = at->y;
        v[n].u = at->u + (float)mirror;
        v[n].v = at->v;
        v[n].r = (unsigned char)q->color[k];
        v[n].g = (unsigned char)(q->color[k] >> 8);
        v[n].b = (unsigned char)(q->color[k] >> 16);
    }
    return n && Psyz_WideQuads(from, v, n / 4, (semi ? PSYZ_WIDE_BLEND | (int)(tpage >> 5 & 3) : 0) |
                                                   (!plain && draw->tpage & 0x200 ? PSYZ_WIDE_DITHER : 0)) == 0 && whole;
}

/* The flames that Phoenix (effect 140) rises from are a grid of quads that ends some 20 pixels past the old picture's right edge at first. While the
 * picture before showed that end, they fade out from the last corners inside of the old picture. */
enum { PHOENIX = 140, FLAMES_PAGE = 0xB8, SHAKES = 40 /* pixels, as the camera does */ };

static struct {
    unsigned int picture;
    int right, last_right; /* how far they reach, in this picture and in the one before */
} flames;

static int fades_out(const u_long *words, unsigned int code, unsigned int tpage, int off_x) {
    const int step = code & SHADED ? 3 : 2;
    u_long p[12];
    int i, past = 0;
    if (port_effect_number() != PHOENIX || (tpage & 0x1FF) != FLAMES_PAGE) {
        return 0;
    }
    if (flames.picture != pictures) {
        flames.last_right = pictures - flames.picture == 1 ? flames.right : 0;
        flames.picture = pictures;
        flames.right = 0;
    }
    for (i = 0; i < 4; i++) {
        const int x = signed_11((uint32_t)words[1 + i * step]) + off_x;
        flames.right = x > flames.right ? x : flames.right;
        past += x >= W;
        p[i * 3] = x >= W ? 0 : words[code & SHADED ? i * step : 0] & 0xFFFFFF;
        p[i * 3 + 1] = words[1 + i * step];
        p[i * 3 + 2] = words[2 + i * step];
    }
    if (!past || flames.last_right >= RIGHT + SHAKES) {
        return 0;
    }
    p[0] |= (u_long)(code | SHADED) << 24;
    draw_words(p, 12);
    return 1;
}

/* What fills the PS1's picture and ends too soon for the larger one, by some 17 pixels past the old edges at the nearest. What is beside the old picture
 * is stretched. */
static const struct {
    short effect;
    unsigned short page, colors; /* or 0: all that is semi-transparent */
} stretched[] = {
    {204, 0xB8, 0x3F94}, /* the sky behind Alexander, a bent wall */
    {291, 0, 0},         /* Pandemona's wind */
};

static int stretch(const u_long *words, unsigned int code, unsigned int tpage, int off_x) {
    const int step = code & SHADED ? 3 : 2, len = step * 4 + !(code & SHADED), effect = port_effect_number();
    u_long p[12];
    unsigned int k;
    int i, beside = 0;
    for (k = 0; k < sizeof stretched / sizeof *stretched && stretched[k].effect != effect; k++) {
    }
    if (k == sizeof stretched / sizeof *stretched ||
        (stretched[k].page ? (tpage & 0x1FF) != stretched[k].page || words[2] >> 16 != stretched[k].colors : !(code & SEMI))) {
        return 0;
    }
    for (i = 0; i < len; i++) {
        p[i] = words[i];
    }
    for (i = 0; i < 4; i++) {
        const int x = signed_11((uint32_t)words[1 + i * step]) + off_x, past = x < 0 ? x : x > W ? x - W : 0;
        if (past > -W && past < W) {
            p[1 + i * step] = (words[1 + i * step] & 0xFFFF0000u) | (u_long)((x + past * 3 / 2 - off_x) & 0xFFFF);
            beside |= past;
        }
    }
    if (beside) {
        draw_words(p, len);
    }
    return beside != 0;
}

/* Round skies and clouds, which fill the PS1's picture and end just past it on every side. All of one is drawn larger, from the given point. */
static const struct {
    short effect;
    unsigned short page, colors;
    short percent, x, y;
    short first; /* the effect's step with which it starts */
} grown[] = {
    {65, 0xB7, 0x3C94, 125, 200, 120, 34}, /* the stars all around, once their ring has opened */
    {89, 0xBC, 0x3CD4, 135, 200, 120, 0}, /* the night sky */
    {99, 0xB6, 0x3C54, 125, 60, 95, 200}, /* clouds that end at the right */
    {116, 0xB6, 0x3C14, 145, 200, 120, 0}, /* the clouds before Quezacotl */
    {116, 0xB8, 0x3C54, 145, 200, 120, 0},
    {116, 0xBC, 0x3E14, 140, 212, 50, 280}, /* and what streams from his ball of light */
    {116, 0xB9, 0x3E54, 135, 212, 50, 280},
    {191, 0x39, 0x3F24, 135, 200, 120, 0}, /* the whirl behind Doomtrain */
    {206, 0x3A, 0x3F64, 135, 200, 120, 0}, /* the colours around Eden's victims */
    {215, 0xB7, 0x3CD4, 125, 200, 120, 0}, /* the stars around the Earth */
    {216, 0xB8, 0x3C54, 130, 200, 120, 0}, /* a sky with clouds, in two halves */
    {216, 0xB6, 0x3C14, 130, 200, 120, 0},
    {218, 0xB6, 0x3FD4, 130, 200, 120, 0}, /* the whirl that brings Gilgamesh */
    {285, 0xB6, 0x3C14, 120, 200, 125, 0}, /* a funnel of clouds */
    {325, 0xB8, 0x3CD4, 130, 200, 120, 0}, /* the clouds behind Diablos */
};

static int grow(const u_long *words, unsigned int code, int off_x, int off_y) {
    const int step = code & SHADED ? 3 : 2, corners = code & FOURTH ? 4 : 3, len = step * corners + !(code & SHADED), effect = port_effect_number();
    const unsigned int page = (unsigned int)(words[2 + step] >> 16) & 0x1FF, colors = (unsigned int)(words[2] >> 16) & 0xFFFF;
    u_long p[12];
    unsigned int k;
    int i;
    for (k = 0; k < sizeof grown / sizeof *grown; k++) {
        if (grown[k].effect == effect && grown[k].page == page && grown[k].colors == colors && port_effect_step() >= grown[k].first) {
            break;
        }
    }
    if (k == sizeof grown / sizeof *grown) {
        return 0;
    }
    for (i = 0; i < len; i++) {
        p[i] = words[i];
    }
    for (i = 0; i < corners; i++) {
        const int x = signed_11((uint32_t)words[1 + i * step]) + off_x - grown[k].x;
        const int y = signed_11((uint32_t)words[1 + i * step] >> 16) + off_y - grown[k].y;
        const int far_x = x * grown[k].percent / 100 + grown[k].x - off_x, far_y = y * grown[k].percent / 100 + grown[k].y - off_y;
        p[1 + i * step] = pack(far_x < -1024 ? -1024 : far_x > 1023 ? 1023 : far_x, far_y < -1024 ? -1024 : far_y > 1023 ? 1023 : far_y);
    }
    draw_words(p, len);
    return 1;
}

/* Effects 174 and 306 lay a yellow picture with a hole in it over the scene, half in one quad and half in another. What its edges show goes on past them. */
enum { FRAMED = 174, FRAMED_TOO = 306, FRAME_PAGE = 0x38, FRAME_COLORS = 0x3F94 };

static void frame_goes_on(const u_long *words, unsigned int tpage, int off_x, int off_y) {
    int x[4], y[4], u[4], v[4], edge, i;
    if ((port_effect_number() != FRAMED && port_effect_number() != FRAMED_TOO) || (tpage & 0x1FF) != FRAME_PAGE || words[2] >> 16 != FRAME_COLORS) {
        return;
    }
    for (i = 0; i < 4; i++) {
        x[i] = signed_11((uint32_t)words[1 + i * 2]) + off_x;
        y[i] = signed_11((uint32_t)words[1 + i * 2] >> 16) + off_y;
        u[i] = (int)(words[2 + i * 2] & 0xFF);
        v[i] = (int)(words[2 + i * 2] >> 8 & 0xFF);
    }
    if (x[0] != x[2] || x[1] != x[3] || y[0] != y[1] || y[2] != y[3]) {
        return;
    }
    for (edge = 0; edge < 4; edge++) {
        /* the two on the left and on the right of a quad, then the two above and below, which are wider by then */
        const int down = edge >> 1, step = down ? 2 : 1, a = edge & 1 ? step : 0, across = 3 - step;
        int *at = down ? y : x, *texel = down ? v : u;
        const int size = down ? H : W, low = at[a] < at[step - a];
        const int end = low ? (down ? TOP : LEFT) : (down ? BOTTOM : RIGHT);
        const int same = texel[a] - (texel[a] > texel[step - a]); /* the far end of a texture isn't drawn itself */
        u_long p[9];
        if (low ? at[a] > 0 : at[a] < size - 1) {
            continue;
        }
        at[a] = at[a + across] = low ? 0 : at[a] < size ? at[a] : size;
        p[0] = words[0];
        for (i = 0; i < 4; i++) {
            const int from = a + (i & 1 ? across : 0), far = i >> 1;
            const int px = (down || !far ? x[from] : end) - off_x, py = (!down || !far ? y[from] : end) - off_y;
            p[1 + i * 2] = (u_long)(px & 0xFFFF) | (u_long)(py & 0xFFFF) << 16;
            p[2 + i * 2] = (u_long)(down ? u[from] | same << 8 : same | v[from] << 8) | (words[2 + i * 2] & 0xFFFF0000u);
        }
        draw_words(p, 9);
        if (!down) {
            at[a] = at[a + across] = end;
        }
    }
}

static int mend(const u_long *words, int len, const PsyzWideDraw *draw) {
    const unsigned int code = (unsigned int)(words[0] >> 24) & 0xFF;
    const int semi = (code & SEMI) != 0, textured = (code & TEXTURED) != 0;
    const int off_x = draw->offset_x - draw->x, off_y = draw->offset_y - draw->y;
    unsigned int tpage = draw->tpage;
    Quad q;
    int i, at = 1;
    if (draw->index == OTHER) {
        other.used = pictures;
    }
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
        return copy(draw, &q, semi, 1, tpage); /* sprites aren't dithered */
    }
    if ((code & (0xE0 | TEXTURED)) == (0x20 | TEXTURED) && grow(words, code, off_x, off_y)) {
        return 1;
    }
    if ((code & (0xE0 | FOURTH)) != (0x20 | FOURTH) || len < 1 + 4 * (1 + textured) + (code & SHADED ? 3 : 0)) {
        return 0;
    }
    if (textured) {
        tpage = (unsigned int)words[code & SHADED ? 5 : 4] >> 16;
        if ((tpage & 0x180) != 0x100) {
            if (!(code & SHADED)) {
                frame_goes_on(words, tpage, off_x, off_y);
            }
            return fades_out(words, code, tpage, off_x) || stretch(words, code, tpage, off_x);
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
        return copy(draw, &q, semi, code & 1, tpage);
    }
    if (code & SHADED) {
        shaded_wash(draw, &q, semi);
    } else {
        int x[2], y[2], corner[4];
        return upright(&q, x, y, corner) && wash(draw, q.color[0], semi, x[0], y[0], x[1], y[1]);
    }
    return 0;
}

/* PSY-Z calls this before it draws a primitive to the larger picture. */
static int wide_prim(const u_long *words, int len, const PsyzWideDraw *draw) {
    int whole;
    from_x = draw->offset_x - draw->x - LEFT;
    from_y = draw->offset_y - draw->y - TOP;
    whole = mend(words, len, draw);
    if (!whole) {
        port_wide_drew(words, from_x, from_y);
    }
    return whole;
}

/* The effects that still show where the old picture ended. While one plays, from its first picture to its last, the battle is as without this, with
 * the soft sides. Each needs a reason. */
static const struct {
    short effect;
    const char *why;
} narrow[] = {
    {62, "it is a picture of 320 by 240 pixels, with a line of text that comes from beyond it"},
    {175, "the picture breaks into pieces, which leave a black screen"},
};

static int is_narrow(void) {
    const int effect = port_effect_number();
    unsigned int i;
    for (i = 0; i < sizeof narrow / sizeof *narrow && narrow[i].effect != effect; i++) {
    }
    return i < sizeof narrow / sizeof *narrow;
}

/* These copy the screen to another place, and show it from there. */
static const struct {
    short effect, x, y;
    int pictures; /* it has made its first copy, or its last one, within so many */
} copies[] = {
    {66, 576, 256, 10000},  /* the last picture fades into the next one */
    {203, 576, 256, 60},    /* Cerberus: the last picture runs down like paint */
    {206, 576, 256, 10000}, /* Eden: a ghost of the last picture, in the flight through the colours, at the galaxy's middle and before the end */
    {223, 384, 256, 10000}, /* the screen gets brighter by being added to itself, at the start and at the end */
    {256, 512, 256, 10000}, /* these two shake it, with a ghost of the last picture */
    {258, 576, 256, 10000},
    {76, 576, 256, 10000},  /* these three show a ghost of the last picture too */
    {209, 576, 256, 10000},
    {321, 576, 256, 10000},
};

static void copy_for_effect(void) {
    static int effect;
    const int before = effect;
    unsigned int i;
    effect = port_effect_number();
    if (effect == before) {
        return;
    }
    other.used = other.used > pictures ? pictures : other.used;
    for (i = 0; i < sizeof copies / sizeof *copies; i++) {
        if (copies[i].effect == effect) {
            picture_elsewhere(copies[i].x, copies[i].y);
            other.used += copies[i].pictures;
        }
    }
}

int port_wide_between(void) {
    return wide_now && wide_before;
}

/* Who stands where only the wide picture shows them: such a place was off the screen for whoever made the scene. The log says it for
 * port/tools/wide_check.py, once for each time. */
static void tell_beside(void) {
    int i;
    for (i = 0; i < FIGHTERS; i++) {
        const int gone = pictures - fighter[i].seen;
        if (fighter[i].since && (gone > 1 || !fighter[i].beside)) {
            port_log("wide: fighter %d was beside the old picture for %d pictures, at %d, %d at first and %d, %d at last\n", i,
                     fighter[i].seen - fighter[i].since + (gone > 1), fighter[i].first_x, fighter[i].first_y, fighter[i].x, fighter[i].y);
            fighter[i].since = 0;
        }
        if (gone <= 1 && fighter[i].beside && !fighter[i].since) {
            fighter[i].since = pictures;
            fighter[i].first_x = fighter[i].x;
            fighter[i].first_y = fighter[i].y;
        }
    }
    pictures++;
}

void port_wide_fighter(int i, const int *at) {
    float v[3];
    int j;
    if (!port_wide_on || !camera || i < 0 || i >= FIGHTERS) {
        return;
    }
    for (j = 0; j < 3; j++) {
        v[j] = (float)(camera->m[j][0] * at[0] + camera->m[j][1] * at[1] + camera->m[j][2] * at[2]) / 4096 + (float)camera->t[j];
    }
    fighter[i].seen = pictures;
    fighter[i].beside = 0;
    if (v[2] > 1) {
        const float h = (float)(Psyz_GteCtrlRead(26) & 0xFFFF);
        fighter[i].x = (int)(v[0] * h / v[2]) + ((int)Psyz_GteCtrlRead(24) >> 16);
        fighter[i].y = (int)(v[1] * h / v[2]) + ((int)Psyz_GteCtrlRead(25) >> 16);
        fighter[i].beside = fighter[i].x >= LEFT && fighter[i].x < RIGHT && (fighter[i].x < 0 || fighter[i].x >= W) && fighter[i].y >= 0 &&
                            fighter[i].y < H + 40; /* the feet can be below the picture */
    }
}

static void begin(int x, int y, int h, int want) {
    port_wide_gaps(W, H);
    ends = swirls = 0;
    if (Psyz_WideSetFrame(x != 0, x, y, want ? W : 0, h) != 0 && want) {
        port_log("wide: it can't be drawn\n");
        port_wide_on = 0;
    }
    high = h;
    second = x ? x : second;
    want = want && port_wide_on;
    port_wide_beside = want ? -LEFT : 0;
    port_wide_above = want ? -TOP : 0;
    wide_before = wide_now;
    if (wide_now != want) {
        wide_now = want;
        port_log("wide: %s\n", wide_now ? "on" : "off");
        port_black_event(PORT_BLACK_WIDE);
    }
}

/* The battle begins one of its two pictures. */
void port_wide_begin(int x, int y, const void *view) {
    const int want = port_wide_on && port_battle_below() && !is_narrow();
    Psyz_WideSetHook(wide_prim);
    Psyz_WideSetAreaHook(wide_area);
    if (other.there && (!want || pictures - other.used > 1)) {
        other.there = 0;
        Psyz_WideSetFrame(OTHER, 0, 0, 0, 0);
    }
    camera = view;
    if (want) {
        copy_for_effect();
        tell_beside();
    }
    begin(x, y, PORT_BETWEEN_H, want);
}

/* The world map does. */
void port_wide_world(int x, int y, int h) {
    Psyz_WideSetHook(wide_prim);
    Psyz_WideSetAreaHook(NULL);
    begin(x, y, h, port_wide_on);
}

/* The swirl into a battle begins, on the world map: it keeps the picture on the screen beside the battle's two, which it draws in, and starts both
 * from it. */
void port_wide_swirl(int kept) {
    if (!wide_now || high != MAP_H) {
        return;
    }
    if (!kept) {
        picture_elsewhere(KEPT_X, KEPT_Y);
        swirls = 1;
    } else if (swirls) {
        second = W;
        Psyz_WideSetFrame(1, second, 0, W, high);
    }
}

static void end(void) {
    int i;
    for (i = 0; i <= OTHER; i++) {
        Psyz_WideSetFrame(i, 0, 0, 0, 0);
    }
    other.there = ends = swirls = 0;
    port_wide_beside = port_wide_above = 0;
    if (wide_now) {
        port_log("wide: off\n");
        port_black_event(PORT_BLACK_WIDE);
    }
    wide_now = wide_before = 0;
}

/* Another part of the game is there. Its pictures can be at the same places, but the last one is still on the screen. A room fades the world map's
 * out first, in its own two. */
void port_wide_ends(void) {
    ends = 1;
    if (wide_now && high == MAP_H && !swirls) {
        second = ROOM_X;
        Psyz_WideSetFrame(1, second, 0, W, high);
    }
}

/* A room begins its first picture. */
void port_wide_room(void) {
    if (ends) {
        end();
    }
}
