/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The names of the places, for the room's map on the lower screen (port/include/port_field_map.h). The game has them in
 * the menus' overlay, which isn't in memory in a room: D_801F8BB8, a count and then as many offsets from there, 16 bits
 * each. This keeps a copy of its own, from the disc.
 */
#include <stdlib.h>

#include "runtime.h"

#define NAMES_AT 0x801F8BB8u

static unsigned char *names; /* the table, and all that follows it in the overlay */

static uint32_t half(uint32_t at) {
    return names[at] | (uint32_t)names[at + 1] << 8;
}

void port_places_load(void) {
    const PsxOverlay *menus = psx_overlay_by_name("menumain");
    const uint32_t from = NAMES_AT - menus->vram;
    uint32_t size, i;
    unsigned char *file = port_touch_on ? port_overlay_file(menus, &size) : NULL;
    if (!file) {
        return;
    }
    names = file + from;
    file[size - 1] = 0;
    for (i = 0; i <= half(0); i++) {
        if (2 * i + 2 > size - from || (i && half(2 * i) >= size - from)) {
            port_log("places: no table of names in the menus' overlay\n");
            free(file);
            names = NULL;
            return;
        }
    }
}

unsigned char *port_place_name(int place) {
    static unsigned char none;
    if (!names) {
        return &none;
    }
    /* func_801F6324 does the same with a number that is too large */
    return names + half(2 + 2 * ((uint32_t)place < half(0) ? (uint32_t)place : 0));
}
