/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * --remote IN:OUT: another program plays the game (port/tools/play.py). IN and OUT are file descriptors
 * it left open for this one. The game stops at a vblank, says "ok VBLANK" on OUT, and does what the
 * lines on IN say until one lets it go on:
 *
 *   run N            go on for N vblanks with the buttons held so far
 *   pad BUTTONS      hold BUTTONS on pad 1, libetc's PAD* bits
 *   read ADDR LEN    LEN bytes of the PS1's main RAM at ADDR, in hexadecimal on one line of OUT
 *   frame FILE       write the frame shown to FILE, a binary PPM, and say "ok"
 *
 * The end of IN ends the program with status 0.
 */
#include <stdio.h>
#include <stdlib.h>

#include "../runtime.h"

static FILE *in, *out;
static unsigned int left; /* vblanks until it stops again */
static unsigned int held;

int port_remote_open(const char *fds) {
    char *end;
    long in_fd = strtol(fds, &end, 10), out_fd;
    if (end == fds || *end != ':') {
        return -1;
    }
    out_fd = strtol(end + 1, &end, 10);
    if (*end) {
        return -1;
    }
    in = fdopen((int)in_fd, "r");
    out = fdopen((int)out_fd, "w");
    return in && out ? 0 : -1;
}

int port_remote_active(void) {
    return in != NULL;
}

/* A pointer read from psx_ram is the program's own: like a PS1 address, its low 21 bits say where in RAM. */
static void send_ram(unsigned int addr, unsigned int len) {
    unsigned int at = addr & (PSX_RAM_SIZE - 1);
    if (len > PSX_RAM_SIZE - at) {
        port_fatal("remote: read 0x%08X %u isn't in main RAM", addr, len);
    }
    while (len--) {
        fprintf(out, "%02x", psx_ram[at++]);
    }
    fputc('\n', out);
    fflush(out);
}

/* Does what IN says until a run. */
static void take_orders(void) {
    char line[512];
    unsigned int a, b;
    fprintf(out, "ok %u\n", port_script_vblank());
    fflush(out);
    while (fgets(line, sizeof line, in)) {
        char *end = port_strchr(line, '\n');
        if (end) {
            *end = 0;
        }
        if (sscanf(line, "run %u", &a) == 1 && a) {
            left = a;
            return;
        } else if (sscanf(line, "pad %x", &a) == 1) {
            held = a;
        } else if (sscanf(line, "read %x %u", &a, &b) == 2) {
            send_ram(a, b);
        } else if (port_strncmp(line, "frame ", 6) == 0) {
            port_script_write_frame(line + 6);
            fputs("ok\n", out);
            fflush(out);
        } else {
            port_fatal("remote: can't use %s", line);
        }
    }
    plat_exit(0);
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
