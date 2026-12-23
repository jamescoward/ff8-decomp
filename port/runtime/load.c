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

#define PSXREL_VERSION 1
#define MAIN_FILE "SLUS_008.92"
#define IMG_FILE "FF8DISC1.IMG"

static uint32_t *rel;
static uint32_t rel_sections;

void psx_relocs_load(const char *path) {
    FILE *f = fopen(path, "rb");
    long size;
    if (!f) {
        port_fatal("can't open %s: make it with port/tools/gen_relocs.py (port/README.md)", path);
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    rel = size >= 16 ? malloc((size_t)size) : NULL;
    if (!rel || fread(rel, 1, (size_t)size, f) != (size_t)size) {
        port_fatal("%s: can't read it", path);
    }
    fclose(f);
    if (port_memcmp(rel, "FF8R", 4) != 0 || rel[1] != PSXREL_VERSION) {
        port_fatal("%s: not a version %d relocation table", path, PSXREL_VERSION);
    }
    if (rel[2] != psx_linkinfo_id) {
        port_fatal("%s was made for another build of the program (link id %08X, this one is %08X): "
                   "make it again with port/tools/gen_relocs.py", path, rel[2], psx_linkinfo_id);
    }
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
    if (!port_disc_find(MAIN_FILE, &lba, &size)) {
        port_fatal("the disc has no %s: is it Final Fantasy VIII disc 1 (USA)?", MAIN_FILE);
    }
    if (size != want_size) {
        port_fatal("the disc's %s is %u bytes, not %u: not the release this program is for", MAIN_FILE, size,
                   want_size);
    }
    exe = malloc((size + PORT_SECTOR - 1) / PORT_SECTOR * PORT_SECTOR);
    if (!exe) {
        port_fatal("no memory for %s", MAIN_FILE);
    }
    port_disc_read(lba, exe, (size + PORT_SECTOR - 1) / PORT_SECTOR);
    h = 0x811C9DC5u;
    for (c = 0; c < nchunks; c++) {
        for (i = 0; i < chunks[3 * c + 1]; i++) {
            h = (h ^ exe[chunks[3 * c + 2] + i]) * 0x01000193u;
        }
    }
    if (h != want_hash) {
        port_fatal("the disc's %s isn't the one psxrel.bin was made from", MAIN_FILE);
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

/* The LBA of FF8DISC1.IMG, which holds every overlay's file. */
static uint32_t img_lba(void) {
    static uint32_t lba;
    uint32_t size;
    if (lba == 0 && !port_disc_find(IMG_FILE, &lba, &size)) {
        port_fatal("the disc has no %s", IMG_FILE);
    }
    return lba;
}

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

static void landed(const PsxOverlay *o) {
    psx_overlay_landed(o->id, o->vram & (PSX_RAM_SIZE - 1), o->size);
    port_log("overlay: %s (id %u) landed in slot %u at 0x%08X\n", o->path, o->id, o->slot, o->vram);
    if (port_strcmp(o->path, "bin/field/field.ovl") == 0) {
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
static int doing_hits;

/* The effects that call func_800AB11C at their end: NORG comes out of his pod, and Sphinxaur and the fake
 * president change into their next form. */
static const char *const next_forms[] = {"bin/battle/mag/mag020.ovl", "bin/battle/mag/mag303.ovl",
                                         "bin/battle/mag/mag315.ovl"};
int port_effect_brings_in;

static void cut_effect(void) {
    unsigned int i, s;
    for (i = 0; i < sizeof next_forms / sizeof next_forms[0]; i++) {
        for (s = 0; s < PSX_SLOT_COUNT; s++) {
            const PsxOverlay *o = psx_overlay_by_id(psx_ovl_resident[s]);
            port_effect_brings_in |= o && port_strcmp(o->path, next_forms[i]) == 0;
        }
    }
    in_effect = 0;
    port_effect_cut = 1;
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
    const Action *a = action, *last = a + a->more;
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
    const PsxOverlay *o;
    for (o = psx_overlays; o->vram != 0x801A0000; o++) {
    }
    effect_over = over;
    if (psx_ovl_resident[o->slot] == 0) {
        port_log("effect: one the port doesn't have, left out\n");
    } else if (__builtin_setjmp(effect_out) == 0) {
        in_effect = 1;
        tasks = entry(effect);
        in_effect = 0;
        return tasks;
    }
    cut_effect();
    return NULL;
}

int port_effect_run(int (*run)(void *), void *list) {
    if (__builtin_setjmp(effect_out) == 0) {
        int tasks;
        in_effect = 1;
        tasks = run(list);
        in_effect = 0;
        return tasks;
    }
    cut_effect();
    return 0;
}

void port_effect_missing(const char *name) {
    if (in_effect) {
        port_log("effect: it calls %s, which has no C yet, and ends there\n", name);
        __builtin_longjmp(effect_out, 1);
    }
}

void port_effect_load(int effect, int entity, int command, int ability) {
    char name[16];
    snprintf(name, sizeof name, "mag%03d", effect);
    port_log("effect: number %d loads, entity %d, command %d, ability %d%s\n", effect, entity, command, ability,
             psx_overlay_by_name(name) ? "" : ", not in the port");
}

/* ------------------------------------------------------------------------------------------------- */

void port_cd_read_done(void *dest) {
    const PsxOverlay *o;
    uint32_t base, off;
    if (!run_open) {
        return;
    }
    run_open = 0;
    base = img_lba();
    for (o = psx_overlays; o->id != 0; o++) {
        uint32_t first = base + o->img_sector;
        /* An LZS-packed file is read in whole chunks of 10 sectors, so the run may go past it. */
        if (run_first == first && run_next >= first + (o->disc_size + PORT_SECTOR - 1) / PORT_SECTOR) {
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

void port_overlay_load(const char *name) {
    const PsxOverlay *o = psx_overlay_by_name(name);
    uint32_t lba;
    unsigned char *dest;
    if (!o) {
        port_fatal("no overlay is called %s", name);
    }
    lba = img_lba() + o->img_sector;
    dest = psx_ram + (o->vram & (PSX_RAM_SIZE - 1));
    if (o->lzs) {
        cdReadAsyncSync((int32_t)lba, o->disc_size, dest, NULL);
    } else {
        cdReadSync((int32_t)lba, o->disc_size, dest, NULL);
    }
    if (psx_ovl_resident[o->slot] != o->id) {
        port_fatal("%s: the game's loader read %u bytes from LBA %u, but the overlay didn't land", name,
                   o->disc_size, lba);
    }
}
