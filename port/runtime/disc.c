/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The user's disc image: sectors by LBA, and files by their ISO 9660 path. The game finds its
 * files itself through the table of contents in FF8DISC1.IMG; the runtime needs the file system
 * only for the boot executable and that archive.
 *
 * Images: a .cue (its first data track's file), a raw .bin (2352-byte MODE2/2352 sectors, as Redump
 * dumps are), or an .iso of 2048-byte sectors. Which one a .bin is comes from its size.
 */
#include <stdio.h>

#include "runtime.h"

static FILE *disc;
static uint32_t raw_size;   /* bytes per sector in the file: 2352 or 2048 */
static uint32_t data_at;    /* offset of the user data in a sector: 24 for MODE2/2352, 16 for MODE1 */
static uint32_t sectors;    /* in the image */

/* The image is read in blocks, since on an SD card a read costs as much as the first 3 KB it brings: a
 * movie's ten sectors a frame took 22 ms one at a time. A block is short where the game has just gone
 * to another place, and long once it reads on; then the one after it is read ahead by the disc's
 * worker, so that the game doesn't wait for the card at all. */
#define FIRST_BLOCK 8
#define BLOCK 32
typedef struct {
    uint32_t lba, count; /* the sectors it holds: none after a read that failed */
    unsigned char data[BLOCK * 2352];
} Block;
static Block blocks[2]; /* the one being used, and the one read ahead */
static int current;

static int ends_with(const char *s, const char *tail) {
    size_t n = port_strlen(s), m = port_strlen(tail);
    size_t i;
    if (n < m) {
        return 0;
    }
    for (i = 0; i < m; i++) {
        char a = s[n - m + i], b = tail[i];
        if (a >= 'A' && a <= 'Z') {
            a += 'a' - 'A';
        }
        if (a != b) {
            return 0;
        }
    }
    return 1;
}

/* The file a .cue's first track names, beside the .cue. */
static void cue_track(const char *cue, char *out, size_t size) {
    FILE *f = fopen(cue, "r");
    char line[512];
    const char *slash = port_strrchr(cue, '/');
    int dir = slash ? (int)(slash - cue + 1) : 0;
    if (!f) {
        port_fatal("can't open %s", cue);
    }
    while (fgets(line, sizeof line, f)) {
        char *at = line, *q = port_strchr(line, '"'), *e;
        while (*at == ' ' || *at == '\t') {
            at++;
        }
        if (port_strncmp(at, "FILE", 4) != 0 || q == NULL || (e = port_strchr(q + 1, '"')) == NULL) {
            continue;
        }
        *e = '\0';
        snprintf(out, size, "%.*s%s", dir, cue, q + 1);
        fclose(f);
        return;
    }
    fclose(f);
    port_fatal("%s names no FILE", cue);
}

void port_disc_open(const char *path) {
    char track[1024];
    long size;
    if (ends_with(path, ".cue")) {
        cue_track(path, track, sizeof track);
        path = track;
    }
    disc = fopen(path, "rb");
    if (!disc) {
        port_fatal("can't open the disc image %s", path);
    }
    fseek(disc, 0, SEEK_END);
    size = ftell(disc);
    if (size > 0 && size % 2352 == 0) {
        unsigned char sync[16];
        raw_size = 2352;
        fseek(disc, 16 * 2352, SEEK_SET);
        if (fread(sync, 1, sizeof sync, disc) != sizeof sync) {
            port_fatal("%s: can't read sector 16", path);
        }
        data_at = sync[15] == 1 ? 16 : 24;
    } else if (size > 0 && size % 2048 == 0) {
        raw_size = 2048;
        data_at = 0;
    } else {
        port_fatal("%s: not a disc image (%ld bytes is neither 2352- nor 2048-byte sectors)", path, size);
    }
    sectors = (uint32_t)size / raw_size;
    /* Straight into the blocks. */
    setvbuf(disc, NULL, _IONBF, 0);
    port_log("disc: %s (%u-byte sectors)\n", path, raw_size);
}

static PortDiscLoad load; /* read_block runs once at a time, and the rest is on the game's thread */

void port_disc_load(PortDiscLoad *out) {
    *out = load;
    load.longest = 0;
}

static void read_block(void *arg) {
    Block *b = arg;
    uint64_t start = plat_ticks();
    if (fseek(disc, (long)b->lba * (long)raw_size, SEEK_SET) != 0 || fread(b->data, raw_size, b->count, disc) != b->count) {
        b->count = 0;
    }
    start = plat_ticks() - start;
    load.reads++;
    load.bytes += b->count * raw_size;
    load.ticks += start;
    if (start > load.longest) {
        load.longest = start;
    }
}

static void place_block(Block *b, uint32_t lba, uint32_t count) {
    b->lba = lba;
    b->count = lba >= sectors ? 0 : sectors - lba < count ? sectors - lba : count;
}

/* A whole sector as the image has it. It stays there until the next call. */
static const unsigned char *sector_at(uint32_t lba) {
    Block *b = &blocks[current], *next = &blocks[!current];
    if (!disc) {
        port_fatal("no disc image is open");
    }
    if (lba - b->lba >= b->count) {
        uint64_t start = plat_ticks();
        plat_async_wait(PORT_WORKER_DISC);
        if (lba - next->lba >= next->count) {
            place_block(next, lba, b->count && lba == b->lba + b->count ? BLOCK : FIRST_BLOCK);
            read_block(next);
            if (next->count == 0) {
                port_fatal("can't read disc sector %lu", (unsigned long)lba);
            }
        }
        current = !current;
        b = next;
        next = &blocks[!current];
        load.waited += plat_ticks() - start;
    }
    if (lba - b->lba >= b->count / 2 && next->lba != b->lba + b->count) {
        uint64_t start = plat_ticks();
        plat_async_wait(PORT_WORKER_DISC);
        load.waited += plat_ticks() - start;
        place_block(next, b->lba + b->count, BLOCK);
        if (next->count && !plat_async(PORT_WORKER_DISC, read_block, next)) {
            next->count = 0;
        }
    }
    return b->data + (lba - b->lba) * raw_size;
}

void port_disc_read(uint32_t lba, void *dst, uint32_t count) {
    unsigned char *out = dst;
    uint32_t i;
    for (i = 0; i < count; i++) {
        port_copy(out + i * PORT_SECTOR, sector_at(lba + i) + data_at, PORT_SECTOR);
    }
}

void port_disc_read_bytes(uint32_t lba, void *dst, uint32_t size) {
    unsigned char sector[PORT_SECTOR];
    unsigned char *out = dst;
    uint32_t whole = size / PORT_SECTOR;
    port_disc_read(lba, out, whole);
    if (size % PORT_SECTOR) {
        port_disc_read(lba + whole, sector, 1);
        port_copy(out + whole * PORT_SECTOR, sector, size % PORT_SECTOR);
    }
}

static unsigned char bcd(uint32_t n) {
    return (unsigned char)((n / 10) << 4 | n % 10);
}

void port_disc_read_raw(uint32_t lba, void *dst) {
    unsigned char *out = dst;
    uint32_t at;
    if (raw_size == 2352) {
        port_copy(out, sector_at(lba), 2352);
        return;
    }
    port_zero(out, 2352);
    port_disc_read(lba, out + 24, 1);
    for (at = 1; at < 11; at++) {
        out[at] = 0xFF;
    }
    at = lba + 150;
    out[12] = bcd(at / 75 / 60);
    out[13] = bcd(at / 75 % 60);
    out[14] = bcd(at % 75);
    out[15] = 2;
    out[18] = out[22] = 0x08; /* subheader: data */
}

static uint32_t le32(const unsigned char *p) {
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

/* Whether a directory record's name is `name` (length n), ignoring case and a ";1" version. */
static int same_name(const unsigned char *rec, const char *name, size_t n) {
    size_t len = rec[32], i;
    const unsigned char *id = rec + 33;
    for (i = 0; i < len; i++) {
        if (id[i] == ';') {
            len = i;
        }
    }
    if (len != n) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        char a = id[i], b = name[i];
        if (a >= 'a' && a <= 'z') {
            a -= 'a' - 'A';
        }
        if (b >= 'a' && b <= 'z') {
            b -= 'a' - 'A';
        }
        if (a != b) {
            return 0;
        }
    }
    return 1;
}

int port_disc_find(const char *path, uint32_t *lba, uint32_t *size) {
    unsigned char sector[PORT_SECTOR];
    uint32_t dir, dir_size;
    port_disc_read(16, sector, 1);
    if (port_memcmp(sector + 1, "CD001", 5) != 0) {
        port_fatal("the disc image has no ISO 9660 volume descriptor");
    }
    dir = le32(sector + 156 + 2);
    dir_size = le32(sector + 156 + 10);
    while (*path) {
        const char *end = port_strchr(path, '/');
        size_t n = end ? (size_t)(end - path) : port_strlen(path);
        uint32_t s;
        int found = 0;
        for (s = 0; s * PORT_SECTOR < dir_size && !found; s++) {
            uint32_t at = 0;
            port_disc_read(dir + s, sector, 1);
            while (at < PORT_SECTOR && sector[at] != 0) {
                const unsigned char *rec = sector + at;
                if (same_name(rec, path, n)) {
                    dir = le32(rec + 2);
                    dir_size = le32(rec + 10);
                    found = 1;
                    break;
                }
                at += rec[0];
            }
        }
        if (!found) {
            return 0;
        }
        path += n;
        if (*path == '/') {
            path++;
        }
    }
    *lba = dir;
    *size = dir_size;
    return 1;
}
