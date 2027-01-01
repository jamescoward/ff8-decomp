/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Where a room, the world map and a battle keep their own pace, whatever the player has chosen (port/runtime/speed.c).
 */
#ifndef PORT_SPEED_H
#define PORT_SPEED_H

#include "gamestate.h"

#define PORT_SPEED_COUNTDOWN 0x40 /* FIELD_STATE_COUNTDOWN in include/field.h */

/* The game counts down with its steps, and so it would be over in a third of the time. */
static s32 port_speed_countdown(void) {
    return (g_gameState.fieldVars.stateFlags & PORT_SPEED_COUNTDOWN) != 0;
}

#endif
