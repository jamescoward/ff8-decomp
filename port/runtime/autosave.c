/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Autosaves (docs/port-plan.md, "Autosave"): the last three rooms the player has come into, each in a file of its own in
 * autosave/ in the data folder. The memory cards are never touched.
 *
 * What is saved is the game as it was at the room's door, before any of the room's scripts ran, so loading one is
 * walking through that door again, and never the middle of a scene. port/include/port_autosave.h takes it there. It is
 * written once the player has been free to walk in that room for half a second.
 *
 * A file is written under another name first, and read back. Only then the oldest one is deleted, and the new one
 * gets its name. If the program ends anywhere in between, the others are whole, and so is the new one once it is written:
 * it is found under its first name too. Each has a checksum, and one that is damaged is as good as not there.
 * A thread does all of that. The game only hands it a copy.
 */
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#include "port_autosave.h"
#include "runtime.h"

#define FOLDER "autosave"
#define FILES 4 /* one more than there are autosaves: the new one's first name */
static const char *const names[FILES] = {FOLDER "/1.sav", FOLDER "/2.sav", FOLDER "/3.sav", FOLDER "/new.sav"};
#define NEW PORT_AUTOSAVES
/* The number of the newest autosave when the game last saved on a memory card. Its saves have no date, only the play time, which says nothing
 * between two games, and the 3DS doesn't promise a time for a file. */
#define CARD_NOTE FOLDER "/card.txt"

/* Two autosaves have to be so many seconds apart before the older one is kept. Otherwise walking to and fro between
 * two rooms would leave three that are the same. */
#define APART 60

/* In pictures of the field, 30 a second: as long as before the room's map shows (touch.c). */
#define FREE_FOR 15

int port_autosave_on;
static int asked; /* in a fixture too */
static const char *ram_folder; /* --autosave-ram */

#define MAGIC 0x53413846u /* "F8AS" */
typedef struct {
    uint32_t magic, sum; /* sum: of all that follows */
    uint32_t sequence;   /* one more for each autosave */
    uint32_t seconds;    /* the play time */
    PortAutosave save;
} File;

static PortAutosave door; /* the room's door */
static int door_room = -1, walked, walked_most;
static unsigned int pictures; /* since then */

static File writing;
static volatile int busy;
static uint64_t handing; /* what the picture with an autosave in it took longer */
static volatile int failed; /* the last one couldn't be written */
static int said;

/* What is in the files, as far as this program knows. sequence 0: nothing that can be loaded. */
static struct {
    uint32_t sequence, seconds;
} known[FILES];
static int looked;

static PortAutosave listed[PORT_AUTOSAVES];
static int nlisted, showing;
static PortAutosave loaded; /* the one that the title menu has loaded */
static int loading, entering;
static int after_defeat;

static uint32_t sum(const void *data, size_t size) {
    const unsigned char *p = data;
    uint32_t a = 0xFFFFFFFFu;
    int bit;
    while (size--) {
        a ^= *p++;
        for (bit = 0; bit < 8; bit++) {
            a = a >> 1 ^ (a & 1 ? 0xEDB88320u : 0);
        }
    }
    return ~a;
}

static uint32_t file_sum(const File *f) {
    return sum(&f->sequence, sizeof *f - offsetof(File, sequence));
}

/* Returns 0 when it is there and whole. */
static int read_file(const char *name, File *to) {
    FILE *f = fopen(name, "rb");
    size_t size;
    if (!f) {
        return -1;
    }
    size = fread(to, 1, sizeof *to, f);
    size += fgetc(f) != EOF;
    fclose(f);
    if (size != sizeof *to || to->magic != MAGIC || to->sum != file_sum(to) || to->sequence == 0) {
        port_log("autosave: %s is damaged\n", name);
        return -1;
    }
    return 0;
}

static void look(File *with) {
    int i;
    for (i = 0; i < FILES; i++) {
        known[i].sequence = 0;
        if (read_file(names[i], with) == 0) {
            known[i].sequence = with->sequence;
            known[i].seconds = with->seconds;
        }
    }
    looked = 1;
}

/* The nth newest that can be loaded, from 0, or -1. */
static int newest(int n) {
    int i, j, before;
    for (i = 0; i < FILES; i++) {
        for (j = before = 0; j < FILES; j++) {
            before += known[j].sequence > known[i].sequence;
        }
        if (known[i].sequence && before == n) {
            return i;
        }
    }
    return -1;
}

int port_file_put(const char *name, const void *data, size_t size) {
    FILE *f = fopen(name, "wb");
    int ok;
    if (!f) {
        return -1;
    }
    ok = fwrite(data, 1, size, f) == size && fflush(f) == 0 && fsync(fileno(f)) == 0;
    return fclose(f) == 0 && ok ? 0 : -1;
}

static int put(const char *name, const File *from) {
    if (port_file_put(name, from, sizeof *from) == 0) {
        return 0;
    }
    if (errno != ENOENT) {
        return -1;
    }
    mkdir(FOLDER, 0777);
    return port_file_put(name, from, sizeof *from);
}

/* The place for the next one: that of the newest when it is too close to the one before it, else that of the oldest. */
static int place(void) {
    const int last = newest(0), before = newest(1);
    int i, oldest = 0;
    if (last >= 0 && last != NEW && before >= 0 && known[last].seconds - known[before].seconds < APART) {
        return last;
    }
    for (i = 0; i < PORT_AUTOSAVES; i++) {
        if (known[i].sequence < known[oldest].sequence) {
            oldest = i;
        }
    }
    return oldest;
}

/* On the worker. */
static void write_it(void *arg) {
    static File check;
    const uint64_t start = plat_ticks();
    int to, last;
    (void)arg;
    if (!looked) {
        look(&check);
    }
    /* A new one that never got its name, when an earlier run ended just then. */
    if (known[NEW].sequence) {
        to = place();
        remove(names[to]);
        if (rename(names[NEW], names[to]) == 0) {
            known[to] = known[NEW];
        } else {
            known[to].sequence = 0;
        }
        known[NEW].sequence = 0;
    }
    last = newest(0);
    writing.sequence = last < 0 ? 1 : known[last].sequence + 1;
    writing.magic = MAGIC;
    writing.sum = file_sum(&writing);
    if (put(names[NEW], &writing) != 0 || read_file(names[NEW], &check) != 0 || check.sum != writing.sum) {
        port_log("autosave: can't write %s (error %d)\n", names[NEW], errno);
        remove(names[NEW]);
        failed = 1;
    } else {
        to = place();
        remove(names[to]);
        known[to].sequence = 0;
        if (rename(names[NEW], names[to]) != 0) {
            port_log("autosave: can't rename %s (error %d)\n", names[NEW], errno);
            to = NEW; /* it is found there too */
        }
        known[to].sequence = writing.sequence;
        known[to].seconds = writing.seconds;
        failed = 0;
        port_log("autosave: room %d in %s, %u ms, and %u us of the game's\n", writing.save.room, names[to],
                 plat_ms(plat_ticks() - start), plat_ms(handing * 1000));
    }
    __sync_synchronize();
    busy = 0;
}

void port_autosave_ask(void) {
    port_autosave_on = asked = 1;
}

void port_autosave_ram(const char *folder) {
    ram_folder = folder;
}

/* The game's memory when an autosave is written, and, once one is loaded, when it would be written again. */
static void write_ram(int room, unsigned int pictures) {
    static int count;
    char name[128];
    FILE *f;
    snprintf(name, sizeof name, "%s/%03d-%d-%u%s.ram", ram_folder, count++, room, pictures, entering ? "-loaded" : "");
    f = fopen(name, "wb");
    if (!f || fwrite(psx_ram, 1, PSX_RAM_SIZE, f) != PSX_RAM_SIZE || fclose(f) != 0) {
        port_fatal("can't write %s", name);
    }
}

/* --- which is newer, the memory cards' or these ------------------------------------------------------- */

static void note_card(void *arg) {
    static File file;
    char text[16];
    int last;
    (void)arg;
    if (!looked) {
        look(&file);
    }
    last = newest(0);
    snprintf(text, sizeof text, "%u\n", last < 0 ? 0 : (unsigned int)known[last].sequence);
    if (port_file_put(CARD_NOTE, text, port_strlen(text)) != 0) {
        mkdir(FOLDER, 0777);
        if (port_file_put(CARD_NOTE, text, port_strlen(text)) != 0) {
            port_log("autosave: can't write %s\n", CARD_NOTE);
        }
    }
}

void port_autosave_card_saved(void) {
    if (port_autosave_on && port_extras_there() && !plat_async(PORT_WORKER_SAVE, note_card, NULL)) {
        note_card(NULL);
    }
}

static int card_has_save(const char *card) {
    DIR *dir = opendir(card);
    struct dirent *e;
    int found = 0;
    while (dir && !found && (e = readdir(dir)) != NULL) {
        found = port_strncmp(e->d_name, "BASLUSP00892", 12) == 0;
    }
    if (dir) {
        closedir(dir);
    }
    return found;
}

int port_autosave_newer(void) {
    unsigned int then;
    FILE *f;
    const int last = newest(0);
    int read;
    if (last < 0 || (!card_has_save("bu00") && !card_has_save("bu10"))) {
        return last >= 0;
    }
    f = fopen(CARD_NOTE, "r");
    read = f && fscanf(f, "%u", &then) == 1;
    if (f) {
        fclose(f);
    }
    if (!read) { /* nobody knows yet, but from now on */
        port_autosave_card_saved();
        return 0;
    }
    return known[last].sequence > then;
}

/* --- in a room ------------------------------------------------------------------------------------- */

PortAutosave *port_autosave_door(int room, int how) {
    showing = 0;
    entering = loading && how == PORT_AUTOSAVE_STARTED;
    loading = 0;
    if (how == PORT_AUTOSAVE_BACK) { /* what was taken at the door still holds */
        walked = 0;
        return NULL;
    }
    if (port_autosave_on && door_room >= 0) {
        port_log("autosave: none in room %d, where the player was free for %d pictures of %u\n", door_room, walked_most, pictures);
    }
    walked = walked_most = pictures = 0;
    door_room = -1;
    /* Nobody wants to come back to a fixture, and it would push the player's own out. */
    if (!port_autosave_on || how != PORT_AUTOSAVE_THROUGH || (port_scenario.kind != PORT_SCENARIO_NONE && !asked)) {
        return NULL;
    }
    door_room = room;
    door.room = room;
    return &door;
}

void port_autosave_not_here(void) {
    door_room = -1;
}

PortAutosave *port_autosave_free(int walks) {
    if (failed && !said) {
        said = 1;
        port_touch_say_failed();
    }
    pictures++;
    walked = walks ? walked + 1 : 0;
    walked_most = walked > walked_most ? walked : walked_most;
    if (ram_folder && walked == FREE_FOR && (entering || door_room >= 0)) {
        write_ram(entering ? loaded.room : door_room, pictures);
        entering = 0;
    }
    if (!port_autosave_on || door_room < 0) {
        return NULL;
    }
    if (walked < FREE_FOR || busy) {
        return NULL;
    }
    handing = plat_ticks();
    return &door;
}

void port_autosave_write(unsigned int seconds) {
    door_room = -1;
    writing.save = door;
    writing.seconds = seconds;
    handing = plat_ticks() - handing;
    busy = 1;
    port_touch_say_saving();
    __sync_synchronize();
    if (!plat_async(PORT_WORKER_SAVE, write_it, NULL)) {
        write_it(NULL);
    }
}

/* --- the title menu -------------------------------------------------------------------------------- */

int port_autosave_list(void) {
    static File file;
    int i, at;
    nlisted = 0;
    if (!port_autosave_on) {
        return 0;
    }
    plat_async_wait(PORT_WORKER_SAVE);
    look(&file);
    for (i = 0; i < FILES && nlisted < PORT_AUTOSAVES; i++) {
        at = newest(i);
        if (at >= 0 && read_file(names[at], &file) == 0) {
            listed[nlisted++] = file.save;
        }
    }
    return nlisted;
}

const PortAutosave *port_autosave_listed(int i) {
    return i < nlisted ? &listed[i] : NULL;
}

void port_autosave_show(int on) {
    showing = on;
}

void *port_autosave_header(int row) {
    return showing && row < nlisted ? listed[row].game : NULL;
}

void port_autosave_load(int i) {
    loaded = listed[i];
    loading = 1;
    port_log("autosave: loading room %d\n", loaded.room);
}

const PortAutosave *port_autosave_entering(void) {
    return entering ? &loaded : NULL;
}

void port_autosave_defeat(void) {
    after_defeat = port_autosave_on;
}

int port_autosave_after_defeat(void) {
    after_defeat = after_defeat && port_autosave_list() > 0;
    return after_defeat;
}

void port_autosave_title_came(void) {
    after_defeat = 0;
}
