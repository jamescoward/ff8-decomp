/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * main's data and the overlays, from the user's disc into psx_ram, with their pointer words
 * relocated (docs/port-design.md section 5). The tables come from psxrel.bin
 * (port/tools/gen_relocs.py), which the user makes from their own disc.
 *
 * Partly adapted from ff9-3ds port/psx/psxrel.c and port/psx/mem.c
 * (https://github.com/maurizi/ff9-3ds, commit 41c3c74), GPL-3.0-or-later. Changed for FF8: the
 * file's magic and section layout, slots that clear each other, and FF8's table of contents.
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

/* The game's table of contents (img_toc.bin, the first sector of FF8DISC1.IMG, which the game
 * loads to 0x80097400) holds {LBA, size} pairs. The menu files' pairs start at 0x80097420
 * (g_menuFileDescs), in the order of include/imgtoc.h's DiscFile. */
static const char *const menu_files[] = {
    "menumain", "menucfg", "menupty", "menusts", "menuabl", "menushop", "menuext", "menuitem", "menumgc",
    "menugf", "menujnc2", "menusav", "menucrd", "menututo", "menutmag", "menutips", "menutest",
};
#define MENU_TOC_WORD (0x20 / 4)

int port_overlay_load(const char *name) {
    const PsxOverlay *o = psx_overlay_by_name(name);
    uint32_t toc[PORT_SECTOR / 4], img_lba, img_size, lba, size, off, i;
    if (!o) {
        port_fatal("no overlay is called %s", name);
    }
    for (i = 0; i < sizeof menu_files / sizeof menu_files[0]; i++) {
        if (port_strcmp(menu_files[i], name) == 0) {
            break;
        }
    }
    if (i == sizeof menu_files / sizeof menu_files[0]) {
        return 0;
    }
    if (!port_disc_find(IMG_FILE, &img_lba, &img_size)) {
        port_fatal("the disc has no %s", IMG_FILE);
    }
    port_disc_read(img_lba, toc, 1);
    lba = toc[MENU_TOC_WORD + 2 * i];
    size = toc[MENU_TOC_WORD + 2 * i + 1];
    off = o->vram & 0x1FFFFF;
    if (size == 0 || size > o->size || off + size > PSX_RAM_SIZE) {
        port_fatal("%s: the table of contents gives %u bytes at LBA %u, and the overlay is %u", name, size, lba,
                   o->size);
    }
    port_disc_read_bytes(lba, psx_ram + off, size);
    psx_overlay_landed(o->id, off, size);
    port_log("overlay: %s (id %u) in slot %u at 0x%08X, %u bytes from LBA %u\n", o->path, o->id, o->slot, o->vram,
             size, lba);
    return 1;
}
