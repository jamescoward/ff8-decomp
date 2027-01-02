/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The painting of a Guardian Force from its card of Triple Triad, twice as large, over the upper screen's layer (port/include/port_gf.h).
 * It comes from the player's disc: the menus' archive has the cards, eleven to a sheet of 256 by 192 pixels with 256 colours, which the
 * disc's worker reads aside. Nothing of the game's memory is used.
 */
#include <stdlib.h>

#include "runtime.h"

#define CARD 64
#define FRAME 3 /* of the card, which is left out */
#define ACROSS 4 /* cards in a line of a sheet */
#define SHEET_W (CARD * ACROSS)
#define SHEET_FIRST 48 /* the first sheet's number in the archive's table */
#define SHEET_SECTORS 25
#define PALETTE 20 /* of the TIM, and its pixels */
#define PIXELS (PALETTE + 512 + 12)
#define SIZE ((CARD - 2 * FRAME) * 2)

/* The sheet and the place there, in the order of the Guardian Forces. Brothers are two cards, and the first stands for both. */
static const struct {
    unsigned char sheet, place;
} cards[] = {
    {7, 5}, {7, 6}, {7, 7}, {7, 8}, {7, 9}, {8, 1}, {8, 0}, {8, 2}, {8, 4}, {8, 5}, {8, 6}, {8, 9}, {8, 8}, {6, 1}, {4, 9}, {8, 10},
};

static int shown, age; /* the painting is there, and nobody has asked for it for so many pictures */

void port_painting_frame(void) {
    if (shown && ++age > 2) {
        shown = 0;
        plat_upper_model(0, 0, 0, 0, NULL);
    }
}

void port_painting_show(int gf, unsigned int archive, const unsigned int *table, int x, int y, int brightness) {
    static unsigned char *data[2]; /* two sheets, since most are on these, each with what has been read of it */
    static unsigned int lba[2], there[2];
    static unsigned short pixels[SIZE * SIZE];
    static int last_gf, last_brightness;
    const unsigned char *palette, *card;
    unsigned int at;
    int i, slot;
    if (gf < 0 || gf >= (int)(sizeof cards / sizeof *cards)) {
        return;
    }
    age = 0;
    if (shown && (gf != last_gf || brightness != last_brightness)) {
        shown = 0;
    }
    if (shown) {
        return;
    }
    at = archive + (table[(SHEET_FIRST + cards[gf].sheet) * 2] & ~1u) / PORT_SECTOR;
    slot = lba[0] == at ? 0 : lba[1] == at ? 1 : cards[gf].sheet != 8;
    if (!data[slot] && !(data[slot] = malloc(SHEET_SECTORS * PORT_SECTOR))) {
        return;
    }
    if (lba[slot] != at) {
        lba[slot] = at;
        there[slot] = 0;
    }
    if (there[slot] < SHEET_SECTORS) {
        there[slot] += port_disc_aside(at + there[slot], SHEET_SECTORS - there[slot], data[slot] + there[slot] * PORT_SECTOR);
    }
    if (there[slot] < SHEET_SECTORS) {
        plat_upper_model(0, 0, 0, 0, NULL); /* not the one before */
        return;
    }
    palette = data[slot] + PALETTE;
    card = data[slot] + PIXELS + (cards[gf].place / ACROSS * CARD + FRAME) * SHEET_W + cards[gf].place % ACROSS * CARD + FRAME;
    for (i = 0; i < SIZE * SIZE; i++) {
        const int index = card[i / SIZE / 2 * SHEET_W + i % SIZE / 2] * 2, c = palette[index] | palette[index + 1] << 8;
        const int r = (c & 31) * brightness >> 12, g = (c >> 5 & 31) * brightness >> 12, b = (c >> 10 & 31) * brightness >> 12;
        pixels[i] = (unsigned short)(0x8000 | b << 10 | g << 5 | r);
    }
    plat_upper_model(x, y, SIZE, SIZE, pixels);
    shown = 1;
    last_gf = gf;
    last_brightness = brightness;
}
