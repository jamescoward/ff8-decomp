/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Starting for a player: as a title of the HOME Menu as well as from the Homebrew Launcher, and what the lower screen
 * says when something the game needs isn't there. A scripted run, and a start with the test menu, get none of these pages.
 */
#include <3ds.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../runtime.h"
#include "ctr.h"

#define FOLDER "sdmc:/3ds/ff8"
#define FIRMWARE "sdmc:/3ds/dspfirm.cdc"

extern int __system_argc;
extern char **__system_argv;

int ctr_is_title(void) {
    u64 id = 0; /* it stays 0 in Azahar, which starts a .3dsx without the launcher's environment */
    return !envIsHomebrew() && R_SUCCEEDED(APT_GetProgramID(&id)) && id != 0;
}

/* A title has no path of its own on the SD card. It shares the .3dsx's data folder, so that both have the same saves. PSY-Z's
 * start-up, a constructor, would choose another folder for a program without a path, so this has to come before every constructor. */
static void choose_folder(void) {
    static char path[] = FOLDER "/", *arguments[] = {path, NULL};
    if (envIsHomebrew()) {
        return;
    }
    mkdir("sdmc:/3ds", 0777);
    mkdir(FOLDER, 0777);
    if (chdir(FOLDER) == 0) {
        __system_argc = 1;
        __system_argv = arguments;
    }
}
__attribute__((section(".preinit_array"), used)) static void (*const before_constructors)(void) = choose_folder;

void ctr_page(const char *name, const char *text) {
    PrintConsole whole, *before = consoleSelect(&whole);
    char line[40];
    whole = *before;
    consoleSetWindow(&whole, 0, 0, 40, 30);
    printf("\x1b[2J\x1b[1;1H%s", text);
    svcOutputDebugString(line, snprintf(line, sizeof line, "page: %s", name));
    while (aptMainLoop()) {
        hidScanInput();
        if (hidKeysDown() & KEY_START) {
            exit(0);
        }
        if (hidKeysDown() & KEY_A) {
            printf("\x1b[2J");
            consoleSelect(before);
            return;
        }
        gspWaitForVBlank();
    }
    exit(0);
}

/* What can't be put right while the program runs. */
static void __attribute__((noreturn)) last_page(const char *name, const char *text) {
    ctr_page(name, text);
    exit(0);
}

void ctr_check_model(void) {
    if (!ctr_is_new3ds()) {
        last_page("old model", "\x1b[33mThis console can't run the game yet\x1b[0m\n\n"
                               "ff8-3ds needs a New Nintendo 3DS, New\n3DS XL or New 2DS XL. This is an older\nmodel, "
                               "which is too slow and has too\nlittle memory.\n\n"
                               "Nothing is wrong with your files.\n\n\x1b[33mA: close\x1b[0m\n");
    }
}

static int exists(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

/* Any image will do here: port_disc_add looks inside. */
static int disc_there(void) {
    static const char *const kinds[] = {".cue", ".bin", ".iso"};
    struct dirent *e;
    DIR *dir = opendir(".");
    int found = 0;
    size_t i;
    while (dir && !found && (e = readdir(dir)) != NULL) {
        const char *dot = strrchr(e->d_name, '.');
        for (i = 0; dot && e->d_name[0] != '.' && strcmp(e->d_name, "psxrel.bin") != 0 && i < sizeof kinds / sizeof kinds[0]; i++) {
            found |= strcasecmp(dot, kinds[i]) == 0;
        }
    }
    if (dir) {
        closedir(dir);
    }
    return found;
}

void ctr_check_files(int disc_named) {
    PsxRelocsState tables;
    if (exists("tests")) {
        return;
    }
    if (!disc_named && !disc_there()) {
        last_page("no disc", "\x1b[33mThere is no disc of the game\x1b[0m\n\n"
                             "The game comes from your own discs of\nFinal Fantasy VIII (USA). Copy their\n"
                             "images to this folder on the SD card:\n\n   \x1b[36m/3ds/ff8\x1b[0m\n\n"
                             "The install guide of ff8-3ds shows how,\nstep by step.\n\n\x1b[33mA: close\x1b[0m\n");
    }
    tables = psx_relocs_state("psxrel.bin");
    if (tables == PSX_RELOCS_MISSING) {
        last_page("no psxrel.bin", "\x1b[33mOne file is missing: psxrel.bin\x1b[0m\n\n"
                                   "The install page of ff8-3ds makes it\nfrom your disc 1. Copy it to this folder\n"
                                   "on the SD card:\n\n   \x1b[36m/3ds/ff8\x1b[0m\n\n\x1b[33mA: close\x1b[0m\n");
    }
    if (tables == PSX_RELOCS_CUT) {
        last_page("cut psxrel.bin", "\x1b[33mpsxrel.bin isn't whole\x1b[0m\n\n"
                                    "The copy on the SD card has another\nlength than it should have. It may have\nstopped halfway.\n\n"
                                    "Copy the file again to this folder, over\nthe old one:\n\n   \x1b[36m/3ds/ff8\x1b[0m\n\n"
                                    "Your saves are safe.\n\n\x1b[33mA: close\x1b[0m\n");
    }
    if (tables == PSX_RELOCS_OTHER) {
        last_page("another psxrel.bin", "\x1b[33mpsxrel.bin is for another version\x1b[0m\n\n"
                                        "Each version of ff8-3ds needs its own.\nGet the install page of the version "
                                        "you\nhave now, choose your disc 1 there, and\ncopy the new psxrel.bin over the one "
                                        "in\n\n   \x1b[36m/3ds/ff8\x1b[0m\n\n"
                                        "If you have both the .cia and the .3dsx,\nthey must be the same version. Your\n"
                                        "saves are safe.\n\n\x1b[33mA: close\x1b[0m\n");
    }
    if (!exists(FIRMWARE)) {
        ctr_page("no sound", "\x1b[33mThere will be no sound\x1b[0m\n\n"
                             "The console's own sound firmware isn't\non the SD card yet. You only do this\nonce:\n\n"
                             "1. Press L, Down and SELECT together.\n   Luma3DS's menu comes up.\n"
                             "2. Choose Miscellaneous options.\n"
                             "3. Choose Dump DSP firmware.\n"
                             "4. Press B until the menu is gone, then\n   close ff8-3ds and start it again.\n\n"
                             "It makes this file:\n   \x1b[36m/3ds/dspfirm.cdc\x1b[0m\n\n"
                             "\x1b[33mA: play without sound   START: close\x1b[0m\n");
    }
}

/* --- credits and licences --- */

#define ROWS 27 /* of the text: the two below say which buttons turn the pages */

extern const char ctr_notices_text[]; /* port/tools/notices.py, in lines of 39 letters */

static const char *next_line(const char *at) {
    const char *end = strchr(at, '\n');
    return end ? end + 1 : at + strlen(at);
}

static const char *line_before(const char *at) {
    if (at > ctr_notices_text) {
        at--;
    }
    while (at > ctr_notices_text && at[-1] != '\n') {
        at--;
    }
    return at;
}

static int starts_part(const char *at) {
    return strncmp(at, "===== ", 6) == 0;
}

static const char *turn(const char *at, u32 down) {
    const char *to = at;
    int i;
    if (down & (KEY_DOWN | KEY_RIGHT)) {
        for (i = 0; i < ROWS; i++) {
            to = next_line(to);
        }
    } else if (down & (KEY_UP | KEY_LEFT)) {
        for (i = 0; i < ROWS; i++) {
            to = line_before(to);
        }
    } else if (down & KEY_R) {
        do {
            to = next_line(to);
        } while (*to && !starts_part(to));
    } else if (down & KEY_L) {
        do {
            to = line_before(to);
        } while (to > ctr_notices_text && !starts_part(to));
    }
    return *to ? to : at;
}

void ctr_show_notices(void) {
    PrintConsole whole, *before;
    const char *at = ctr_notices_text, *shown = NULL;
    hidScanInput();
    if (!(hidKeysHeld() & KEY_SELECT)) {
        return;
    }
    before = consoleSelect(&whole);
    whole = *before;
    consoleSetWindow(&whole, 0, 0, 40, 30);
    svcOutputDebugString("page: notices", 13);
    while (aptMainLoop()) {
        u32 down;
        if (at != shown) {
            const char *end = at;
            int i;
            for (i = 0; i < ROWS; i++) {
                end = next_line(end);
            }
            printf("\x1b[2J\x1b[1;1H%.*s", (int)(end - at), at);
            printf("\x1b[29;1H\x1b[33mUp, Down: turn   L, R: another part\x1b[30;1HA: play   START: close\x1b[0m");
            shown = at;
        }
        gspWaitForVBlank();
        hidScanInput();
        down = hidKeysDown();
        if (down & KEY_START) {
            exit(0);
        }
        if (down & KEY_A) {
            printf("\x1b[2J");
            consoleSelect(before);
            return;
        }
        at = turn(at, down);
    }
    exit(0);
}

void ctr_title_update(void) {
    ctr_page("update", "\x1b[33mUpdating ff8-3ds\x1b[0m\n\n"
                       "The one on the HOME Menu can't update\nitself yet. To update it:\n\n"
                       "1. Install the new .cia, as you did with\n   this one. It takes this one's place.\n"
                       "2. Make a new psxrel.bin with the new\n   install page, and copy it over the\n   old one in "
                       "\x1b[36m/3ds/ff8\x1b[0m.\n\n"
                       "Your saves stay as they are.\n\n\x1b[33mA: go back\x1b[0m\n");
}
