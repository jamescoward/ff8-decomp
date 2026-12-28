/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Another program plays the game (port/tools/play.py). The two talk over a link the platform made: two file
 * descriptors on the host (--remote), a connection to a PC on the 3DS (remote.txt). The game stops at a
 * vblank, says "ok VBLANK", and does what each line it gets says until one lets it go on:
 *
 *   run N            go on for N vblanks with the buttons held so far
 *   pad BUTTONS      hold BUTTONS on pad 1, libetc's PAD* bits
 *   touch X Y        hold the stylus at that pixel of the lower screen, 320 by 240; -1 -1 lifts it
 *   extras WHICH     as --extras (script.c)
 *   hand             say "hand X Y", where the menu's hand points (touch_menu.c)
 *   sight            say "sight KIND STEADY", what can be touched in a battle (port_battle_sight, port_mem.h), and six
 *                    numbers for each area. KIND is -1 without a battle
 *   read ADDR LEN    say LEN bytes of the PS1's main RAM at ADDR, in hexadecimal on one line
 *   write ADDR HEX   put these bytes there, two digits each and at most 20, for a test's own start (port/tools/play_sets.py)
 *   upper            the same for what a menu has on the upper screen beside its own picture on the lower one
 *   told             the numbers that this was drawn from (port_upper_tell, port_mem.h): "told" and then all of them
 *   exam             the same for the report on the SeeD exam (port_exam_told, runtime.h)
 *   lower            the same for the lower screen's map, as the 3DS would show it. The first time there is none yet:
 *                    from then on it is drawn, a few pictures later
 *   frame            say "frame WIDTH HEIGHT", and then the frame shown, 3 bytes for each pixel
 *
 * The end of the link ends the program with status 0.
 */
#include <stdio.h>
#include <stdlib.h>

#include <psyz/video.h>

#include "runtime.h"

static const PortRemote *link;
static unsigned int left; /* vblanks until it stops again */
static unsigned int held;
static int touch_x = -1, touch_y = -1;

void port_remote_start(const PortRemote *with) {
    link = with;
}

int port_remote_active(void) {
    return link != NULL;
}

static void say(const char *text) {
    link->send(text, port_strlen(text));
}

/* A pointer read from psx_ram is the program's own: like a PS1 address, its low 21 bits say where in RAM. */
static void send_ram(unsigned int addr, unsigned int len) {
    static const char digits[] = "0123456789abcdef";
    char text[1024];
    size_t n = 0;
    unsigned int at = addr & (PSX_RAM_SIZE - 1);
    if (len > PSX_RAM_SIZE - at) {
        port_fatal("remote: read 0x%08X %u isn't in main RAM", addr, len);
    }
    while (len--) {
        unsigned char byte = psx_ram[at++];
        text[n++] = digits[byte >> 4];
        text[n++] = digits[byte & 15];
        if (n == sizeof text) {
            link->send(text, n);
            n = 0;
        }
    }
    text[n++] = '\n';
    link->send(text, n);
}

static int digit(char c) {
    return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
}

static void write_ram(unsigned int addr, const char *hex) {
    unsigned int at = addr & (PSX_RAM_SIZE - 1);
    for (; digit(hex[0]) >= 0 && digit(hex[1]) >= 0 && at < PSX_RAM_SIZE; hex += 2) {
        psx_ram[at++] = (unsigned char)(digit(hex[0]) << 4 | digit(hex[1]));
    }
}

enum { DISPLAY, LOWER, UPPER };

static void send_frame(int which) {
    int w = which == UPPER ? PORT_UPPER_W : PORT_BOTTOM_W, h = which == UPPER ? PORT_UPPER_H : PORT_BOTTOM_H;
    unsigned char *rgb = which == UPPER ? plat_upper_picture() : which == LOWER ? plat_lower_picture() : Psyz_VideoAllocCapturedFrame(&w, &h);
    char text[32];
    snprintf(text, sizeof text, "frame %d %d\n", rgb ? w : 0, rgb ? h : 0);
    say(text);
    if (rgb) {
        link->send(rgb, (size_t)w * h * 3);
        free(rgb);
    }
}

static void send_told(int exam) {
    char text[16];
    const int *words;
    int i, count = exam ? port_exam_told(&words) : port_upper_told(&words);
    say("told");
    for (i = 0; i < count; i++) {
        snprintf(text, sizeof text, " %d", words[i]);
        say(text);
    }
    say("\n");
}

static void send_sight(void) {
    char text[64];
    const short *areas;
    int kind, steady, i, count = port_battle_last_sight(&kind, &steady, &areas);
    snprintf(text, sizeof text, "sight %d %d", count < 0 ? -1 : kind, steady);
    say(text);
    for (i = 0; i < count * 6; i++) {
        snprintf(text, sizeof text, " %d", areas[i]);
        say(text);
    }
    say("\n");
}

/* Does what it is told until a run. */
static void take_orders(void) {
    char line[64], hex[44];
    unsigned int a, b;
    int x, y;
    snprintf(line, sizeof line, "ok %u\n", port_script_vblank());
    say(line);
    while (link->read_line(line, sizeof line) == 0) {
        if (sscanf(line, "run %u", &a) == 1 && a) {
            left = a;
            return;
        } else if (sscanf(line, "pad %x", &a) == 1) {
            held = a;
        } else if (sscanf(line, "touch %d %d", &x, &y) == 2) {
            touch_x = x;
            touch_y = y;
        } else if (sscanf(line, "read %x %u", &a, &b) == 2) {
            send_ram(a, b);
        } else if (sscanf(line, "write %x %40s", &a, hex) == 2) {
            write_ram(a, hex);
        } else if (port_strncmp(line, "extras ", 7) == 0) {
            if (port_extras_option(line + 7) != 0) {
                port_fatal("remote: no such %s", line);
            }
        } else if (port_strcmp(line, "hand") == 0) {
            port_touch_last_hand(&x, &y);
            snprintf(line, sizeof line, "hand %d %d\n", x, y);
            say(line);
        } else if (port_strcmp(line, "told") == 0) {
            send_told(0);
        } else if (port_strcmp(line, "exam") == 0) {
            send_told(1);
        } else if (port_strcmp(line, "sight") == 0) {
            send_sight();
        } else if (port_strcmp(line, "frame") == 0) {
            send_frame(DISPLAY);
        } else if (port_strcmp(line, "lower") == 0) {
            send_frame(LOWER);
        } else if (port_strcmp(line, "upper") == 0) {
            send_frame(UPPER);
        } else {
            port_fatal("remote: can't use %s", line);
        }
    }
    plat_exit(0);
}

void port_remote_touch(int *on, int *x, int *y) {
    if (touch_x >= 0) {
        *on = 1;
        *x = touch_x;
        *y = touch_y;
    }
}

void port_remote_vsync(void) {
    port_script_vsync();
    if (port_scenario_waiting()) {
        return;
    }
    if (left == 0 || --left == 0) {
        take_orders();
    }
    port_script_hold(held);
}
