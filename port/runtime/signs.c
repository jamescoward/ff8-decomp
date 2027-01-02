/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The 3DS's buttons in the place of the PS1's symbols. The game draws every symbol from one sheet of icons, which it sends to
 * the video memory once, when it starts. These pictures go over the symbols there, so everything that draws one shows ours. The
 * three pages of the tutorial about the controls are finished pictures, and get ours each time one is loaded. The pictures are our
 * own, in the colours that are there, and only the video memory changes: the game's memory is the same with and without them.
 *
 * Which button is which is the table of ctr_set_buttons (port/runtime/3ds/ctr.c), and the two have to agree. The game's own
 * button settings need nothing here: a picture stands for a button of the pad, and the game looks up which one that is.
 */
#include <libetc.h>
#include <libgpu.h>

#include "runtime.h"

int port_signs_3ds;

/* The 3DS's names for the PS1's buttons, in the order of the pad's bits and of the icons: L2, R2, L1, R1, triangle, circle, cross
 * and square. */
#define SIGNS 8
static const char *const names[SIGNS] = {"ZL", "ZR", "L", "R", "B", "X", "A", "Y"};

#define LINES 11 /* of a large picture */
#define SMALL 8  /* of a small one */

/* In the palette of the symbols: 1 is white, c to f go from grey to nearly black, and 0 lets the picture behind through. */
static const char *const round_shape[] = {
    "00000cddddc00000", "0000cdffffdc0000", "000cffffffffd000", "00dffffffffffd00", "00dffffffffffd00",
    "00dffffffffffe00", "00dffffffffffe00", "00effffffffffe00", "000effffffffe000", "0000eeffffee0000",
    "00000eeeeee00000"};
static const char *const flat_shape[] = {
    "0cddddddddddddc0", "ceffffffffffffed", "dffffffffffffffe", "dffffffffffffffe", "dffffffffffffffe",
    "dffffffffffffffe", "dffffffffffffffe", "dffffffffffffffe", "dffffffffffffffe", "deffffffffffffee",
    "0eeeeeeeeeeeeee0"};
static const char *const small_round_shape[] = {
    "00cddc00", "0dffffd0", "cffffffd", "dffffffe", "dffffffe", "dffffffe", "0dffffe0", "00eeee00"};
static const char *const small_flat_shape[] = {
    "0cddddddddddddc0", "dffffffffffffffe", "dffffffffffffffe", "dffffffffffffffe",
    "dffffffffffffffe", "dffffffffffffffe", "dffffffffffffffe", "0eeeeeeeeeeeeee0"};

static const struct {
    char letter;
    const char *lines[7], *small[5];
} letters[] = {
    {'A', {"  11  ", " 1111 ", "11  11", "11  11", "111111", "11  11", "11  11"}, {" 11 ", "1  1", "1111", "1  1", "1  1"}},
    {'B', {"11111 ", "11  11", "11  11", "11111 ", "11  11", "11  11", "11111 "}, {"111 ", "1  1", "111 ", "1  1", "111 "}},
    {'L', {"11   ", "11   ", "11   ", "11   ", "11   ", "11   ", "11111"}, {"1   ", "1   ", "1   ", "1   ", "1111"}},
    {'R', {"11111 ", "11  11", "11  11", "11111 ", "11 11 ", "11  11", "11  11"}, {"111 ", "1  1", "111 ", "1 1 ", "1  1"}},
    {'X', {"11  11", "11  11", " 1111 ", "  11  ", " 1111 ", "11  11", "11  11"}, {"1  1", "1  1", " 11 ", "1  1", "1  1"}},
    {'Y', {"11  11", "11  11", "11  11", " 1111 ", "  11  ", "  11  ", "  11  "}, {"1  1", "1  1", " 11 ", " 11 ", " 11 "}},
    {'Z', {"11111", "   11", "  11 ", "  11 ", " 11  ", "11   ", "11111"}, {"1111", "   1", " 11 ", "1   ", "1111"}},
};

static int is_round(const char *name) {
    return name[0] != 'L' && name[0] != 'R' && !name[1];
}

/* The dots of a line, from that place on. Returns where it ends. */
static int put(unsigned char *dots, int x, const char *line) {
    for (; *line; line++, x++) {
        if (*line != ' ') {
            dots[x] = (unsigned char)(*line >= 'a' ? *line - 'a' + 10 : *line - '0');
        }
    }
    return x;
}

static void put_name(unsigned char dots[][16], const char *name, int x, int y, int small) {
    int line, end = x;
    for (; *name; name++, x = end + 1) {
        int i = 0;
        while (letters[i].letter != *name) {
            i++;
        }
        for (line = 0; line < (small ? 5 : 7); line++) {
            end = put(dots[y + line], x, small ? letters[i].small[line] : letters[i].lines[line]);
        }
    }
}

static void load(int x, int y, int w, int h, void *pixels) {
    RECT rect;
    rect.x = (short)x;
    rect.y = (short)y;
    rect.w = (short)w;
    rect.h = (short)h;
    LoadImage(&rect, (u_long *)pixels);
    DrawSync(0);
}

/* --- the sheet of icons ---------------------------------------------------------------------------- */

#define SHEET_X 896 /* its place in the video memory (ICON_TPAGE_X and _Y, include/ui/icon.h) */
#define SHEET_Y 256

static void draw_icon(const uint32_t *table, int icon, const char *name, int small) {
    static const char *const *const shapes[2][2] = {{flat_shape, round_shape}, {small_flat_shape, small_round_shape}};
    const char *const *shape = shapes[small][is_round(name)];
    const uint32_t *cell = (const uint32_t *)((const unsigned char *)table + (table[1 + icon] & 0xFFFF));
    const int u = cell[0] & 0xFF, v = cell[0] >> 8 & 0xFF, width = cell[1] & 0xFF, lines = small ? SMALL : LINES;
    const int at = name[1] ? small ? 3 : 2 : name[0] == 'L' ? 6 : small && is_round(name) ? 2 : small ? 6 : 5;
    unsigned char dots[LINES][16], pixels[LINES * 8];
    int x, y;
    for (y = 0; y < lines; y++) {
        put(dots[y], 0, shape[y]);
    }
    put_name(dots, name, at, small ? 1 : 2, small);
    for (y = 0; y < lines; y++) {
        for (x = 0; x < width; x += 2) {
            pixels[(y * width + x) / 2] = (unsigned char)(dots[y][x] | dots[y][x + 1] << 4);
        }
    }
    load(SHEET_X + u / 4, SHEET_Y + v, width / 4, lines, pixels);
}

void port_signs_icons(const void *table, int first, int first_small) {
    int i;
    for (i = 0; port_signs_3ds && i < SIGNS; i++) {
        draw_icon(table, first + i, names[i], 0);
        draw_icon(table, first_small + i, names[i], 1);
    }
}

/* --- the tutorial's pages about the controls ------------------------------------------------------- */

/* Where they have a symbol or a name to be replaced, all of them or only the last: the left and upper edge of its letters, which are 7
 * lines high, and the button as in names[]. Ours are in letters, as the names are. */
static const struct {
    short x, y;
    signed char sign, last;
} places[] = {
    {20, 4, 0, 0},    {20, 13, 2, 0},   {233, 4, 1, 0},   {233, 13, 3, 0},  {233, 22, 4, 0},  {233, 31, 5, 0},  {233, 40, 6, 0},
    {233, 49, 7, 0},  {10, 125, 5, 0},  {10, 133, 6, 0},  {10, 142, 7, 0},  {10, 151, 4, 0},  {10, 160, 2, 0},  {10, 169, 0, 0},
    {10, 178, 3, 0},  {10, 187, 1, 0},  {171, 207, 4, 0}, {152, 170, 0, 1}, {187, 170, 1, 1}, {152, 188, 1, 1}, {187, 188, 0, 1},
};
#define LAST_PAGE 2

/* A TIM with 256 colours: its palette is at byte 20, and after it the picture's place and size and then its pixels. */
#define PAGE_X 832
#define PAGE_W 320
#define PAGE_H 216
#define PAGE_COLOURS 256
#define PAGE_PICTURE (20 + PAGE_COLOURS * 2)

static int half(const unsigned char *at) {
    return at[0] | at[1] << 8;
}

/* The palette's lightest colour. */
static unsigned char lightest(const unsigned char *palette) {
    int i, best = 0, most = -1;
    for (i = 0; i < PAGE_COLOURS; i++) {
        const int colour = half(palette + i * 2), light = (colour & 31) + (colour >> 5 & 31) + (colour >> 10 & 31);
        if (light > most) {
            most = light;
            best = i;
        }
    }
    return (unsigned char)best;
}

void port_signs_page(const void *tim, int number) {
    const unsigned char *page = tim, *size = page + PAGE_PICTURE + 4, *pixels = page + PAGE_PICTURE + 12;
    const unsigned char white = lightest(page + 20);
    size_t i;
    int x, y;
    if (!port_signs_3ds || half(size) != PAGE_X || half(size + 4) * 2 != PAGE_W || half(size + 6) != PAGE_H) {
        return;
    }
    for (i = 0; i < sizeof places / sizeof *places; i++) {
        const char *name = names[places[i].sign];
        const int width = is_round(name) ? 8 : 12, left = places[i].x & ~1, all = (places[i].x + width + 1 - left) & ~1;
        unsigned char dots[SMALL][16] = {{0}}, area[SMALL * 16];
        if (places[i].last && number != LAST_PAGE) {
            continue;
        }
        put_name(dots, name, 0, 0, 0);
        for (y = 0; y < SMALL; y++) {
            const unsigned char *line = pixels + (places[i].y + y) * PAGE_W;
            for (x = 0; x < all; x++) {
                const int at = left + x - places[i].x;
                area[y * all + x] = at < 0 || at >= width ? line[left + x] : dots[y][at] ? white : line[places[i].x - 1];
            }
        }
        load(PAGE_X + left / 2, places[i].y, all / 2, SMALL, area);
    }
}
