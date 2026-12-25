/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Touch where somebody gets a name. The build includes this in its copy of src/menu/menuitem/entity_naming.c
 * (port/config/patches.txt), and func_801E9F94, that screen's update function, calls port_touch_naming with the
 * buttons it has read. As in the main menu, the stylus moves the game's own cursor and a tap adds the button that
 * confirms. The places are those where func_801E9CD4 puts the hand.
 */
#ifndef PORT_TOUCH_NAMING_H
#define PORT_TOUCH_NAMING_H

#include "psxsdk/libetc.h"

static void port_touch_naming(EntityNamingMenuState *s, const CharacterGrid *grid, u16 *inputRepeat, u16 *inputNew) {
    int x, y, touch, panel, at, row;
    if (s->state != 3 && s->state != 5) {
        return; /* the screen fades, or the hand is on its way from one side to the other */
    }
    port_touch_claim();
    touch = port_touch_picture(&x, &y);
    x += 9; /* half a letter's width, since the hand points at the left of one */
    y -= 96;
    if (touch == PORT_TOUCH_NONE || y < 0) {
        return;
    }
    if (x >= 114) { /* the letters, in pairs of lines */
        row = y / 40 * 2 + y % 40 / 16;
        at = (x - 114) / 18;
        if (at > 13 || y % 40 >= 32 || row > grid->maxRowIndex) {
            return;
        }
        at += row * 14;
        panel = 0;
    } else { /* and what to do with them */
        at = y / 16;
        if (x < 34 || at > 5) {
            return;
        }
        panel = 1;
    }
    if (s->cursorPanelIndex != panel || at != (panel ? s->menuOptionCursorIndex : s->charGridCursorIndex)) {
        s->cursorPanelIndex = panel;
        s->state = panel ? 5 : 3;
        if (panel) {
            s->menuOptionCursorIndex = at;
        } else {
            s->charGridCursorIndex = at;
        }
        sendSpuCommand(1);
    }
    if (touch == PORT_TOUCH_TAP) {
        *inputRepeat |= PADRdown;
        *inputNew |= PADRdown;
    }
}

#endif
