/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The lower screen's touch (docs/touch-ui-research.md): what the stylus does with the port's own buttons at the
 * foot of the screen, and with the game's picture above them, which the game asks for itself
 * (port_touch_picture and port_touch_back, port_mem.h). The platform draws the screen (3ds/bottom.c).
 *
 * A tap counts when the stylus is lifted where it still is on the same thing.
 */
#include <stdlib.h>

#include "runtime.h"

/* A tap that the game hasn't asked for after so many vblanks is forgotten: the menu was busy, and may show something
 * else by now. */
#define STALE 10

int port_touch_on = 1;
PortBottom port_bottom;

enum { NOTHING, PICTURE, BUTTONS }; /* then the button's number */

/* The game's menu picture is 384 by 216, and the lower screen shows it 320 by 216. */
#define PICTURE_W 384

static int down, began, at_x, at_y;
static int from_x, from_y;
static int tapped, tap_age, back, side, swiped;

/* So many pixels to one side, and at most half as many up or down, turn a page. */
#define SWIPE 48

int port_bottom_button_x(int button, int *width) {
    static const short place[PORT_BUTTON_COUNT][2] = {{4, 96}, {108, 44}, {160, 44}, {220, 96}};
    *width = place[button][1];
    return place[button][0];
}

static int shown(int button) {
    if (button == PORT_BUTTON_LOG) {
        return 1;
    }
    return port_bottom.menu && !port_bottom.log && (button == PORT_BUTTON_BACK || port_bottom.sides);
}

static int find(int x, int y) {
    int i;
    if (y < PORT_BOTTOM_STRIP) {
        return port_bottom.menu && !port_bottom.log ? PICTURE : NOTHING;
    }
    for (i = 0; i < PORT_BUTTON_COUNT; i++) {
        int width, left = port_bottom_button_x(i, &width);
        if (shown(i) && x >= left && x < left + width) {
            return BUTTONS + i;
        }
    }
    return NOTHING;
}

void port_touch_vsync(int held, int x, int y) {
    static const char *const names[PORT_BUTTON_COUNT] = {"Back", "L", "R", "Log"};
    int target;
    if (!port_touch_on) {
        return;
    }
    port_script_touch(&held, &x, &y);
    port_remote_touch(&held, &x, &y);
    if (tapped && ++tap_age > STALE) {
        tapped = 0;
    }
    if (held) {
        at_x = x;
        at_y = y;
        if (!down) {
            began = find(x, y);
            from_x = x;
            from_y = y;
        }
        if (began == PICTURE && abs(x - from_x) >= SWIPE && port_touch_can_swipe(from_x * PICTURE_W / PORT_BOTTOM_W, from_y) && abs(y - from_y) <= abs(x - from_x) / 2) {
            swiped = x - from_x;
            began = NOTHING; /* lifting the stylus is no tap then */
            port_log("touch: a swipe to the %s from %d,%d\n", swiped < 0 ? "left" : "right", from_x, from_y);
        }
    }
    target = find(at_x, at_y);
    if (down && !held && target == began) {
        if (began == PICTURE) {
            tapped = 1;
            tap_age = 0;
        } else if (began == BUTTONS + PORT_BUTTON_BACK) {
            back = 1;
        } else if (began == BUTTONS + PORT_BUTTON_L) {
            side = 0x0004; /* L1 */
        } else if (began == BUTTONS + PORT_BUTTON_R) {
            side = 0x0008; /* R1 */
        } else if (began == BUTTONS + PORT_BUTTON_LOG) {
            port_bottom.log = !port_bottom.log;
        }
        if (began != NOTHING) {
            port_log("touch: %s at %d,%d\n", began == PICTURE ? "the menu" : names[began - BUTTONS], at_x, at_y);
        }
    }
    down = held;
    port_bottom.pressed = held && began >= BUTTONS && target == began ? began - BUTTONS : -1;
}

int port_touch_picture(int *x, int *y) {
    int touch = tapped ? PORT_TOUCH_TAP : down && began == PICTURE && find(at_x, at_y) == PICTURE ? PORT_TOUCH_HELD
                                                                                                 : PORT_TOUCH_NONE;
    tapped = 0;
    *x = at_x * PICTURE_W / PORT_BOTTOM_W;
    *y = at_y;
    return touch;
}

int port_touch_swipe(int *x, int *y) {
    int way = swiped;
    swiped = 0;
    *x = from_x * PICTURE_W / PORT_BOTTOM_W;
    *y = from_y;
    return way;
}

int port_touch_side_pressed(void) {
    int pressed = side;
    side = 0;
    return pressed;
}

int port_touch_back(void) {
    int pressed = back ? 0x0010 : 0; /* Triangle, which goes back */
    back = 0;
    return pressed;
}

int port_touch_lesson(void) {
    int x, y, pressed = port_touch_back();
    return port_touch_picture(&x, &y) == PORT_TOUCH_TAP ? pressed | 0x0040 : pressed;
}

/* All menus go to the lower screen: the main one, and naming, shops, saving at a save point, the title and the lessons. */
void port_menu_coming(void) {
    if (port_touch_on) {
        port_bottom.still = 1;
        plat_bottom_changed();
    }
}

void port_menu_open(int behind) {
    if (port_touch_on) {
        port_bottom.still = behind;
        port_bottom.menu = 1;
        plat_bottom_changed();
    }
}

void port_menu_close(void) {
    if (port_bottom.menu) {
        port_bottom.still = port_bottom.menu = 0;
        port_bottom.sides = 0;
        tapped = back = side = swiped = 0;
        began = NOTHING;
        plat_bottom_changed();
    }
}
