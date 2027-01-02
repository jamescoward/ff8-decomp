/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The extras: what the port adds to the game, each with a switch on the second page of the Config menu
 * (port/include/port_extras.h, docs/port-plan.md, "An Extras page"). A new one is a line in the list below.
 *
 * The settings are in extras.txt in the data folder, beside the game's saves and never in them. Scripted runs, fixtures played by a
 * program and comparisons with the PS1 don't read it: they have every extra off, unless they ask with --extras.
 */
#include <stdio.h>
#include <stdlib.h>

#include "runtime.h"

static const struct {
    const char *key;  /* in extras.txt and --extras */
    const char *name; /* on the page: letters and spaces only, as its help, which has room for some 28 */
    const char *help;
    int *on;
    int enhanced; /* what Enhanced makes it */
} extras[] = {
    {"autosave", "Autosave", "Save in every new room", &port_autosave_on, 1},
    {"map", "Map", "Show a map while you walk", &port_map_on, 1},
    {"exits", "Exits on the map", "Mark the ways out of the room", &port_map_show_exits, 1},
    {"sorted", "Sorted spells", "Junction the best ones first", &port_junction_sorted, 1},
    {"exam", "Exam report", "See how the SeeD exam went", &port_exam_on, 1},
    {"sets", "Junction sets", "Keep junctions for later", &port_sets_on, 1},
    {"smooth", "Smooth battles", "Show twice as many pictures", &port_smooth_on, 1},
    {"wide", "Widescreen", "Wide battles and world map", &port_wide_on, 1},
    {"sides", "Soft sides", "Fill the black at the sides", &port_sides_on, 1},
    {"encounters", "No random battles", "Only the story brings fights", &port_no_encounters, 0},
};
#define COUNT ((int)(sizeof extras / sizeof *extras))

#define FILE_NAME "extras.txt"
#define NEW_NAME "extras.new"

int port_no_encounters;
static int speed; /* a test wants the button for that */
static int there; /* the page is */
static int asks;  /* a new game begins with the question */
static int chosen = 1; /* Enhanced or Original, whichever the player took last */
static int kept[COUNT], kept_chosen;
static char text[COUNT * 32 + 64];

int port_extras_there(void) {
    return there;
}

int port_extras_count(void) {
    return COUNT;
}

const char *port_extras_name(int i) {
    return extras[i].name;
}

const char *port_extras_help(int i) {
    return extras[i].help;
}

/* The switch for all of them. This is also where a player finds the version. */
const char *port_extras_all_help(void) {
    static char help[40];
    snprintf(help, sizeof help, "All at once. Version %s", port_version());
    return help;
}

int port_extras_on(int i) {
    return *extras[i].on;
}

void port_extras_set(int i, int on) {
    *extras[i].on = on;
    port_log("extras: %s %s\n", extras[i].key, on ? "on" : "off");
}

void port_extras_set_all(int enhanced) {
    int i;
    chosen = enhanced;
    for (i = 0; i < COUNT; i++) {
        *extras[i].on = enhanced && extras[i].enhanced;
    }
    port_log("extras: %s\n", enhanced ? "Enhanced" : "Original");
}

int port_extras_all(void) {
    int i, original = 1, enhanced = 1;
    for (i = 0; i < COUNT; i++) {
        original &= !*extras[i].on;
        enhanced &= *extras[i].on == extras[i].enhanced;
    }
    return original ? 0 : enhanced ? 1 : -1;
}

/* With single switches set by hand it is what they were set from. */
int port_extras_chosen(void) {
    const int all = port_extras_all();
    if (all >= 0) {
        chosen = all;
    }
    return chosen;
}

/* It is no switch of this page: three times the speed is off at each start, and the button alone does nothing. */
int port_extras_speed(void) {
    return speed || (asks && port_extras_all() != 0);
}

int port_extras_asks(void) {
    return asks && !port_scenario_waiting(); /* the runtime itself starts a new game for a fixture */
}

void port_extras_answer(int enhanced) {
    if (enhanced != port_extras_chosen()) {
        port_extras_set_all(enhanced);
    }
    port_extras_keep();
}

unsigned char *port_letters(unsigned char *to, const char *from) {
    int i;
    for (i = 0; from[i]; i++) {
        static const char marks[] = ":?+-.,()'";
        static const unsigned char codes[] = {0x2D, 0x2F, 0x31, 0x32, 0x3B, 0x3C, 0x38, 0x39, 0x43};
        const char c = from[i], *mark = port_strchr(marks, c);
        to[i] = c >= 'a' ? c - 'a' + 0x5F : c >= 'A' ? c - 'A' + 0x45 : mark ? codes[mark - marks] : c >= '0' ? c - '0' + 0x21 : 0x20;
    }
    to[i] = 0;
    return to;
}

/* --- the file -------------------------------------------------------------------------------------- */

/* A line for each switch, and first which of the two the player chose last. That also goes for the switches that a later
 * version adds. */
static int read_file(const char *name) {
    char line[64];
    FILE *f = fopen(name, "r");
    int i, whole = 0;
    if (!f) {
        return 0;
    }
    port_extras_set_all(1);
    while (fgets(line, sizeof line, f)) {
        char *value = port_strchr(line, '=');
        if (!value) {
            whole |= port_strncmp(line, "end", 3) == 0;
            continue;
        }
        *value++ = 0;
        if (port_strcmp(line, "all") == 0 && port_strncmp(value, "original", 8) == 0) {
            port_extras_set_all(0);
        }
        for (i = 0; i < COUNT; i++) {
            if (port_strcmp(line, extras[i].key) == 0) {
                *extras[i].on = *value == '1';
            }
        }
    }
    fclose(f);
    return whole;
}

static void remember(void) {
    int i;
    for (i = 0; i < COUNT; i++) {
        kept[i] = *extras[i].on;
    }
    kept_chosen = port_extras_chosen();
}

void port_extras_load(void) {
    if (there) {
        return; /* run.txt has said what to play with */
    }
    there = asks = 1;
    if (!read_file(FILE_NAME) && !read_file(NEW_NAME)) {
        port_extras_set_all(1); /* what a new player gets */
    }
    remember();
}

/* On the worker. */
static void write_it(void *arg) {
    (void)arg;
    if (port_file_put(NEW_NAME, text, port_strlen(text)) != 0) {
        port_log("extras: can't write %s\n", NEW_NAME);
        return;
    }
    remove(FILE_NAME);
    if (rename(NEW_NAME, FILE_NAME) != 0) {
        port_log("extras: can't rename %s\n", NEW_NAME); /* it is found there too */
    }
}

void port_extras_keep(void) {
    int i, n, changed = kept_chosen != port_extras_chosen();
    for (i = 0; i < COUNT; i++) {
        changed |= kept[i] != *extras[i].on;
    }
    if (!there || !changed) {
        return;
    }
    plat_async_wait(PORT_WORKER_SAVE);
    n = snprintf(text, sizeof text, "all=%s\n", chosen ? "enhanced" : "original");
    for (i = 0; i < COUNT; i++) {
        n += snprintf(text + n, sizeof text - n, "%s=%d\n", extras[i].key, *extras[i].on);
    }
    snprintf(text + n, sizeof text - n, "end\n");
    remember();
    if (!plat_async(PORT_WORKER_SAVE, write_it, NULL)) {
        write_it(NULL);
    }
}

/* --- for tests ------------------------------------------------------------------------------------- */

int port_extras_option(const char *value) {
    if (port_strcmp(value, "player") == 0) {
        there = 0;
        port_extras_load();
        return 0;
    }
    there = 1;
    asks = speed = 0;
    port_extras_set_all(port_strcmp(value, "enhanced") == 0);
    if (port_strcmp(value, "enhanced") == 0 || port_strcmp(value, "original") == 0) {
        return 0;
    }
    while (*value) {
        const char *end = port_strchr(value, ',');
        const size_t size = end ? (size_t)(end - value) : port_strlen(value);
        int i;
        for (i = 0; i < COUNT && !(port_strlen(extras[i].key) == size && port_strncmp(value, extras[i].key, size) == 0); i++) {
        }
        if (i < COUNT) {
            port_extras_set(i, 1);
        } else if (size == 5 && port_strncmp(value, "speed", 5) == 0) {
            speed = 1;
        } else {
            return -1;
        }
        value += size + (end != NULL);
    }
    return 0;
}
