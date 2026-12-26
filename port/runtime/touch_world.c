/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The world's map on the lower screen (port/include/port_world_map.h draws it): when it is there, and what SELECT does
 * meanwhile. It takes the place of the room's map (port_bottom.field, touch.c), with the same Menu below it.
 */
#include "runtime.h"

static int before_full = -1; /* which of the game's own maps SELECT left for the full one */

int port_world_shown(int shows, int can_menu, int *again) {
    if (!port_touch_on || !port_map_on || !shows) {
        port_bottom.field = 0;
        return 0;
    }
    *again = port_map_lost() || !port_bottom.field;
    if (*again) { /* a battle or a room had other pictures there, and the letters may have changed */
        port_layer_again(PORT_LAYER_STILL);
        port_layer_again(PORT_LAYER_MOVING);
    }
    port_bottom.field = 1;
    port_bottom.no_menu = !can_menu;
    return 1;
}

void port_world_left(int menu_follows) {
    if (!menu_follows) {
        port_bottom.field = 0;
    }
    port_bottom.no_menu = 0;
    before_full = -1;
}

int port_world_below(void) {
    return port_map_shows() && plat_layer_there();
}

/* In the original it goes from no map to the globe, the small map, the full one and back to none. The first three look the
 * same while the lower screen has the map, so it opens and closes the full one. */
int port_world_select(int map) {
    enum { SMALL = 2, FULL = 3 };
    if (map == FULL || !port_world_below()) {
        return map;
    }
    before_full = map;
    return SMALL;
}

int port_world_selected(int map) {
    if (map == 0 && before_full >= 0) { /* it is closed again, or couldn't open just then */
        map = before_full;
        before_full = -1;
    }
    return map;
}
