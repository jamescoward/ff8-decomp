/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The junction sets that the player has kept (port/include/port_junction_sets.h). They are in sets.txt in the data folder, beside the game's
 * saves and never in them, so a save still loads on a PS1, and every save has the same sets. A set only has numbers: which Guardian
 * Forces, spells and abilities. Whoever loads one is told what it doesn't find in the save that is being played.
 */
#include <stdio.h>
#include <stdlib.h>

#include "runtime.h"

#define FILE_NAME "sets.txt"
#define NEW_NAME "sets.new"
#define LINE 256
#define LAST_SPELL 56
#define COMMANDS_FIRST 20 /* the game's numbers for what goes in a slot for a command, and in one for an ability */
#define ABILITIES_FIRST 39
#define ABILITIES_END 83
#define CHARACTERS 11

int port_sets_on;
static PortJunctionSet kept[PORT_SETS];
static int read_already;
static char text[PORT_SETS * LINE + 16];

void port_set_clear(PortJunctionSet *set) {
    port_zero(set, sizeof *set);
}

/* A list in which nothing is twice, and nothing but what belongs there. */
static void check_list(unsigned char *list, int count, int first, int end) {
    int i, j;
    for (i = 0; i < count; i++) {
        for (j = 0; j < i; j++) {
            if (list[j] == list[i]) {
                list[i] = 0;
            }
        }
        if (list[i] < first || list[i] >= end) {
            list[i] = 0;
        }
    }
}

/* "SET=CHARACTER GFS C C C C A A A A" and then the number and the count of a spell for each stat. */
static void read_set(char *line) {
    const int which = atoi(line) - 1;
    char *at = port_strchr(line, '=');
    int numbers[2 + 8 + 2 * PORT_SET_SPELLS], i;
    PortJunctionSet set;
    if (which < 0 || which >= PORT_SETS || !at) {
        return;
    }
    for (at++, i = 0; i < (int)(sizeof numbers / sizeof *numbers); i++) {
        char *end;
        numbers[i] = (int)strtol(at, &end, 10);
        if (end == at || numbers[i] < 0 || numbers[i] > 0xFFFF) {
            port_log("sets: line %d of %s can't be read\n", which + 1, FILE_NAME);
            return;
        }
        at = end;
    }
    if (numbers[0] >= CHARACTERS) {
        return;
    }
    port_set_clear(&set);
    set.used = 1;
    set.character = (unsigned char)numbers[0];
    set.gfs = (unsigned short)numbers[1];
    for (i = 0; i < 4; i++) {
        set.commands[i] = (unsigned char)(numbers[2 + i] & 0xFF);
        set.abilities[i] = (unsigned char)(numbers[6 + i] & 0xFF);
    }
    for (i = 0; i < PORT_SET_SPELLS; i++) {
        const int count = numbers[11 + 2 * i];
        set.spells[i] = (unsigned char)(numbers[10 + 2 * i] & 0xFF);
        set.counts[i] = (unsigned char)(count > 100 ? 100 : count);
    }
    check_list(set.commands, 3, COMMANDS_FIRST, ABILITIES_FIRST);
    check_list(set.abilities, 4, ABILITIES_FIRST, ABILITIES_END);
    check_list(set.spells, PORT_SET_SPELLS, 1, LAST_SPELL + 1);
    set.commands[3] = 0;
    kept[which] = set;
}

/* Only a file that has been written to its end counts. */
static int read_file(const char *name) {
    char line[LINE];
    FILE *f = fopen(name, "r");
    int whole = 0;
    if (!f) {
        return 0;
    }
    port_zero(kept, sizeof kept);
    while (fgets(line, sizeof line, f)) {
        whole |= port_strncmp(line, "end", 3) == 0;
        read_set(line);
    }
    fclose(f);
    return whole;
}

PortJunctionSet *port_sets_kept(void) {
    if (!read_already) {
        read_already = 1;
        if (!read_file(FILE_NAME) && !read_file(NEW_NAME)) {
            port_zero(kept, sizeof kept);
        }
    }
    return kept;
}

/* On the worker. */
static void write_it(void *arg) {
    (void)arg;
    if (port_file_put(NEW_NAME, text, port_strlen(text)) != 0) {
        port_log("sets: can't write %s\n", NEW_NAME);
        return;
    }
    remove(FILE_NAME);
    if (rename(NEW_NAME, FILE_NAME) != 0) {
        port_log("sets: can't rename %s\n", NEW_NAME); /* it is found there too */
    }
}

void port_sets_write(void) {
    int i, j, n = 0;
    plat_async_wait(PORT_WORKER_SAVE);
    for (i = 0; i < PORT_SETS; i++) {
        const PortJunctionSet *s = &kept[i];
        if (!s->used) {
            continue;
        }
        n += snprintf(text + n, sizeof text - n, "%d=%d %d ", i + 1, s->character, s->gfs);
        for (j = 0; j < 8; j++) {
            n += snprintf(text + n, sizeof text - n, " %d", j < 4 ? s->commands[j] : s->abilities[j - 4]);
        }
        for (j = 0; j < PORT_SET_SPELLS; j++) {
            n += snprintf(text + n, sizeof text - n, "  %d %d", s->spells[j], s->counts[j]);
        }
        n += snprintf(text + n, sizeof text - n, "\n");
    }
    snprintf(text + n, sizeof text - n, "end\n");
    if (!plat_async(PORT_WORKER_SAVE, write_it, NULL)) {
        write_it(NULL);
    }
}
