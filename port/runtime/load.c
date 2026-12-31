/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * main's data and the overlays, from the user's disc into psx_ram, with their pointer words
 * relocated (docs/port-design.md section 5). The tables come from psxrel.bin
 * (port/tools/gen_relocs.py), which the user makes from their own disc.
 *
 * Partly adapted from ff9-3ds port/psx/psxrel.c and port/psx/mem.c
 * (https://github.com/maurizi/ff9-3ds, commit 41c3c74), GPL-3.0-or-later. Changed for FF8: the
 * file's magic and section layout, slots that clear each other, and overlays that land through the
 * game's own loader.
 */
#include <stdio.h>
#include <stdlib.h>

#include "runtime.h"

#define PSXREL_VERSION 2
/* psxrel.bin's sections that aren't an overlay's relocations (port/tools/gen_relocs.py). */
#define SECTION_PLACES 0xFFFF0001u
#define SECTION_FIELD_TABLES 0xFFFF0002u

static uint32_t *rel;
static uint32_t rel_sections;

/* The head lists the sections, so it says how long the file is. A copy that stopped halfway, over FTP or by hand, has a good head. */
PsxRelocsState psx_relocs_state(const char *path) {
    uint32_t head[4], section[3], i, end = 0;
    long size;
    FILE *f = fopen(path, "rb");
    if (!f) {
        return PSX_RELOCS_MISSING;
    }
    if (fread(head, sizeof head, 1, f) != 1 || port_memcmp(head, "FF8R", 4) != 0) {
        fclose(f);
        return PSX_RELOCS_CUT;
    }
    if (head[1] != PSXREL_VERSION || head[2] != psx_linkinfo_id) {
        fclose(f);
        return PSX_RELOCS_OTHER;
    }
    for (i = 0; i < head[3] && fread(section, sizeof section, 1, f) == 1; i++) {
        if (section[1] + section[2] > end) {
            end = section[1] + section[2];
        }
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fclose(f);
    return i == head[3] && size == (long)((end + 3) & ~3u) ? PSX_RELOCS_FIT : PSX_RELOCS_CUT;
}

void psx_relocs_load(const char *path) {
    const PsxRelocsState state = psx_relocs_state(path);
    FILE *f;
    long size;
    if (state == PSX_RELOCS_MISSING) {
        port_fatal("can't open %s: make it with port/tools/gen_relocs.py (port/README.md)", path);
    }
    if (state == PSX_RELOCS_CUT) {
        port_fatal("%s isn't whole: copy it again", path);
    }
    if (state == PSX_RELOCS_OTHER) {
        port_fatal("%s was made for another build of the program (this one is %08X): make it again with port/tools/gen_relocs.py", path,
                   psx_linkinfo_id);
    }
    f = fopen(path, "rb");
    if (!f) {
        port_fatal("can't open %s", path);
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    rel = malloc((size_t)size);
    if (!rel || fread(rel, 1, (size_t)size, f) != (size_t)size) {
        port_fatal("%s: can't read it", path);
    }
    fclose(f);
    rel_sections = rel[3];
    port_log("relocations: %s, %u sections\n", path, rel_sections);
}

const uint32_t *psx_relocs(uint32_t section) {
    uint32_t i;
    for (i = 0; i < rel_sections; i++) {
        if (rel[4 + 3 * i] == section) {
            return rel + rel[4 + 3 * i + 1] / 4;
        }
    }
    return NULL;
}

/* A data word that points to a function the program has no C for points here (its index entry is
 * weak and unset). */
static void missing_native(void) {
    port_fatal("the game called through a data pointer to a function this program doesn't have");
}

void psx_relocate(const uint32_t *r, uint32_t off, uint32_t len) {
    for (; *r != 0xFFFFFFFFu; r += 1 + (*r >> 29 >= 2) + (*r >> 29 == 3)) {
        uint32_t at = *r & 0x1FFFFF, kind = *r >> 29;
        uint32_t *word;
        if (at < off) {
            continue;
        }
        if (at >= off + len) {
            break;
        }
        word = (uint32_t *)(psx_ram + at);
        /* A word already relocated (a sector read again) no longer holds a PS1 address. */
        if (kind == 0 && *word >> 24 == 0x80) {
            *word = (uint32_t)(uintptr_t)(psx_ram + (*word & 0x1FFFFF));
        } else if (kind == 1 && *word >> 16 == 0x1F80) {
            *word = (uint32_t)(uintptr_t)(psx_scratchpad + (*word & 0x3FF));
        } else if (kind >= 2) {
            uint32_t fn = r[1] < psx_native_count ? psx_native_index[r[1]] : 0;
            *word = fn ? fn + (kind == 3 ? r[2] : 0) : (uint32_t)(uintptr_t)missing_native;
        }
    }
}

void psx_load_main(void) {
    const uint32_t *m = psx_relocs(0);
    uint32_t want_size, want_hash, nchunks, lba, size, c, i, h;
    const uint32_t *chunks;
    unsigned char *exe;
    if (!m) {
        port_fatal("psxrel.bin has no section for main");
    }
    want_size = m[0];
    want_hash = m[1];
    nchunks = m[2];
    chunks = m + 3;
    if (!port_disc_find(port_disc_boot_file(), &lba, &size)) {
        port_fatal("the disc has no %s", port_disc_boot_file());
    }
    if (size != want_size) {
        port_fatal("the disc's %s is %u bytes, not %u: not the release this program is for",
                   port_disc_boot_file(), size, want_size);
    }
    exe = malloc((size + PORT_SECTOR - 1) / PORT_SECTOR * PORT_SECTOR);
    if (!exe) {
        port_fatal("no memory for %s", port_disc_boot_file());
    }
    port_disc_read(lba, exe, (size + PORT_SECTOR - 1) / PORT_SECTOR);
    h = 0x811C9DC5u;
    for (c = 0; c < nchunks; c++) {
        for (i = 0; i < chunks[3 * c + 1]; i++) {
            h = (h ^ exe[chunks[3 * c + 2] + i]) * 0x01000193u;
        }
    }
    if (h != want_hash) {
        port_fatal("the disc's %s isn't the one psxrel.bin was made from", port_disc_boot_file());
    }
    for (c = 0; c < nchunks; c++) {
        port_copy(psx_ram + chunks[3 * c], exe + chunks[3 * c + 2], chunks[3 * c + 1]);
        psx_relocate(chunks + 3 * nchunks, chunks[3 * c], chunks[3 * c + 1]);
    }
    free(exe);
    port_log("main: %u bytes in %u chunks from LBA %u\n", size, nchunks, lba);
}

const PsxOverlay *psx_overlay_by_id(uint32_t id) {
    const PsxOverlay *o;
    for (o = psx_overlays; o->id != 0; o++) {
        if (o->id == id) {
            return o;
        }
    }
    return NULL;
}

/* An overlay by its file's name without the directory and extension: "menumain", "field". */
const PsxOverlay *psx_overlay_by_name(const char *name) {
    const PsxOverlay *o;
    for (o = psx_overlays; o->id != 0; o++) {
        const char *base = port_strrchr(o->path, '/');
        size_t n = 0;
        base = base ? base + 1 : o->path;
        while (base[n] != '\0' && base[n] != '.') {
            n++;
        }
        if (port_strncmp(base, name, n) == 0 && name[n] == '\0') {
            return o;
        }
    }
    return NULL;
}

void psx_overlay_landed(uint32_t id, uint32_t off, uint32_t len) {
    const PsxOverlay *o = psx_overlay_by_id(id);
    const uint32_t *relocs;
    uint32_t lo, hi, s;
    if (!o) {
        port_fatal("psx_overlay_landed: no overlay has id %u", id);
    }
    /* Effects reach over the menus and movie over menumain: a load clears every other slot whose
     * resident overlay it overwrote, so a call into it stops instead of running on stale data. */
    lo = off;
    hi = off + len;
    for (s = 0; s < PSX_SLOT_COUNT; s++) {
        const PsxOverlay *r = psx_overlay_by_id(psx_ovl_resident[s]);
        uint32_t rlo, rhi;
        if (s == o->slot || !r) {
            continue;
        }
        rlo = r->vram & 0x1FFFFF;
        rhi = rlo + r->size;
        if (lo < rhi && rlo < hi) {
            port_log("overlay: %s overwrites %s\n", o->path, r->path);
            psx_ovl_resident[s] = 0;
        }
    }
    psx_ovl_resident[o->slot] = (uint16_t)id;
    relocs = psx_relocs(id);
    if (!relocs) {
        port_fatal("psxrel.bin has no section for overlay %u (%s)", id, o->path);
    }
    psx_relocate(relocs, off, len);
}

/* --- the game's reads from the disc (task C5) ------------------------------------------------------ */

/* Where each of psx_overlays' files is on the disc in the drive. The size is 0 while that isn't known. */
static struct {
    uint32_t lba, size;
} *places;

/* The game finds an overlay's file through a table: the one of contents that starts the disc's archive, or one
 * in the battle's or the field's own overlay. The tables are at the same place on every disc of the game and
 * hold other sectors. psxrel.bin says which entry is each overlay's: {its id, the id of the overlay that has
 * the table or 0 for the table of contents, the entry's place in that or in psx_ram}. */
static void read_places(uint32_t owner, const unsigned char *table) {
    const uint32_t *p = psx_relocs(SECTION_PLACES);
    if (!p) {
        port_fatal("psxrel.bin doesn't say where the overlays are");
    }
    for (; p[0] != 0xFFFFFFFFu; p += 3) {
        const uint32_t *entry = (const uint32_t *)(table + p[2]);
        if (p[1] == owner) {
            places[psx_overlay_by_id(p[0]) - psx_overlays].lba = entry[0];
            places[psx_overlay_by_id(p[0]) - psx_overlays].size = entry[1];
        }
    }
}

void psx_disc_changed(void) {
    static union {
        unsigned char bytes[PORT_SECTOR];
        uint32_t align;
    } contents;
    char name[] = "FF8DISC1.IMG";
    uint32_t i, lba, size;
    name[7] = (char)('0' + port_disc_number());
    if (!port_disc_find(name, &lba, &size)) {
        port_fatal("the disc has no %s", name);
    }
    if (!places && !(places = malloc(psx_overlay_count * sizeof *places))) {
        port_fatal("no memory for the overlays' places");
    }
    port_zero(places, psx_overlay_count * sizeof *places);
    if (port_disc_number() == 1) {
        for (i = 0; i < psx_overlay_count; i++) {
            places[i].lba = lba + psx_overlays[i].img_sector;
            places[i].size = psx_overlays[i].disc_size;
        }
        return;
    }
    port_disc_read(lba, contents.bytes, 1);
    read_places(0, contents.bytes);
}

/* --- the field overlay ----------------------------------------------------------------------------- */

void *port_field_files, *port_field_index, *port_field_movies;
unsigned int port_field_movie_count;
static uint32_t field_files_at, field_files_count; /* where the overlay has the files, in psx_ram, and of how many fields */

/* The address an instruction pair of the overlay's makes: a lui, and an instruction with the low half. */
static uint32_t address_in_code(const uint32_t *pair) {
    uint32_t high = *(uint32_t *)(psx_ram + pair[0]) << 16;
    return high + (uint32_t)(int32_t)(int16_t)*(uint32_t *)(psx_ram + pair[1]);
}

/* The overlay is the same on every disc but for three tables of the disc's fields and movies, one after the
 * other in the middle of its data. Longer ones move what follows, and the addresses in its code with it. The
 * port's code has disc 1's addresses. So the tables go to memory of their own, where port/config/patches.txt
 * has the code find them, and what follows them goes back to where disc 1 has it. No word of the overlay's
 * data is a pointer.
 *
 * The first two tables overlap: fields start at number 72, so the code's address for the index is 72 halfwords
 * before its first entry, inside the last six entries of the files. */
static void place_field_tables(void) {
    static uint32_t files[0x8000 / 4], fields[0x1000 / 4], movies[0x400 / 4];
    static const struct {
        uint32_t *to, size;
    } copies[3] = {{files, sizeof files}, {fields, sizeof fields}, {movies, sizeof movies}};
    const struct {
        uint32_t at[5]; /* disc 1's tables, what follows them, and the overlay's end, in psx_ram */
        uint32_t pair[3][2]; /* the code that makes the address of all but the first */
    } *t = (const void *)psx_relocs(SECTION_FIELD_TABLES);
    uint32_t at[4], i, n, rest;
    if (!t) {
        port_fatal("psxrel.bin says nothing of the field overlay's tables");
    }
    at[0] = t->at[0];
    for (i = 0; i < 3; i++) {
        at[i + 1] = address_in_code(t->pair[i]) & (PSX_RAM_SIZE - 1);
        if (at[i + 1] <= at[i] || at[i + 1] - at[i] > copies[i].size || at[i + 1] % 4 != 0) {
            port_fatal("this disc's field overlay has table %u from 0x%X to 0x%X", i, at[i], at[i + 1]);
        }
        port_copy(copies[i].to, psx_ram + at[i], at[i + 1] - at[i]);
    }
    /* The files' last entries reach into what the code calls the index. */
    if (at[2] - at[0] > sizeof files) {
        port_fatal("this disc's field overlay has too many files");
    }
    port_copy(files, psx_ram + at[0], at[2] - at[0]);
    port_field_files = files;
    field_files_at = at[0];
    field_files_count = (at[2] - at[0]) / 24;
    port_field_index = fields;
    port_field_movies = movies;
    port_field_movie_count = (at[3] - at[2]) / 8;
    rest = at[3];
    if (rest == t->at[3]) {
        return;
    }
    port_log("field: the disc's tables move its data by %d bytes\n", (int)(rest - t->at[3]));
    n = (t->at[4] - t->at[3]) / 4;
    for (i = 0; i < n; i++) {
        uint32_t word = rest > t->at[3] ? i : n - 1 - i;
        ((uint32_t *)(psx_ram + t->at[3]))[word] = ((uint32_t *)(psx_ram + rest))[word];
    }
    /* read_places looks for movie.ovl where disc 1 has the movies. */
    for (i = 0; i < 3; i++) {
        uint32_t here = t->at[i + 1] - t->at[i], there = at[i + 1] - at[i];
        port_copy(psx_ram + t->at[i], copies[i].to, here < there ? here : there);
    }
}

/* The size the game checks before it reads the room behind the nearest exit ahead. An exit to the world map has a
 * number below the index's first, and what the game takes for its entry can lead anywhere in main RAM. So look there,
 * as the PS1 does, and not that far from the tables in the program's own memory. Main's code isn't in psx_ram: the PS1
 * finds an instruction there, far too large a size, and the port a 0. */
unsigned int port_field_size(int field) {
    int entry = ((const int16_t *)port_field_index)[field];
    uint32_t size;
    if (entry >= 0 && (uint32_t)entry < field_files_count) {
        return ((const uint32_t *)port_field_files)[entry * 6 + 1];
    }
    size = *(const uint32_t *)(psx_ram + ((field_files_at + (uint32_t)entry * 24 + 4) & (PSX_RAM_SIZE - 1)));
    return size ? size : 0xFFFFFFFFu;
}

/* ------------------------------------------------------------------------------------------------- */

/* The sectors read since the game's last read ended: one run, [run_first, run_next). The game
 * reads a file in order (an LZS-packed one 10 sectors at a time), and reads a chunk again from
 * its start after an error, which stays in the run. */
static int run_open;
static uint32_t run_first, run_next;

void psx_cd_sector_read(uint32_t lba) {
    if (run_open && run_first <= lba && lba <= run_next) {
        if (lba + 1 > run_next) {
            run_next = lba + 1;
        }
        return;
    }
    run_open = 1;
    run_first = lba;
    run_next = lba + 1;
}

static int effect_runs; /* a battle effect does, from its start to its end */
static unsigned int effect_steps; /* how often the battle has run one, once in each of its frames */
static int effect_number;
static unsigned int effect_first; /* effect_steps when it started */

static void landed(const PsxOverlay *o) {
    const int field = port_strcmp(o->path, "bin/field/field.ovl") == 0;
    if (field) {
        place_field_tables();
    }
    psx_overlay_landed(o->id, o->vram & (PSX_RAM_SIZE - 1), o->size);
    port_log("overlay: %s (id %u) landed in slot %u at 0x%08X\n", o->path, o->id, o->slot, o->vram);
    if (o->slot == 0) { /* another in the battle's place */
        effect_runs = 0;
        port_wide_ends();
    }
    if (port_disc_number() != 1) {
        read_places(o->id, psx_ram);
    }
    if (field) {
        port_scenario_field_landed();
    }
}

void port_overlay_unpacked(const char *path) {
    const PsxOverlay *o;
    for (o = psx_overlays; o->id != 0 && port_strcmp(o->path, path) != 0; o++) {
    }
    if (o->id == 0) {
        port_fatal("no overlay is %s", path);
    }
    landed(o);
}

/* The overlay a read brought to another address than its own, and that address. */
static const PsxOverlay *elsewhere;
static const void *elsewhere_at;

/* What is at that address now isn't an overlay the port knows. */
static void replaced(const void *at) {
    const PsxOverlay *o;
    for (o = psx_overlays; o->id != 0; o++) {
        if ((const unsigned char *)at == psx_ram + (o->vram & (PSX_RAM_SIZE - 1))) {
            psx_ovl_resident[o->slot] = 0;
        }
    }
}

void port_overlay_copied(void *to, const void *from) {
    if (elsewhere && elsewhere_at == from && (unsigned char *)to == psx_ram + (elsewhere->vram & (PSX_RAM_SIZE - 1))) {
        landed(elsewhere);
    } else {
        replaced(to);
    }
}

/* --- battle effects ------------------------------------------------------------------------------ */

static void *effect_out[5]; /* __builtin_setjmp's: where a missing function leaves the effect */
static int in_effect;
static unsigned char *effect_over;

/* What the battle's D_800F16A4 points to: an action, followed by `more` others that belong to it. Its hits
 * are SubEntry records, one for each target and hit, worked out before the action is shown. */
typedef struct {
    unsigned char unk0[8];
    unsigned char (*hits)[24];
    const void *unkC;
    unsigned char count, more;
} Action;
#define MAX_HITS 64
static const void *hits_done[MAX_HITS];
static unsigned int nhits_done; /* since the action began */
static uint64_t hits_ours;      /* a bit for each that port_effect_hits did */
int port_effect_cut; /* the effect ended before its end */
int port_effect_stopped; /* the pictures it may have replaced aren't back yet */
/* The effect in memory was cut. In Zell's Duel and Irvine's Shot the battle calls its first function again for each
 * move or shot, which only gives the running effect more to do. After a cut nothing runs, and the battle would wait
 * for the end of it for good. */
static int effect_dead;
static int doing_hits;

/* The battle's seven fighters (BattleEffectSlot in include/battle.h), and how far the effect's own code has moved
 * each. Elvoret's entrance (effect 17) begins with him high above the screen and then lowers him: one that stops
 * in between would leave him up there for the whole battle. What the battle moves itself, such as a fighter who
 * runs back from an attack, isn't counted. */
#define FIGHTERS 7
extern unsigned char D_800EF2D0[FIGHTERS][0x9C];
#define FIGHTER_POS(i) ((int16_t *)(D_800EF2D0[i] + 0x1C))
static int16_t pos_before[FIGHTERS][3], moved[FIGHTERS][3];

/* Where the scratchpad's next free byte is (func_800B3698 and func_800B36B8 take and give back room). An effect
 * that is cut in between keeps its share, and after a few the battle runs into its own flags at 0x1F800390. */
extern unsigned char *D_800EEED8;
static unsigned char *scratch_before;

/* How much each of the stage's four tints (BattleTint in include/battle.h) counts. */
#define TINTS 4
extern unsigned char D_800EF738[TINTS][0x2C];
#define TINT_LEVEL(i) (*(uint16_t *)(D_800EF738[i] + 2))
static uint16_t tint_before[TINTS];

/* The battle's own flags at 0x1F8003AE say whether its windows show, and take the orders to show and to hide them
 * (func_800D056C). Many effects hide them and show them again at their end. One that is cut in between left the
 * player without windows until another effect showed them. With ATB on Wait and a list open, nobody acted again. */
#define WINDOWS (*(uint16_t *)(psx_scratchpad + 0x3AE))
#define WINDOWS_SHOWN 0x40
#define WINDOWS_SHOW 0x100
#define WINDOWS_HIDE 0x200
static int windows_before;

static void enter_effect(void) {
    int i, c;
    scratch_before = D_800EEED8;
    for (i = 0; i < FIGHTERS; i++) {
        for (c = 0; c < 3; c++) {
            pos_before[i][c] = FIGHTER_POS(i)[c];
        }
    }
    in_effect = 1;
}

static void leave_effect(void) {
    int i, c;
    in_effect = 0;
    for (i = 0; i < FIGHTERS; i++) {
        for (c = 0; c < 3; c++) {
            moved[i][c] = (int16_t)(moved[i][c] + FIGHTER_POS(i)[c] - pos_before[i][c]);
        }
    }
}

static void cut_effect(void) {
    int i, c;
    leave_effect();
    D_800EEED8 = scratch_before;
    for (i = 0; i < TINTS; i++) {
        TINT_LEVEL(i) = tint_before[i];
    }
    for (i = 0; i < FIGHTERS; i++) {
        for (c = 0; c < 3; c++) {
            FIGHTER_POS(i)[c] = (int16_t)(FIGHTER_POS(i)[c] - moved[i][c]);
            moved[i][c] = 0;
        }
    }
    if (windows_before) {
        WINDOWS = (uint16_t)((WINDOWS | WINDOWS_SHOW) & ~WINDOWS_HIDE);
    }
    port_effect_cut = 1;
    effect_runs = 0;
    effect_dead = 1;
    *effect_over = 1;
}

void port_effect_action(void) {
    nhits_done = 0;
    hits_ours = 0;
    port_effect_cut = 0;
}

static int find_hit(const void *hit) {
    unsigned int i;
    for (i = 0; i < nhits_done && hits_done[i] != hit; i++) {
    }
    return i < nhits_done ? (int)i : -1;
}

int port_effect_hit_done(const void *hit) {
    int i = find_hit(hit);
    if (i >= 0) {
        return !doing_hits && (hits_ours >> i & 1);
    }
    if (nhits_done < MAX_HITS) {
        hits_ours |= (uint64_t)doing_hits << nhits_done;
        hits_done[nhits_done++] = hit;
    }
    return 0;
}

int port_effect_hits(const void *action, void (*hit)(void *)) {
    const Action *a = action, *last = a + PORT_ACTIONS_MORE(a->more);
    for (; a <= last; a++) {
        int i;
        for (i = 0; i < a->count; i++) {
            if (find_hit(a->hits[i]) < 0 && nhits_done < MAX_HITS) {
                doing_hits = 1;
                hit(a->hits[i]);
                doing_hits = 0;
                return 1;
            }
        }
    }
    port_effect_cut = 0;
    return 0;
}

void *port_effect_start(void *(*entry)(void *), void *effect, unsigned char *over) {
    void *tasks = NULL;
    int i;
    const PsxOverlay *o;
    for (o = psx_overlays; o->vram != 0x801A0000; o++) {
    }
    effect_over = over;
    port_zero(moved, sizeof moved);
    for (i = 0; i < TINTS; i++) {
        tint_before[i] = TINT_LEVEL(i);
    }
    windows_before = (WINDOWS & (WINDOWS_SHOWN | WINDOWS_SHOW)) && !(WINDOWS & WINDOWS_HIDE);
    effect_first = effect_steps;
    port_log("effect: it starts in frame %u, at vblank %u\n", port_scenario_frames(), port_script_vblank());
    effect_runs = 1;
    enter_effect();
    if (psx_ovl_resident[o->slot] == 0) {
        port_log("effect: one the port doesn't have, left out\n");
    } else if (!effect_dead && __builtin_setjmp(effect_out) == 0) {
        tasks = entry(effect);
        leave_effect();
        return tasks;
    }
    cut_effect();
    return NULL;
}

int port_effect_run(int (*run)(void *), void *list) {
    enter_effect();
    if (__builtin_setjmp(effect_out) == 0) {
        int tasks = run(list);
        leave_effect();
        effect_steps++;
        if (tasks == 0) {
            effect_runs = 0;
            port_log("effect: it ends in frame %u, at vblank %u\n", port_scenario_frames(), port_script_vblank());
        }
        return tasks;
    }
    cut_effect();
    return 0;
}

void port_effect_missing(const char *name) {
    if (in_effect) {
        port_log("effect: it calls %s, which has no C yet, and ends there\n", name);
        port_effect_stopped = 1;
        __builtin_longjmp(effect_out, 1);
    }
}

int port_effect_number(void) {
    return effect_runs ? effect_number : 0;
}

int port_effect_step(void) {
    return (int)(effect_steps - effect_first);
}

/* A summon's effect runs at 0x80190000, and the battle starts it another way. So a fixture's effect takes the place
 * of a summon's when it is one, and of any other action's when it isn't. For command 250 the battle calls
 * 0x801B0000, so only an effect that runs there, 162 to 165, can take the place of its own. */
int port_effect_load(int effect, int entity, int command, int ability) {
    enum { DUEL = 11, SHOT = 14, BLUE_MAGIC = 15, SUMMON = 0xFE, AT_801B0000 = 250, FIRST_MONSTER = 3 };
    char name[16];
    const PsxOverlay *forced = NULL;
    effect_dead = 0;
    if (port_scenario.effect != PORT_SCENARIO_UNSET) {
        snprintf(name, sizeof name, "mag%03d", port_scenario.effect);
        forced = psx_overlay_by_name(name);
    }
    if (forced && (forced->vram == 0x80190000) == (command == SUMMON) &&
        (command != AT_801B0000 || forced->vram == 0x801B0000) && command != DUEL && command != SHOT &&
        command != BLUE_MAGIC && (port_scenario.effect_monsters != 1 || entity >= FIRST_MONSTER)) {
        port_log("effect: number %d for number %d\n", port_scenario.effect, effect);
        effect = port_scenario.effect;
    }
    snprintf(name, sizeof name, "mag%03d", effect);
    effect_number = effect;
    port_log("effect: number %d loads at vblank %u, entity %d, command %d, ability %d%s\n", effect,
             port_script_vblank(), entity, command, ability, psx_overlay_by_name(name) ? "" : ", not in the port");
    return effect;
}

/* ------------------------------------------------------------------------------------------------- */

void port_cd_read_done(void *dest) {
    const PsxOverlay *o;
    uint32_t off;
    if (!run_open) {
        return;
    }
    run_open = 0;
    for (o = psx_overlays; o->id != 0; o++) {
        uint32_t first = places[o - psx_overlays].lba, size = places[o - psx_overlays].size;
        /* An LZS-packed file is read in whole chunks of 10 sectors, so the run may go past it. */
        if (size != 0 && run_first == first && run_next >= first + (size + PORT_SECTOR - 1) / PORT_SECTOR) {
            break;
        }
    }
    if (o->id == 0) {
        /* A file the port doesn't know at an overlay's load address replaces that overlay: a battle
         * stage with no C, say. A call to the slot then stops with a message instead of running the
         * stage before. */
        replaced(dest);
        if (dest == elsewhere_at) {
            elsewhere = NULL;
        }
        return;
    }
    off = o->vram & (PSX_RAM_SIZE - 1);
    if ((unsigned char *)dest != psx_ram + off) {
        port_log("overlay: %s was read to %p, not its load address 0x%08X: not relocated there\n", o->path, dest,
                 o->vram);
        elsewhere = o;
        elsewhere_at = dest;
        return;
    }
    landed(o);
}

/* PSY-Z's CdRead returns when it has all the sectors, and the game stood still for it: 45 to 60 ms on the 3DS
 * whenever the field read the room behind the nearest exit ahead, with the player walking. The game polls its
 * loader as the PS1 needs it to, so the loader can wait instead, one step before CdRead, while the disc's worker
 * reads. Where the game does nothing but poll until the read is done, waiting has no use: after a few polls
 * without a VSync the loader reads as it always did. */
#define MAX_POLLS 16
static unsigned int polls;

/* A read that an effect starts may bring pictures that go over those of the frame it was started in, whose list hasn't
 * been drawn yet. No read of the PS1's drive ends in the same frame. Here the battle's next look at it, a moment later, could
 * find it done, and Quezacotl's lightning had a frame with the pictures of the dust after it. So while an effect runs,
 * a read takes at least as many of the battle's frames as the PS1's drive needs. It reads 5 sectors in 2 vblanks. In the emulator it takes
 * 4 vblanks more to start, and at least another 4 when it has to go to another place first. The battle has a frame every 4 vblanks.
 * It ends after the effect's step in its last frame, not before it. Carbuncle's rays (278) had the next pictures for two frames otherwise. */
enum { TO_START = 4, TO_SEEK = 4, VBLANKS_A_FRAME = 4 };
static struct {
    int lba, there;
    unsigned int step, vsyncs;
    int next; /* where the last read has left the drive */
} effect_read;

static unsigned int frames_to_read(int lba, unsigned int sectors) {
    return (sectors * 2 / 5 + TO_START + (lba != effect_read.next ? TO_SEEK : 0)) / VBLANKS_A_FRAME;
}

static int too_soon(int lba, unsigned int sectors) {
    if (!effect_runs) {
        effect_read.there = 0;
        return 0;
    }
    if (!effect_read.there || effect_read.lba != lba) {
        effect_read.there = 1;
        effect_read.lba = lba;
        effect_read.step = effect_steps + in_effect; /* a step that is being done doesn't count */
        effect_read.vsyncs = 0;
    }
    return (int)(effect_steps - effect_read.step) < (int)frames_to_read(lba, sectors) &&
           effect_read.vsyncs < 30 + sectors; /* or the battle has no frames while it waits for this one */
}

void port_cd_vsync(void) {
    polls = 0;
    effect_read.vsyncs++;
}

int port_cd_read_pending(int status, int lba, unsigned int sectors) {
    enum { START_READ = 3, START_PACKED = 7, PACKED_SECTORS = 10 }; /* CdReadStatus, and what it reads at a time */
    unsigned int now = sectors;
    if ((status != START_READ && status != START_PACKED) || polls >= MAX_POLLS) {
        return 0;
    }
    if (status == START_PACKED && now > PACKED_SECTORS) {
        now = PACKED_SECTORS;
    }
    if (port_disc_ready((uint32_t)lba, now, sectors) && !too_soon(lba, now)) {
        effect_read.there = 0;
        effect_read.next = lba + (int)now;
        return 0;
    }
    polls++;
    return 1;
}

void port_file_ptrs(void *p, unsigned int count) {
    uint32_t *word = p;
    for (; count != 0; count--, word++) {
        if (*word - 0x80000000u < PSX_RAM_SIZE) {
            *word = (uint32_t)(uintptr_t)(psx_ram + (*word & (PSX_RAM_SIZE - 1)));
        }
    }
}

/* The game's loader (src/cdrom.c). */
int32_t cdReadSync(int32_t lba, uint32_t size, uint8_t *dest, void (*callback)(void));
int32_t cdReadAsyncSync(int32_t lba, uint32_t size, void *dest, void (*callback)(void));

unsigned char *port_overlay_file(const PsxOverlay *o, uint32_t *size) {
    unsigned char *file = NULL;
    *size = places[o - psx_overlays].size;
    if (*size && !o->lzs) {
        file = malloc(*size);
    }
    if (file) {
        port_disc_read_bytes(places[o - psx_overlays].lba, file, *size);
    }
    return file;
}

int port_overlay_part(const PsxOverlay *o, uint32_t vram, void *dst, uint32_t size) {
    const uint32_t lba = places[o - psx_overlays].lba, whole = places[o - psx_overlays].size;
    const uint32_t from = vram - o->vram;
    unsigned char sector[PORT_SECTOR], *out = dst;
    uint32_t i;
    if (o->lzs || size > whole || from > whole - size) {
        return 0;
    }
    for (i = 0; i < size; i++) {
        if (i == 0 || (from + i) % PORT_SECTOR == 0) {
            port_disc_read(lba + (from + i) / PORT_SECTOR, sector, 1);
        }
        out[i] = sector[(from + i) % PORT_SECTOR];
    }
    return 1;
}

void port_overlay_load(const char *name) {
    const PsxOverlay *o = psx_overlay_by_name(name);
    uint32_t lba, size;
    unsigned char *dest;
    if (!o) {
        port_fatal("no overlay is called %s", name);
    }
    lba = places[o - psx_overlays].lba;
    size = places[o - psx_overlays].size;
    if (size == 0) {
        port_fatal("%s: another overlay's table says where it is on disc %d, and that one isn't loaded", name,
                   port_disc_number());
    }
    dest = psx_ram + (o->vram & (PSX_RAM_SIZE - 1));
    if (o->lzs) {
        cdReadAsyncSync((int32_t)lba, size, dest, NULL);
    } else {
        cdReadSync((int32_t)lba, size, dest, NULL);
    }
    if (psx_ovl_resident[o->slot] != o->id) {
        port_fatal("%s: the game's loader read %u bytes from LBA %u, but the overlay didn't land", name,
                   size, lba);
    }
}
