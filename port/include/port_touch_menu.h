/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Touch on the main menu. The build includes this in its copy of src/menu/menumain/menumain2b.c
 * (port/config/patches.txt), and func_801F2458, the main menu's update function, calls port_touch_main_menu
 * with the buttons it has read. The stylus moves the game's own cursor, and a tap adds one press of the
 * button that confirms, so the game decides what happens and plays its own sounds, as with the buttons.
 */
#ifndef PORT_TOUCH_MENU_H
#define PORT_TOUCH_MENU_H

#include "port_exam.h"
#include "psxsdk/libetc.h"

/* The line of the list on the right at a place in the picture, or -1. func_801F2FAC draws them. */
static int port_touch_menu_line(const MainMenuCtx *s, int x, int y) {
    int line = y >= 12 ? (y - 12) / 14 : -1;
    return x >= 270 && x < 360 && line < s->field41 ? line : -1;
}

/* The party member at a place in the picture, or -1: 0 to 2 fight, and 3 on wait, with `waiting`. The places are
 * func_801F1E88's, which puts the hand there. */
static int port_touch_member(const MainMenuCtx *s, int x, int y, int waiting) {
    const int height = s->unk34 == 0 ? 52 : 26;
    int member;
    if (x < 32 || x >= 264 || y < 34) {
        return -1;
    }
    if (y < 34 + 3 * height) {
        return (y - 34) / height;
    }
    if (!waiting || y < 114) {
        return -1;
    }
    member = 3 + (y - 114) / 24 * 2 + (x >= 32 + 120);
    return member < 3 + (s->unk4A - 3) * 2 ? member : -1;
}

/* Put the hand's place in the game's variable, with the sound the d-pad makes. */
#define PORT_TOUCH_POINT(place, at)   \
    do {                              \
        if ((place) != (at)) {        \
            (place) = (at);           \
            sendSpuCommand(1);        \
        }                             \
    } while (0)

/* The report on the SeeD exam, once that is over: Square, which does nothing here in the original, opens it, and any of the four
 * buttons or a tap closes it. The menu gets no buttons meanwhile. Returns whether it is there. */
static s32 port_exam_menu(s32 choosing, u16 *inputRepeat, u16 *inputNew) {
    static PortExam exam;
    s32 x, y;
    if (port_report_there()) {
        port_touch_claim();
        if (port_map_lost()) {
            port_exam_draw(&exam);
        }
        if (port_touch_picture(&x, &y) == PORT_TOUCH_TAP || (*inputNew & (PADRup | PADRdown | PADRleft | PADRright))) {
            sendSpuCommand(3);
            port_report_close();
        }
        *inputRepeat = *inputNew = 0;
        return 1;
    }
    if (choosing) {
        port_exam_read(&exam);
        if (port_exam_past(&exam, PORT_EXAM_WORD(256)) && ((*inputNew | port_touch_square(PORT_SQUARE_REPORT)) & PADRleft)) {
            sendSpuCommand(2);
            port_report_open(&exam);
            port_exam_draw(&exam);
            *inputRepeat = *inputNew = 0;
        }
    }
    return port_report_there();
}

static void port_touch_main_menu(MainMenuCtx *s, u16 *inputRepeat, u16 *inputNew) {
    int x, y, touch, at = -1;
    if (port_exam_menu(s->state == 3, inputRepeat, inputNew)) {
        return;
    }
    if (s->state != 3 && s->state != 10 && s->state != 15 && s->state != 16 && s->state != 19) {
        return; /* the menu fades, or another screen is open */
    }
    port_touch_claim();
    touch = port_touch_picture(&x, &y);
    if (touch == PORT_TOUCH_NONE) {
        return;
    }
    switch (s->state) {
    case 3: /* choosing a line */
        at = port_touch_menu_line(s, x, y);
        if (at >= 0) {
            PORT_TOUCH_POINT(s->field40, at);
        }
        break;
    case 10: /* choosing whose screen to open. Some lines are only for the three who fight */
        at = port_touch_member(s, x, y, s->unk34 == 1 && !(D_801FAB98[s->field40].unk1 & 0x40));
        if (at >= 0) {
            PORT_TOUCH_POINT(s->field43, at);
            if (at >= 3) {
                s->field4B = (at - 3) % 2;
            }
        }
        break;
    case 15: /* changing the order: the first */
        at = port_touch_member(s, x, y, 0);
        if (at >= 0) {
            PORT_TOUCH_POINT(s->unk30, at);
        }
        break;
    case 16: /* and the one to change places with */
        at = port_touch_member(s, x, y, 0);
        if (at >= 0) {
            PORT_TOUCH_POINT(s->unk31, at);
        }
        break;
    case 19: /* a message, which any button closes */
        at = 0;
        break;
    }
    if (touch == PORT_TOUCH_TAP && at >= 0) {
        *inputRepeat |= PADRdown;
        *inputNew |= PADRdown;
    }
}

#endif
