/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Whether what is behind a scene reaches the edges of the wide picture (port/tools/wide_check.py): --wide-gaps marks where the polygons of each
 * texture page and palette are, on a grid of 4 by 4 pixels. A sky, clouds or a tunnel that covers the whole PS1 picture and leaves holes
 * around it ends too soon.
 *
 * --wide-shift moves the scene by so many pixels, as the battle does when the picture shakes. What only the wide picture shows then lies within
 * the PS1's, where the game leaves nothing out.
 */
#include <libgpu.h>
#include <psyz/video.h>
#include <string.h>

#include "../runtime.h"

#define CELL 4
#define ACROSS (PSYZ_WIDE_W / CELL)
#define DOWN (PSYZ_WIDE_H / CELL)
#define MATERIALS 64

int port_wide_gaps_on, port_wide_shift[2];
extern short D_800FA504[]; /* by how much the battle shakes its next picture (src/battle/bc_object14.c) */

static struct {
    unsigned int key;
    unsigned char is[DOWN][ACROSS];
} material[MATERIALS];
static int materials;

/* The largest gaps told so far, for this effect. */
static struct {
    unsigned int key;
    int cells;
} told[256];
static int tolds, told_effect;

static int side(const int *a, const int *b, int x, int y) {
    const int s = (b[0] - a[0]) * (y - a[1]) - (b[1] - a[1]) * (x - a[0]);
    return s > 0 ? 1 : s < 0 ? -1 : 0;
}

static void mark(int m, const int *a, const int *b, const int *c) {
    int i, j;
    for (j = 0; j < DOWN; j++) {
        for (i = 0; i < ACROSS; i++) {
            const int x = i * CELL + CELL / 2, y = j * CELL + CELL / 2;
            const int s = side(a, b, x, y), t = side(b, c, x, y), u = side(c, a, x, y);
            if (!((s > 0 || t > 0 || u > 0) && (s < 0 || t < 0 || u < 0))) {
                material[m].is[j][i] = 1;
            }
        }
    }
}

/* A primitive's words, as the larger picture gets it, and how far its corners are from there. */
void port_wide_drew(const u_long *words, int off_x, int off_y) {
    const unsigned int code = (unsigned int)(words[0] >> 24) & 0xFF;
    const int step = code & 0x10 ? 3 : 2, corners = code & 8 ? 4 : 3;
    unsigned int key;
    int at[4][2], i, m;
    if (!port_wide_gaps_on || (code & 0xE4) != 0x24) {
        return;
    }
    for (i = 0; i < corners; i++) {
        const unsigned int xy = (unsigned int)words[1 + i * step];
        at[i][0] = (int)((xy & 0x7FF) ^ 0x400) - 0x400 + off_x;
        at[i][1] = (int)((xy >> 16 & 0x7FF) ^ 0x400) - 0x400 + off_y;
    }
    key = (unsigned int)(words[2 + step] >> 16 & 0x1FF) << 16 | (unsigned int)(words[2] >> 16 & 0xFFFF);
    for (m = 0; m < materials && material[m].key != key; m++) {
    }
    if (m == materials) {
        if (materials == MATERIALS) {
            return;
        }
        materials++;
        material[m].key = key;
        memset(material[m].is, 0, sizeof material[m].is);
    }
    mark(m, at[0], at[1], at[2]);
    if (corners == 4) {
        mark(m, at[1], at[3], at[2]);
    }
}

/* A picture is complete. It is the PS1's of w by h in the middle. */
void port_wide_gaps(int w, int h) {
    const int left = (PSYZ_WIDE_W - w) / 2, top = (PSYZ_WIDE_H - h) / 2, effect = port_effect_number();
    int m, i, j, t;
    if (h == PORT_BETWEEN_H) { /* a battle, which takes this for its next picture and clears it */
        D_800FA504[0] += port_wide_shift[0];
        D_800FA504[1] += port_wide_shift[1];
    }
    if (effect != told_effect) {
        told_effect = effect;
        tolds = 0;
    }
    for (m = 0; m < materials; m++) {
        int inside = 0, bare_inside = 0, bare = 0;
        for (j = 0; j < DOWN; j++) {
            for (i = 0; i < ACROSS; i++) {
                const int x = i * CELL + CELL / 2, y = j * CELL + CELL / 2;
                const int in = x >= left && x < left + w && y >= top && y < top + h;
                inside += in;
                bare_inside += in && !material[m].is[j][i];
                bare += !in && !material[m].is[j][i];
            }
        }
        if (bare_inside * 50 > inside || bare < 3) {
            continue;
        }
        for (t = 0; t < tolds && told[t].key != material[m].key; t++) {
        }
        if (t == tolds && tolds < (int)(sizeof told / sizeof *told)) {
            told[tolds].key = material[m].key;
            told[tolds++].cells = 0;
        }
        if (t < tolds && bare > told[t].cells) {
            told[t].cells = bare;
            port_log("wide: gaps of %d cells at vblank %u: page %X, palette %X, effect %d\n", bare, port_script_vblank(), material[m].key >> 16,
                     material[m].key & 0xFFFF, effect);
        }
    }
    materials = 0;
}
