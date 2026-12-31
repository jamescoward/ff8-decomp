/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The start menu (docs/port-plan.md task D5): when the data folder has a tests/ folder, the program first asks
 * on the bottom screen what to start: the game, or one of the fixtures in there (port/runtime/scenario.c),
 * by file name; or to take a new console kit from a phone (update.c). The buttons then play as always, and each start has a log of its own in logs/.
 */
#include <3ds.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "../runtime.h"
#include "ctr.h"

#define MAX_TESTS 40
#define SHOWN 13 /* lines of the list, with the others below them on the screen */
#define NAME 40
static char tests[MAX_TESTS][NAME]; /* without .txt */
static int ntests;

static int by_name(const void *a, const void *b) {
    return port_strcmp(a, b);
}

static void find_tests(DIR *dir) {
    struct dirent *e;
    while ((e = readdir(dir)) != NULL && ntests < MAX_TESTS) {
        size_t n = port_strlen(e->d_name);
        if (e->d_name[0] == '.' || n < 5 || n - 4 >= NAME || port_strcmp(e->d_name + n - 4, ".txt") != 0) {
            continue;
        }
        snprintf(tests[ntests++], NAME, "%.*s", (int)(n - 4), e->d_name);
    }
    qsort(tests, (size_t)ntests, NAME, by_name);
}

static int exists(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

/* The first number that no log in logs/ starts with. */
static int next_log(void) {
    int next = 1;
    struct dirent *e;
    DIR *dir;
    mkdir("logs", 0777);
    dir = opendir("logs");
    while (dir && (e = readdir(dir)) != NULL) {
        int n = atoi(e->d_name);
        if (n >= next) {
            next = n + 1;
        }
    }
    if (dir) {
        closedir(dir);
    }
    return next;
}

static const char *since;

static void draw(int chosen) {
    const PsxRelocsState tables = psx_relocs_state("psxrel.bin");
    const char *update = ctr_is_title() ? "How to update" : "Update from a phone";
    const int last = ntests + 1 < SHOWN ? 0 : ntests + 2 - SHOWN;
    int i, first = chosen - SHOWN / 2;
    first = first < 0 ? 0 : first > last ? last : first;
    printf("\x1b[2J\x1b[1;1HUp, Down and A to start. START: exit\n%s\n", first ? "  ..." : "");
    for (i = first; i <= ntests + 1 && i < first + SHOWN; i++) {
        printf("%s %s\x1b[0m\n", i == chosen ? "\x1b[33m>" : " ", i > ntests ? update : i ? tests[i - 1] : "The game");
    }
    printf("%s\nX: %s\n", first < last ? "  ..." : "", ctr_flush_all ? "careful drawing is ON (slower)" : "careful drawing, if the picture was\nbroken last time");
    printf("Y: %s\n", port_touch_on ? "the menu is on the lower screen, with\ntouch" : "the menu is on the upper screen,\nwithout touch");
    printf("L: %s\n", port_cards_confirm ? "a card put on a square waits for a\nsecond tap or Place" : "a card is played at once where it\nis put");
    printf("\nVersion %s\n", port_version());
    if (since[0]) {
        printf("\x1b[36m%s\x1b[0m\n", since);
    }
    if (tables != PSX_RELOCS_FIT) {
        printf("\x1b[31mpsxrel.bin %s\x1b[0m\n", tables == PSX_RELOCS_MISSING ? "is missing" : tables == PSX_RELOCS_CUT ? "isn't whole: copy it again" : "is for another version");
    }
    if (!exists("sdmc:/3ds/dspfirm.cdc")) {
        printf("\x1b[31mNo sound: sdmc:/3ds/dspfirm.cdc is\nmissing (port/README.md)\x1b[0m\n");
    }
}

int ctr_menu(CtrStart *start) {
    int chosen = 0;
    PrintConsole whole, *before;
    DIR *dir = opendir("tests");
    if (!dir) {
        return 0;
    }
    /* All 30 lines of the screen, while the renderer's numbers aren't on the first ones yet. */
    before = consoleSelect(&whole);
    whole = *before;
    consoleSetWindow(&whole, 0, 0, 40, 30);
    find_tests(dir);
    closedir(dir);
    since = ctr_power_since();
    draw(chosen);
    while (1) {
        u32 down;
        if (!aptMainLoop()) {
            ctr_power_left();
            exit(0);
        }
        hidScanInput();
        down = hidKeysDown();
        if (down & KEY_START) {
            ctr_power_left();
            exit(0);
        }
        if (down & KEY_A) {
            if (chosen <= ntests) {
                break;
            }
            if (ctr_is_title()) {
                ctr_title_update();
            } else {
                ctr_update();
            }
            draw(chosen);
        }
        if (down & KEY_X) {
            ctr_flush_all = !ctr_flush_all;
            draw(chosen);
        }
        if (down & KEY_Y) {
            port_touch_on = !port_touch_on;
            draw(chosen);
        }
        if (down & KEY_L) {
            port_cards_confirm = !port_cards_confirm;
            draw(chosen);
        }
        if (down & (KEY_UP | KEY_DOWN)) {
            chosen = (chosen + (down & KEY_DOWN ? 1 : ntests + 1)) % (ntests + 2);
            draw(chosen);
        }
        gspWaitForVBlank();
    }
    printf("\x1b[2J");
    consoleSelect(before);
    printf("\x1b[2J\x1b[1;1H");
    snprintf(start->log, sizeof start->log, "logs/%03d %s.log", next_log(), chosen ? tests[chosen - 1] : "The game");
    start->scenario[0] = 0;
    if (chosen) {
        snprintf(start->scenario, sizeof start->scenario, "tests/%s.txt", tests[chosen - 1]);
    }
    return 1;
}
