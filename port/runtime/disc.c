/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The user's disc images: sectors by LBA, and files by their ISO 9660 path. The game finds its
 * files itself through the table of contents in FF8DISC1.IMG (or the archive of the disc's own
 * number); the runtime needs the file system only for the boot executable, which tells the four
 * discs apart, and that archive. One image is in the drive at a time.
 *
 * Images: a .cue (its first data track's file), a raw .bin (2352-byte MODE2/2352 sectors, as Redump
 * dumps are), or an .iso of 2048-byte sectors. Which one a .bin is comes from its size.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "runtime.h"

static FILE *disc;
static char disc_file[1024]; /* its name */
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

/* What the game's loader reads in the background (port_disc_ready): the disc's worker brings it in blocks of
 * BLOCK sectors, and the game goes on meanwhile. Longer reads than this aren't put in the background. */
#define AHEAD 512
static struct {
    uint32_t lba, count;
    volatile uint32_t filled; /* sectors read so far */
    volatile int running, stop, failed;
    unsigned char data[AHEAD * 2352];
} ahead;

/* And what the port reads for itself then (port_disc_aside), a block at a time, so that the game never waits for more than that. */
static struct {
    uint32_t lba, count, tries;
    unsigned char *data;
    volatile int running;
} aside;
static volatile int reading_block; /* the worker is busy with one of blocks */

static int has_file_system(void);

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

/* Until the disc's worker has nothing to do. A background read goes on from there when the game next asks. */
static void wait_worker(void) {
    ahead.stop = 1;
    plat_async_wait(PORT_WORKER_DISC);
}

/* Put an image in the drive. Returns 0, and says why, when it isn't one. */
static int open_image(const char *path) {
    char track[1024];
    unsigned char sync[16];
    long size;
    if (ends_with(path, ".cue")) {
        cue_track(path, track, sizeof track);
        path = track;
    }
    wait_worker(); /* it may be reading ahead from the image before */
    blocks[0].count = blocks[1].count = 0;
    ahead.count = ahead.filled = 0;
    aside.lba = aside.count = aside.tries = 0;
    if (disc) {
        fclose(disc);
    }
    disc = fopen(path, "rb");
    if (!disc) {
        port_log("disc: can't open %s\n", path);
        return 0;
    }
    snprintf(disc_file, sizeof disc_file, "%s", path);
    fseek(disc, 0, SEEK_END);
    size = ftell(disc);
    raw_size = size % 2352 == 0 ? 2352 : 2048;
    if (size % (long)raw_size != 0 || size <= 16 * (long)raw_size) {
        port_log("disc: %s isn't an image: %ld bytes\n", path, size);
        return 0;
    }
    fseek(disc, 16 * (long)raw_size, SEEK_SET);
    if (fread(sync, 1, sizeof sync, disc) != sizeof sync) {
        port_log("disc: can't read sector 16 of %s\n", path);
        return 0;
    }
    data_at = raw_size == 2048 ? 0 : sync[15] == 1 ? 16 : 24;
    sectors = (uint32_t)size / raw_size;
    /* Straight into the blocks. */
    setvbuf(disc, NULL, _IONBF, 0);
    return 1;
}

/* The boot executable of each disc of the game. All four hold the same program. */
static const char *const boot_files[1 + PORT_DISCS] = {NULL, "SLUS_008.92", "SLUS_009.08", "SLUS_009.09", "SLUS_009.10"};
static char images[1 + PORT_DISCS][1024]; /* the image of each disc the user has */
static int inserted;

/* How often the drive's lid was opened, by libcd's count. CdSearchFile reads the directory again when it changes. */
extern int CD_nopen;

int port_disc_add(const char *path) {
    uint32_t lba, size;
    int n;
    if (!open_image(path) || !has_file_system()) {
        return 0;
    }
    inserted = 0;
    for (n = 1; n <= PORT_DISCS && !port_disc_find(boot_files[n], &lba, &size); n++) {
    }
    if (n > PORT_DISCS) {
        port_log("disc: %s isn't Final Fantasy VIII (USA)\n", path);
        return 0;
    }
    if (images[n][0] != '\0') {
        port_log("disc %d: %s is another image of it, which isn't used\n", n, path);
        return n;
    }
    if (port_strlen(path) >= sizeof images[n]) {
        port_fatal("%s: the path is too long", path);
    }
    port_copy(images[n], path, port_strlen(path) + 1);
    port_log("disc %d: %s (%u-byte sectors)\n", n, path, raw_size);
    return n;
}

int port_disc_insert(int number) {
    if (number < 1 || number > PORT_DISCS || images[number][0] == '\0') {
        port_log("disc %d: there is no image of it\n", number);
        return 0;
    }
    if (number != inserted) {
        if (!open_image(images[number])) {
            port_fatal("can't read %s any more", images[number]);
        }
        inserted = number;
        CD_nopen++;
        plat_disc_inserted(images[number]);
        psx_disc_changed();
        port_log("disc %d is in the drive\n", number);
    }
    return 1;
}

int port_disc_number(void) {
    return inserted;
}

const char *port_disc_boot_file(void) {
    return boot_files[inserted];
}

static PortDiscLoad load; /* read_block runs once at a time, and the rest is on the game's thread */

void port_disc_load(PortDiscLoad *out) {
    *out = load;
    load.longest = 0;
}

uint32_t port_disc_reads(void) {
    return load.reads;
}

uint64_t port_disc_waited(void) {
    return load.waited;
}

static int read_once(uint32_t lba, uint32_t count, unsigned char *out) {
    return disc && fseek(disc, (long)lba * (long)raw_size, SEEK_SET) == 0 && fread(out, raw_size, count, disc) == count;
}

/* After a read that failed, such as when the console has slept: another try with the file opened anew. */
static int read_anew(uint32_t lba, uint32_t count, unsigned char *out) {
    FILE *f = fopen(disc_file, "rb");
    port_log("disc: a read of %u sectors at %u failed; %s again\n", (unsigned int)count, (unsigned int)lba, f ? "opened" : "can't open it");
    if (!f) {
        return 0;
    }
    fclose(disc);
    disc = f;
    setvbuf(disc, NULL, _IONBF, 0);
    return read_once(lba, count, out);
}

static uint32_t read_sectors(uint32_t lba, uint32_t count, unsigned char *out) {
    uint64_t start = plat_ticks();
    if (!read_once(lba, count, out) && !read_anew(lba, count, out)) {
        count = 0;
    }
    start = plat_ticks() - start;
    load.reads++;
    load.bytes += count * raw_size;
    load.ticks += start;
    if (start > load.longest) {
        load.longest = start;
    }
    return count;
}

static void read_block(void *arg) {
    Block *b = arg;
    b->count = read_sectors(b->lba, b->count, b->data);
    __sync_synchronize();
    reading_block = 0;
}

static int background, kb_a_second;

void port_disc_background(int speed) {
    background = 1;
    kb_a_second = speed;
}

static void read_ahead(void *arg) {
    while (1) {
        uint32_t left, n;
        plat_rest_point(PORT_WORKER_DISC);
        if (ahead.stop || ahead.filled >= ahead.count) {
            break;
        }
        left = ahead.count - ahead.filled;
        n = read_sectors(ahead.lba + ahead.filled, left < BLOCK ? left : BLOCK, ahead.data + ahead.filled * raw_size);
        if (n == 0) {
            ahead.failed = 1;
            break;
        }
        if (kb_a_second) {
            struct timespec wait = {0, (long)(n * raw_size / 1024 * 1000000 / (uint32_t)kb_a_second * 1000)};
            nanosleep(&wait, NULL);
        }
        __sync_synchronize();
        ahead.filled += n;
    }
    __sync_synchronize();
    ahead.running = 0;
}

int port_disc_ready(uint32_t lba, uint32_t count, uint32_t total) {
    if (!background || !disc || count > AHEAD || lba >= sectors || count > sectors - lba) {
        return 1;
    }
    if (lba >= ahead.lba && lba + count <= ahead.lba + ahead.filled) {
        return 1;
    }
    if (lba < ahead.lba || lba + count > ahead.lba + ahead.count) {
        /* Something else. What the worker still reads for the game's last request isn't wanted any more. */
        ahead.stop = 1;
        if (ahead.running) {
            return 0;
        }
        total = total < count ? count : total > AHEAD ? AHEAD : total;
        ahead.lba = lba;
        ahead.count = total < sectors - lba ? total : sectors - lba;
        ahead.filled = 0;
        ahead.failed = 0;
    }
    if (!ahead.running) {
        if (ahead.failed) {
            ahead.failed = 0;
            return 1; /* the game's own read tries again, and says so if it fails too */
        }
        ahead.stop = 0;
        ahead.running = 1;
        if (!plat_async(PORT_WORKER_DISC, read_ahead, NULL)) {
            ahead.running = 0;
            return 1;
        }
    }
    return 0;
}

static void read_aside(void *arg) {
    (void)arg;
    aside.count = read_sectors(aside.lba, aside.count, aside.data);
    __sync_synchronize();
    aside.running = 0;
}

/* The worker is only given work when it has none, since plat_async waits for that. */
uint32_t port_disc_aside(uint32_t lba, uint32_t count, void *dst) {
    unsigned char *out = dst;
    uint32_t i, n;
    if (!disc || lba >= sectors || count > sectors - lba) {
        return 0;
    }
    if (!background) {
        port_disc_read(lba, dst, count);
        return count;
    }
    if (aside.running) {
        return 0;
    }
    if (aside.lba == lba && aside.count) {
        n = aside.count < count ? aside.count : count;
        for (i = 0; i < n; i++) {
            port_copy(out + i * PORT_SECTOR, aside.data + i * raw_size + data_at, PORT_SECTOR);
        }
        aside.lba = aside.count = aside.tries = 0;
        return n;
    }
    if (!aside.data) {
        aside.data = malloc(BLOCK * 2352);
    }
    aside.tries = aside.lba == lba ? aside.tries + 1 : 0; /* it is the same again only after a read that failed */
    if (!aside.data || ahead.running || reading_block || aside.tries > 3) {
        return 0;
    }
    aside.lba = lba;
    aside.count = count < BLOCK ? count : BLOCK;
    aside.running = 1;
    if (!plat_async(PORT_WORKER_DISC, read_aside, NULL)) {
        read_aside(NULL);
    }
    return 0;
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
    if (lba - ahead.lba < ahead.filled) {
        return ahead.data + (lba - ahead.lba) * raw_size;
    }
    if (lba - b->lba >= b->count) {
        uint64_t start = plat_ticks();
        wait_worker();
        if (lba - ahead.lba < ahead.filled) {
            load.waited += plat_ticks() - start;
            return ahead.data + (lba - ahead.lba) * raw_size;
        }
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
        wait_worker();
        load.waited += plat_ticks() - start;
        place_block(next, b->lba + b->count, BLOCK);
        reading_block = next->count != 0;
        if (next->count && !plat_async(PORT_WORKER_DISC, read_block, next)) {
            next->count = 0;
            reading_block = 0;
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

int port_disc_there(void) {
    static unsigned char sector[2352];
    if (!disc) {
        return 0;
    }
    wait_worker();
    return read_sectors(16, 1, sector) == 1 && port_memcmp(sector + data_at + 1, "CD001", 5) == 0;
}

static int has_file_system(void) {
    unsigned char sector[PORT_SECTOR];
    port_disc_read(16, sector, 1);
    if (port_memcmp(sector + 1, "CD001", 5) != 0) {
        port_log("disc: the image has no ISO 9660 volume descriptor\n");
        return 0;
    }
    return 1;
}

int port_disc_find(const char *path, uint32_t *lba, uint32_t *size) {
    unsigned char sector[PORT_SECTOR];
    uint32_t dir, dir_size;
    port_disc_read(16, sector, 1);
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
