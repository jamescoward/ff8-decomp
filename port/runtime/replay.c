/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Draws a frame that was captured in the PS1 emulator (port/tools/gpu_capture.py) instead of
 * running the game: --replay FILE. It shows what the renderer makes of a scene the port can't reach
 * yet, or can't reach in the same state, and --frame writes the picture.
 *
 * The file is little-endian 32-bit words, then the PS1's VRAM (1 MiB) as it was before the frame:
 *
 *   "FF8GPU1\0"            2 words
 *   x, y, width, height    the part of VRAM to show, 4 words
 *   n                      the display list's length in words
 *   the display list       n words, as the PS1's GPU reads it: tags with 24-bit links, which are
 *                          offsets into PS1 RAM for a list that starts at REPLAY_LIST
 */
#include <stdio.h>

#include <kernel.h>
#include <libapi.h>
#include <libetc.h>
#include <libgpu.h>

#include "runtime.h"

#define REPLAY_LIST 0x10000
#define REPLAY_ROWS 16

static const char *replay_path;

void port_replay_open(const char *path) {
    replay_path = path;
}

int port_replay_active(void) {
    return replay_path != NULL;
}

static void read_words(FILE *f, void *to, size_t words) {
    if (fread(to, 4, words, f) != words) {
        port_fatal("%s is too short", replay_path);
    }
}

void port_replay_run(void) {
    unsigned char *list = psx_ram + REPLAY_LIST, *rows;
    uint32_t head[7];
    DISPENV disp;
    RECT rect;
    FILE *f = fopen(replay_path, "rb");
    if (!f) {
        port_fatal("can't open %s", replay_path);
    }
    read_words(f, head, 7);
    if (port_memcmp(head, "FF8GPU1", 8) != 0 || head[6] == 0 || head[6] > (PSX_RAM_SIZE - REPLAY_LIST) / 4) {
        port_fatal("%s isn't a captured frame", replay_path);
    }
    ResetGraph(0);
    /* The list's memory holds the VRAM's rows on their way first. */
    rows = list;
    if (fseek(f, (long)head[6] * 4, SEEK_CUR) != 0) {
        port_fatal("%s is too short", replay_path);
    }
    for (rect.y = 0; rect.y < 512; rect.y += REPLAY_ROWS) {
        rect.x = 0;
        rect.w = 1024;
        rect.h = REPLAY_ROWS;
        read_words(f, rows, 1024 * REPLAY_ROWS / 2);
        LoadImage(&rect, (u_long *)rows);
        DrawSync(0);
    }
    fseek(f, sizeof head, SEEK_SET);
    read_words(f, list, head[6]);
    fclose(f);
    port_log("replay: %s, %u words\n", replay_path, (unsigned int)head[6]);

    SetDefDispEnv(&disp, (short)head[2], (short)head[3], (short)head[4], (short)head[5]);
    disp.screen.h = (short)head[5];
    disp.screen.y = (short)((240 - (short)head[5]) / 2);
    PutDispEnv(&disp);
    SetDispMask(1);
    while (1) {
        DrawOTag((OT_TYPE *)list);
        DrawSync(0);
        VSync(0);
    }
}
