/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The 3DS's Circle Pad as the left stick of a DualShock. The game walks in the direction of the stick, and runs when it is pushed
 * far enough. The dialogs, menus, battles and cards take the stick for the d-pad in most places, but not in all, and until
 * the port had a stick the Circle Pad was the d-pad everywhere. So it goes on giving the d-pad's directions as well.
 * A field goes by the stick when it has both. The world map goes by the d-pad, so there those directions are taken out again
 * (port_stick_dpad, port/config/patches.txt).
 */
#include <math.h>

#include "runtime.h"

/* The Circle Pad gives some 156 each way when it is pushed as far as it goes, and less when it is worn. FULL is the most that
 * the stick can say: the game runs from 121 of 127 on, which is at 115 here, and walks from 49 on, at 59. */
#define DEAD 20
#define FULL 120
#define MIDDLE 0x80
#define MOST 127
/* Where the field takes the stick for the d-pad (func_80099180). */
#define PUSHED 64

unsigned int port_stick_dpad;

void port_stick_axes(int right, int up, unsigned char *x, unsigned char *y) {
    const float far = sqrtf((float)(right * right + up * up));
    float scale;
    *x = *y = MIDDLE;
    if (far <= DEAD) {
        return;
    }
    scale = far >= FULL ? MOST / far : MOST * (far - DEAD) / (FULL - DEAD) / far;
    *x = (unsigned char)(MIDDLE + (int)lrintf((float)right * scale));
    *y = (unsigned char)(MIDDLE - (int)lrintf((float)up * scale));
    /* Pushed only a little, the menus take it for the d-pad themselves, and CalculateVectorAngle is off by a quarter turn when
     * one axis is exactly in the middle. That hardly happens with a DualShock. */
    if (!port_stick_ways(*x, *y)) {
        *x += *x == MIDDLE;
        *y += *y == MIDDLE;
    }
}

unsigned int port_stick_ways(unsigned char x, unsigned char y) {
    return (y <= MIDDLE - PUSHED ? 0x1000u : 0) | (x >= MIDDLE + PUSHED ? 0x2000u : 0) | (y >= MIDDLE + PUSHED ? 0x4000u : 0) |
           (x <= MIDDLE - PUSHED ? 0x8000u : 0);
}
