/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The lower screen while the game runs (port/runtime/touch.c, docs/touch-ui-research.md): the port's own buttons at
 * the foot, and above them the game's menu when it is open, or else nothing. PSY-Z draws those
 * (Psyz_3dsSetLowerScreen). The log and the statistics are written to memory all the time, and copied to the
 * screen while the Log button has them open.
 */
#include <3ds.h>
#include <stdlib.h>
#include <string.h>

/* PSY-Z's s32 and u32 are other types than libctru's. */
#define s32 psyz_s32
#define u32 psyz_u32
#include <psyz/video.h>
#undef s32
#undef u32

#include "../runtime.h"
#include "ctr.h"

#define STRIP_H (PORT_BOTTOM_H - PORT_BOTTOM_STRIP)
#define RGB(r, g, b) ((r) | (g) << 5 | (b) << 10) /* the PS1's 15 bits */

static u16 *log_pixels; /* the screen as the console draws it: columns, each from the bottom up */
static u16 strip[STRIP_H][PORT_BOTTOM_W];
static PortBottom drawn;

static void fill(int x, int y, int w, int h, u16 colour) {
    int i, j;
    for (j = y; j < y + h; j++) {
        for (i = x; i < x + w; i++) {
            strip[j][i] = colour;
        }
    }
}

/* The letters of libctru's console, 8 by 8, at twice their size. */
static void write_text(int x, int y, const char *text, u16 colour) {
    const u8 *font = consoleGetDefault()->font.gfx;
    int i, j;
    for (; *text; text++, x += 16) {
        for (j = 0; j < 16; j++) {
            for (i = 0; i < 16; i++) {
                if (font[(u8)*text * 8 + j / 2] & 0x80 >> i / 2) {
                    strip[y + j][x + i] = colour;
                }
            }
        }
    }
}

static void draw_button(int button, const char *text) {
    int width, x = port_bottom_button_x(button, &width);
    const int pressed = port_bottom.pressed == button;
    fill(x, 1, width, STRIP_H - 2, RGB(20, 20, 20));
    fill(x + 1, 2, width - 2, STRIP_H - 4, pressed ? RGB(20, 20, 20) : RGB(7, 7, 8));
    write_text(x + (width - 16 * (int)strlen(text)) / 2, 4, text, pressed ? RGB(0, 0, 0) : RGB(28, 28, 28));
}

/* An arrow to the left or the right, on a button like the others. */
static void draw_arrow(int button) {
    int i, width, x = port_bottom_button_x(button, &width);
    draw_button(button, "");
    for (i = 0; i < 8; i++) {
        fill(x + width / 2 + (button == PORT_BUTTON_L ? i - 4 : 3 - i), STRIP_H / 2 - 1 - i, 1, 2 * i + 2,
             port_bottom.pressed == button ? RGB(0, 0, 0) : RGB(28, 28, 28));
    }
}

static void draw_strip(void) {
    memset(strip, 0, sizeof strip);
    if (port_bottom.menu && !port_bottom.log) {
        draw_button(PORT_BUTTON_BACK, "Back");
        if (port_bottom.sides) {
            draw_arrow(PORT_BUTTON_L);
            draw_arrow(PORT_BUTTON_R);
        }
    }
    draw_button(PORT_BUTTON_LOG, port_bottom.log ? "Close" : "Log");
}

/* The log's picture, with the strip in its place, to the buffer that isn't on the screen. */
static void show_log(void) {
    u16 *to = (u16 *)gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);
    int x, y;
    memcpy(to, log_pixels, PORT_BOTTOM_W * PORT_BOTTOM_H * sizeof *to);
    for (x = 0; x < PORT_BOTTOM_W; x++) {
        for (y = 0; y < STRIP_H; y++) {
            u16 c = strip[y][x];
            to[x * PORT_BOTTOM_H + STRIP_H - 1 - y] = (u16)((c & 31) << 11 | (c >> 5 & 31) << 6 | (c >> 10 & 31));
        }
    }
    svcFlushProcessDataCache(CUR_PROCESS_HANDLE, (u32)to, PORT_BOTTOM_W * PORT_BOTTOM_H * sizeof *to);
    gfxScreenSwapBuffers(GFX_BOTTOM, false);
}

void plat_bottom_changed(void) {
    if (!log_pixels || memcmp(&drawn, &port_bottom, sizeof drawn) == 0) {
        return;
    }
    drawn = port_bottom;
    draw_strip();
    Psyz_3dsLoadPanel(0, PORT_BOTTOM_STRIP, PORT_BOTTOM_W, STRIP_H, strip[0]);
    Psyz_3dsSetLowerScreen(port_bottom.log    ? PSYZ_3DS_LOWER_LOG
                           : port_bottom.menu ? PSYZ_3DS_LOWER_DISPLAY
                                              : PSYZ_3DS_LOWER_PANEL);
    Psyz_3dsHoldUpperScreen(port_bottom.still);
}

void ctr_bottom_start(void) {
    if (!port_touch_on) {
        return;
    }
    log_pixels = calloc(PORT_BOTTOM_W * PORT_BOTTOM_H, sizeof *log_pixels);
    if (!log_pixels || Psyz_3dsSetLowerScreen(PSYZ_3DS_LOWER_PANEL) != 0) {
        port_log("no memory for the menu on the lower screen\n");
        port_touch_on = 0;
        return;
    }
    Psyz_3dsSetLogBuffer(log_pixels);
    Psyz_3dsSetLowerArea(0, 0, PORT_BOTTOM_W, PORT_BOTTOM_STRIP);
    port_bottom.pressed = -1;
    drawn.pressed = -2; /* nothing is drawn yet */
    plat_bottom_changed();
}

void ctr_bottom_vsync(void) {
    touchPosition at;
    if (!log_pixels) {
        return;
    }
    hidTouchRead(&at);
    port_touch_vsync((hidKeysHeld() & KEY_TOUCH) != 0, at.px, at.py);
    plat_bottom_changed();
    if (port_bottom.log) {
        show_log();
    }
}

int ctr_log_rows(void) {
    return log_pixels ? PORT_BOTTOM_STRIP / 8 : PORT_BOTTOM_H / 8;
}

void ctr_bottom_log_only(void) {
    if (!log_pixels) {
        return;
    }
    Psyz_3dsSetLowerScreen(PSYZ_3DS_LOWER_LOG);
    memset(strip, 0, sizeof strip);
    svcSleepThread(50000000); /* the picture that the GPU may still have */
    show_log();
}
