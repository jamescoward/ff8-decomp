/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The program for /boot.3dsx on the SD card of a console that runs tests for a PC (port/README.md, "Runs that go on
 * after a crash"). Luma3DS starts that file after a restart, when its autoboot_mode is 3ds, and whenever a homebrew
 * ends. This one starts ff8.3dsx when a run was going on, and the Homebrew Launcher otherwise, which has to be there as
 * /hbmenu.3dsx.
 *
 * What it goes by is described in port/runtime/3ds/agent.c. It counts its own starts of ff8.3dsx in agent/restarts, and
 * ff8.3dsx removes that file once it has reached the PC. So a build that crashes before it gets so far doesn't
 * restart the console for ever.
 */
#include <3ds.h>
#include <stdio.h>
#include <sys/stat.h>

#include "../runtime/3ds/ctr.h"

#define FOLDER "sdmc:/3ds/ff8/"
#define RESTARTS FOLDER "agent/restarts"
#define MAX_RESTARTS 3
#define LAUNCHER "/hbmenu.3dsx"
#define BUTTONS 0x0FFF /* those of an old 3DS, without the directions of the Circle Pad and the C-stick */

static int there(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

static int read_restarts(void) {
    int count = 0;
    FILE *f = fopen(RESTARTS, "r");
    if (f) {
        if (fscanf(f, "%d", &count) != 1) {
            count = 0;
        }
        fclose(f);
    }
    return count;
}

/* Returns 0 when the card can't be written: the starts couldn't be counted then. */
static int write_restarts(int count) {
    FILE *f = fopen(RESTARTS, "w");
    if (!f) {
        return 0;
    }
    fprintf(f, "%d\n", count);
    return fclose(f) == 0;
}

static int button_held(void) {
    int i, held = 0;
    for (i = 0; i < 60 && aptMainLoop(); i++) {
        hidScanInput();
        held |= (hidKeysHeld() & BUTTONS) != 0;
        gspWaitForVBlank();
    }
    return held;
}

static int run_to_go_on_with(void) {
    int restarts;
    if (!there(FOLDER "agent.txt") || !there(FOLDER "agent/running") || !there(FOLDER "ff8.3dsx")) {
        return 0;
    }
    printf("A run of ff8 was going on.\nHold any button for the Homebrew Launcher.\n");
    if (button_held()) {
        write_restarts(MAX_RESTARTS); /* until ff8 has been started by hand */
        return 0;
    }
    restarts = read_restarts();
    if (restarts >= MAX_RESTARTS) {
        printf("ff8 isn't started again by itself.\n");
        return 0;
    }
    return write_restarts(restarts + 1);
}

int main(void) {
    int started;
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);
    aptSetSleepAllowed(false);
    if (run_to_go_on_with()) {
        printf("Starting ff8.\n");
        started = ctr_start_next("/3ds/ff8/ff8.3dsx");
    } else {
        started = there("sdmc:" LAUNCHER) && ctr_start_next(LAUNCHER);
    }
    if (!started) {
        printf("\nCan't start it. This needs Luma3DS, and the\nHomebrew Launcher as " LAUNCHER " on the SD card.\n"
               "Press HOME to leave.\n");
        while (aptMainLoop()) {
            gspWaitForVBlank();
        }
    }
    gfxExit();
    return 0;
}
