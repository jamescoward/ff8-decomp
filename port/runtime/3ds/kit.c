/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Putting a console kit in place from its zip (kit.h). The zip came over the network, so nothing in it is believed:
 *
 *   1. Its list of files is read. Each name has to be one that a kit has (target_of), and each size within that
 *      file's limit. The mac folder is passed over. Anything else refuses the whole kit.
 *   2. Each file is unpacked to update/N.new, read back from the card, and compared with the zip's sum. psxrel.bin has
 *      to carry the link id that is in the program (port/tools/gen_link.py). Up to here nothing in use has changed.
 *   3. update/ready lists them. From then on the change is made: when the console goes off in the middle, the next
 *      start of either program makes the rest of it (kit_finish).
 *   4. Each one takes its name, the program last. A save in slot 2 that isn't the kit's goes to "bu10 kept" first.
 *
 * The card's file system can't put one file in another's place in one step. So the program that was there is
 * ff8-old.3dsx for a moment: there is always one that the Homebrew Launcher can start.
 */
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <unistd.h>

#include "../runtime.h"
#include "kit.h"

#define READY KIT_FOLDER "/ready"
#define PROGRAM "ff8.3dsx"
#define OLD_PROGRAM "ff8-old.3dsx"
#define RELOCS "psxrel.bin"
#define KEPT "bu10 kept"
#define MAX_FILES 100
#define MAX_LIST 0x10000 /* of the zip's own list of its files */
#define NAME 80
#define MB (1u << 20)

/* --- which files a kit has ------------------------------------------------------------------------ */

static int same_letters(const char *a, const char *b) {
    while (*a && tolower((unsigned char)*a) == tolower((unsigned char)*b)) {
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b) == 0;
}

static int is_save(const char *name) {
    return port_strncmp(name, "bu10/", 5) == 0;
}

/* The most bytes the file may have, for a name in the data folder that a kit may write, or 0. */
static uint32_t limit_of(const char *name) {
    static const struct {
        const char *name;
        uint32_t limit;
    } files[] = {{PROGRAM, 32 * MB}, {RELOCS, 16 * MB}, {"build.txt", 0x4000}, {"READ ME.txt", 0x40000}, {"PUT DISC 1 HERE.txt", 0x4000}};
    size_t i, n = port_strlen(name);
    for (i = 0; i < sizeof files / sizeof files[0]; i++) {
        if (port_strcmp(name, files[i].name) == 0) {
            return files[i].limit;
        }
    }
    /* The game's own saves: BASLUSP00892042600 to 14. */
    if (port_strncmp(name, "bu10/BASLUSP008920426", 21) == 0) {
        return n == 23 && isdigit((unsigned char)name[21]) && isdigit((unsigned char)name[22]) &&
                       (name[21] - '0') * 10 + name[22] - '0' < 15 ? 8192 : 0;
    }
    /* A fixture for the start menu: "tests/1 A field (doors).txt". */
    if (port_strncmp(name, "tests/", 6) == 0 && isdigit((unsigned char)name[6]) && n > 10 && n < 60 &&
        port_strcmp(name + n - 4, ".txt") == 0) {
        for (i = 6; i < n; i++) {
            if (!isalnum((unsigned char)name[i]) && !port_strchr(" -()", name[i]) && !(name[i] == '.' && i == n - 4)) {
                return 0;
            }
        }
        return 0x4000;
    }
    return 0;
}

/* The name in the data folder of a file in the zip, "" for one to pass over, or NULL for one no kit has. */
static const char *target_of(const char *name) {
    static const char *const folders[] = {"3ds/", "3ds/ff8/", "3ds/ff8/tests/", "3ds/ff8/bu10/"};
    size_t i;
    if (name[0] == '/' || port_strchr(name, '\\') || port_strchr(name, ':')) {
        return NULL;
    }
    for (i = 0; name[i]; i++) {
        if ((unsigned char)name[i] < ' ' || ((i == 0 || name[i - 1] == '/') && name[i] == '.')) {
            return NULL;
        }
    }
    if (port_strncmp(name, "mac/", 4) == 0) {
        return "";
    }
    for (i = 0; i < sizeof folders / sizeof folders[0]; i++) {
        if (port_strcmp(name, folders[i]) == 0) {
            return "";
        }
    }
    return port_strncmp(name, "3ds/ff8/", 8) == 0 && limit_of(name + 8) ? name + 8 : NULL;
}

/* --- small things --------------------------------------------------------------------------------- */

static uint32_t get16(const uint8_t *p) {
    return p[0] | (uint32_t)p[1] << 8;
}

static uint32_t get32(const uint8_t *p) {
    return get16(p) | get16(p + 2) << 16;
}

static uint32_t crc_table[256];

static uint32_t crc_more(uint32_t crc, const uint8_t *p, size_t n) {
    crc = ~crc;
    if (!crc_table[1]) {
        uint32_t i, j;
        for (i = 0; i < 256; i++) {
            uint32_t c = i;
            for (j = 0; j < 8; j++) {
                c = c & 1 ? c >> 1 ^ 0xEDB88320u : c >> 1;
            }
            crc_table[i] = c;
        }
    }
    while (n--) {
        crc = crc_table[(crc ^ *p++) & 0xFF] ^ crc >> 8;
    }
    return ~crc;
}

static int exists(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

/* The file's bytes are on the card once this has returned 0. */
static int close_whole(FILE *f) {
    int bad = fflush(f) != 0 || fsync(fileno(f)) != 0;
    return fclose(f) != 0 || bad ? -1 : 0;
}

/* The bytes that are free. The most there can be when the card doesn't say. */
static uint64_t room(void) {
    struct statvfs st;
    return statvfs(".", &st) == 0 ? (uint64_t)st.f_bavail * st.f_bsize : UINT64_MAX;
}

static int full(Phone *phone, uint64_t missing) {
    return phone_say(phone, 1, 0, "The card is full: %u MB more are needed. Nothing was changed.",
                     (unsigned int)(missing / MB + 1));
}

static int cant_write(Phone *phone) {
    if (errno == ENOSPC || room() < MB) {
        return full(phone, 0);
    }
    return phone_say(phone, 1, 0, "The card can't be written to. Nothing was changed.");
}

int kit_room(Phone *phone, uint32_t size) {
    uint64_t needed = (uint64_t)size * 3 + MB, there = room();
    return there < needed ? full(phone, needed - there) : 0;
}

/* --- the zip's list ------------------------------------------------------------------------------- */

typedef struct {
    char name[NAME]; /* in the data folder */
    uint32_t at, packed, size, crc;
    int deflated;
} Entry;

#define WINDOW 0x8000

typedef struct {
    Phone *phone;
    FILE *zip;
    uint32_t zip_size;
    Entry files[MAX_FILES];
    int count;
    uint8_t in[0x4000], window[WINDOW], list[MAX_LIST + 1];
    /* what is being unpacked */
    FILE *out;
    uint32_t in_left; /* in the zip, after what in has */
    size_t in_at, in_size;
    uint32_t bits, nbits;
    uint32_t made, size, crc;
    int bad, cant_write;
} Kit;

static int refuse(Kit *kit, const char *why) {
    return phone_say(kit->phone, 1, 0, "This isn't a console kit that can be used: %s. Nothing was changed.", why);
}

static int read_at(Kit *kit, uint32_t at, void *to, uint32_t size) {
    return at <= kit->zip_size && size <= kit->zip_size - at && fseek(kit->zip, (long)at, SEEK_SET) == 0 &&
                   fread(to, 1, size, kit->zip) == size ? 0 : -1;
}

static int read_entry(Kit *kit, const uint8_t *p, uint32_t names, uint32_t list_at) {
    static const char *const damaged = "the zip is damaged";
    uint8_t local[30], local_name[256];
    char name[256];
    const char *target;
    uint32_t flags = get16(p + 8), method = get16(p + 10), type = get16(p + 40) >> 12, at = get32(p + 42), i;
    Entry *e = &kit->files[kit->count];
    if (names == 0 || names >= sizeof name || port_strlen((const char *)memcpy(name, p + 46, names)) < names) {
        return refuse(kit, "a file's name makes no sense");
    }
    name[names] = 0;
    target = port_strlen(name) == names ? target_of(name) : NULL;
    if (!target) {
        return refuse(kit, "it has files that no kit has");
    }
    /* What made the zip on a Unix says what a file is. 8 is a plain one and 4 a folder. */
    if (type != 0 && type != 8 && type != 4) {
        return refuse(kit, "it has a link in it");
    }
    if (!target[0]) {
        return 0;
    }
    e->packed = get32(p + 20);
    e->size = get32(p + 24);
    e->crc = get32(p + 16);
    e->deflated = method == 8;
    if ((flags & 0x2041) || (method != 0 && method != 8) || type == 4) { /* 0x2041: encrypted */
        return refuse(kit, "it is packed in a way that isn't known here");
    }
    if (e->size == 0 || e->size > limit_of(target) || (is_save(target) && e->size != 8192) || (method == 0 && e->packed != e->size)) {
        return refuse(kit, "a file's size makes no sense");
    }
    if (read_at(kit, at, local, sizeof local) != 0 || get32(local) != 0x04034B50 || get16(local + 26) != names ||
        get16(local + 8) != method || read_at(kit, at + 30, local_name, names) != 0 || port_memcmp(local_name, name, names) != 0) {
        return refuse(kit, damaged);
    }
    e->at = at + 30 + names + get16(local + 28);
    if (e->at > list_at || e->packed > list_at - e->at) {
        return refuse(kit, damaged);
    }
    snprintf(e->name, sizeof e->name, "%.*s", NAME - 1, target); /* limit_of takes none that is longer */
    for (i = 0; i < (uint32_t)kit->count; i++) {
        if (same_letters(kit->files[i].name, e->name)) {
            return refuse(kit, "a file is in it twice");
        }
    }
    kit->count++;
    return 0;
}

static Entry *find(Kit *kit, const char *name) {
    int i;
    for (i = 0; i < kit->count; i++) {
        if (port_strcmp(kit->files[i].name, name) == 0) {
            return &kit->files[i];
        }
    }
    return NULL;
}

static int read_list(Kit *kit) {
    uint8_t end[22 + 0x400];
    uint32_t tail = kit->zip_size < sizeof end ? kit->zip_size : (uint32_t)sizeof end, count, size, at, i, n, p = 0;
    if (tail < 22 || read_at(kit, kit->zip_size - tail, end, tail) != 0) {
        return refuse(kit, "it isn't a zip");
    }
    for (i = tail - 22; get32(end + i) != 0x06054B50 || get16(end + i + 20) != tail - 22 - i; i--) {
        if (i == 0) {
            return refuse(kit, "it isn't a whole zip");
        }
    }
    count = get16(end + i + 10);
    size = get32(end + i + 12);
    at = get32(end + i + 16);
    if (get32(end + i + 4) != 0 || get16(end + i + 8) != count || count > MAX_FILES || size > MAX_LIST ||
        at > kit->zip_size - tail + i || size != kit->zip_size - tail + i - at || read_at(kit, at, kit->list, size) != 0) {
        return refuse(kit, "the zip's list of files makes no sense");
    }
    for (n = 0; n < count; n++) {
        const uint8_t *e = kit->list + p;
        uint32_t names, whole;
        if (size - p < 46 || get32(e) != 0x02014B50) {
            return refuse(kit, "the zip's list of files is damaged");
        }
        names = get16(e + 28);
        whole = 46 + names + get16(e + 30) + get16(e + 32);
        if (whole > size - p) {
            return refuse(kit, "the zip's list of files is damaged");
        }
        if (read_entry(kit, e, names, at) != 0) {
            return -1;
        }
        p += whole;
    }
    if (p != size) {
        return refuse(kit, "the zip's list of files is damaged");
    }
    if (!find(kit, PROGRAM) || !find(kit, RELOCS) || !find(kit, "build.txt")) {
        return refuse(kit, "the program, psxrel.bin or build.txt is missing");
    }
    return 0;
}

/* --- unpacking (RFC 1951) ------------------------------------------------------------------------- */

static uint32_t next_byte(Kit *kit) {
    if (kit->in_at == kit->in_size) {
        size_t n = kit->in_left < sizeof kit->in ? kit->in_left : sizeof kit->in;
        if (n == 0 || fread(kit->in, 1, n, kit->zip) != n) {
            kit->bad = 1;
            return 0;
        }
        kit->in_left -= (uint32_t)n;
        kit->in_size = n;
        kit->in_at = 0;
    }
    return kit->in[kit->in_at++];
}

static uint32_t take(Kit *kit, uint32_t n) {
    uint32_t value;
    while (kit->nbits < n) {
        kit->bits |= next_byte(kit) << kit->nbits;
        kit->nbits += 8;
    }
    value = kit->bits & ((1u << n) - 1);
    kit->bits >>= n;
    kit->nbits -= n;
    return value;
}

static void write_window(Kit *kit, uint32_t n) {
    kit->crc = crc_more(kit->crc, kit->window, n);
    if (!kit->bad && fwrite(kit->window, 1, n, kit->out) != n) {
        kit->bad = kit->cant_write = 1;
    }
    kit->phone->done += n;
    if (kit->phone->tick(kit->phone)) {
        kit->bad = 1;
    }
}

static void put(Kit *kit, uint32_t byte) {
    if (kit->made == kit->size) {
        kit->bad = 1;
    }
    if (kit->bad) {
        return;
    }
    kit->window[kit->made++ % WINDOW] = (uint8_t)byte;
    if (kit->made % WINDOW == 0) {
        write_window(kit, WINDOW);
    }
}

/* A Huffman code: how many symbols have each length, and the symbols in the order of their codes. */
typedef struct {
    uint16_t count[16], symbol[288];
} Code;

static int make_code(Code *code, const uint8_t *length, int n) {
    uint16_t at[16];
    int i, left = 1;
    for (i = 0; i < 16; i++) {
        code->count[i] = 0;
    }
    for (i = 0; i < n; i++) {
        code->count[length[i]]++;
    }
    code->count[0] = 0;
    at[1] = 0;
    for (i = 1; i < 16; i++) {
        left = left * 2 - code->count[i];
        if (left < 0) {
            return -1;
        }
        if (i < 15) {
            at[i + 1] = (uint16_t)(at[i] + code->count[i]);
        }
    }
    for (i = 0; i < n; i++) {
        if (length[i]) {
            code->symbol[at[length[i]]++] = (uint16_t)i;
        }
    }
    return 0;
}

static uint32_t read_symbol(Kit *kit, const Code *code) {
    int value = 0, first = 0, index = 0, i;
    for (i = 1; i < 16; i++) {
        value |= (int)take(kit, 1);
        if (value - first < code->count[i]) {
            return code->symbol[index + value - first];
        }
        index += code->count[i];
        first = (first + code->count[i]) * 2;
        value *= 2;
    }
    kit->bad = 1;
    return 0;
}

static void read_block(Kit *kit, const Code *letters, const Code *distances) {
    static const uint16_t length_base[29] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99,
                                             115, 131, 163, 195, 227, 258};
    static const uint8_t length_bits[29] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
    while (!kit->bad) {
        uint32_t symbol = read_symbol(kit, letters), length, distance;
        if (symbol < 256) {
            put(kit, symbol);
            continue;
        }
        if (symbol == 256) {
            return;
        }
        symbol -= 257;
        if (symbol >= 29) {
            break;
        }
        length = length_base[symbol] + take(kit, length_bits[symbol]);
        distance = read_symbol(kit, distances);
        if (distance >= 30) {
            break;
        }
        if (distance > 3) {
            uint32_t more = distance / 2 - 1;
            distance = ((2 + distance % 2) << more) + take(kit, more);
        }
        distance++;
        if (distance > kit->made) {
            break;
        }
        while (length-- && !kit->bad) {
            put(kit, kit->window[(kit->made - distance) % WINDOW]);
        }
    }
    kit->bad = 1;
}

static void read_codes(Kit *kit, Code *letters, Code *distances) {
    static const uint8_t order[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
    uint8_t length[288 + 32] = {0};
    int nletters = (int)take(kit, 5) + 257, ndistances = (int)take(kit, 5) + 1, n = (int)take(kit, 4) + 4, i;
    if (nletters > 286 || ndistances > 30) {
        kit->bad = 1;
        return;
    }
    for (i = 0; i < n; i++) {
        length[order[i]] = (uint8_t)take(kit, 3);
    }
    if (make_code(letters, length, 19) != 0) {
        kit->bad = 1;
        return;
    }
    for (i = 0; i < nletters + ndistances && !kit->bad;) {
        uint32_t symbol = read_symbol(kit, letters), again = 1, value = symbol;
        if (symbol == 16) {
            if (i == 0) {
                kit->bad = 1;
                return;
            }
            value = length[i - 1];
            again = 3 + take(kit, 2);
        } else if (symbol == 17) {
            value = 0;
            again = 3 + take(kit, 3);
        } else if (symbol == 18) {
            value = 0;
            again = 11 + take(kit, 7);
        }
        if (again > (uint32_t)(nletters + ndistances - i)) {
            kit->bad = 1;
            return;
        }
        while (again--) {
            length[i++] = (uint8_t)value;
        }
    }
    if (kit->bad || length[256] == 0 || make_code(letters, length, nletters) != 0 ||
        make_code(distances, length + nletters, ndistances) != 0) {
        kit->bad = 1;
    }
}

static void read_stored(Kit *kit, uint32_t n) {
    while (n-- && !kit->bad) {
        put(kit, next_byte(kit));
    }
}

static void inflate(Kit *kit) {
    Code letters, distances;
    int last = 0;
    while (!last && !kit->bad) {
        uint32_t kind;
        last = (int)take(kit, 1);
        kind = take(kit, 2);
        if (kind == 0) {
            uint32_t n;
            kit->bits = kit->nbits = 0;
            n = take(kit, 16);
            if (take(kit, 16) != (n ^ 0xFFFF)) {
                kit->bad = 1;
            }
            read_stored(kit, n);
        } else if (kind == 1) {
            uint8_t length[288];
            int i;
            for (i = 0; i < 288; i++) {
                length[i] = i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8;
            }
            make_code(&letters, length, 288);
            for (i = 0; i < 30; i++) {
                length[i] = 5;
            }
            make_code(&distances, length, 30);
            read_block(kit, &letters, &distances);
        } else if (kind == 2) {
            read_codes(kit, &letters, &distances);
            if (!kit->bad) {
                read_block(kit, &letters, &distances);
            }
        } else {
            kit->bad = 1;
        }
    }
}

static void part_name(char part[32], int n) {
    snprintf(part, 32, KIT_FOLDER "/%d.new", n);
}

static int stopped(Kit *kit) {
    return kit->phone->tick(kit->phone) ? phone_say(kit->phone, 1, 0, "Stopped. Nothing was changed.") : 0;
}

static int unpack(Kit *kit, int number) {
    const Entry *e = &kit->files[number];
    char part[32];
    part_name(part, number);
    kit->out = fopen(part, "wb");
    if (!kit->out) {
        return cant_write(kit->phone);
    }
    kit->in_left = e->packed;
    kit->in_at = kit->in_size = 0;
    kit->bits = kit->nbits = 0;
    kit->made = kit->crc = 0;
    kit->size = e->size;
    kit->bad = kit->cant_write = 0;
    errno = 0;
    if (fseek(kit->zip, (long)e->at, SEEK_SET) != 0) {
        kit->bad = 1;
    } else if (e->deflated) {
        inflate(kit);
    } else {
        read_stored(kit, e->size);
    }
    if (kit->made % WINDOW && !kit->bad) {
        write_window(kit, kit->made % WINDOW);
    }
    if (close_whole(kit->out) != 0) {
        kit->bad = kit->cant_write = 1;
    }
    if (kit->cant_write) {
        return cant_write(kit->phone);
    }
    if (stopped(kit)) {
        return -1;
    }
    return kit->bad || kit->made != e->size || kit->crc != e->crc ? refuse(kit, "the zip is damaged") : 0;
}

/* Read a file back from the card. The two that belong together are looked into: *id becomes psxrel.bin's link id, and
 * with that in hand *id becomes 0 when the program has the same one. */
static int read_back(Kit *kit, int number, uint32_t *id) {
    static const char *const damaged = "the program is damaged";
    const Entry *e = &kit->files[number];
    const int program = port_strcmp(e->name, PROGRAM) == 0, relocs = port_strcmp(e->name, RELOCS) == 0;
    uint32_t left = e->size, crc = 0, w[4] = {0}, wanted = *id;
    char part[32];
    FILE *f;
    part_name(part, number);
    f = fopen(part, "rb");
    while (f && left) {
        size_t n = left < WINDOW ? left : WINDOW, i;
        if (fread(kit->window, 1, n, f) != n) {
            break;
        }
        crc = crc_more(crc, kit->window, n);
        if (left == e->size && relocs) {
            *id = n >= 16 && port_memcmp(kit->window, "FF8R", 4) == 0 ? get32(kit->window + 8) : 0;
        }
        if (left == e->size && program &&
            (n < 32 || port_memcmp(kit->window, "3DSX", 4) != 0 ||
             (uint64_t)get32(kit->window + 16) + get32(kit->window + 20) + get32(kit->window + 24) >
                 (uint64_t)e->size + get32(kit->window + 28))) {
            fclose(f);
            return refuse(kit, damaged);
        }
        for (i = 0; program && i + 4 <= n; i += 4) {
            w[0] = w[1];
            w[1] = w[2];
            w[2] = w[3];
            w[3] = get32(kit->window + i);
            if (w[3] == wanted && port_memcmp(w, "ff8 link id:", 12) == 0) {
                *id = 0;
            }
        }
        left -= (uint32_t)n;
        kit->phone->done += (uint32_t)n;
        if (stopped(kit)) {
            fclose(f);
            return -1;
        }
    }
    if (f) {
        fclose(f);
    }
    if (left || crc != e->crc) {
        return phone_say(kit->phone, 1, 0, "The card gives back something else than was written to it. Nothing was changed.");
    }
    return 0;
}

/* --- putting them in place ------------------------------------------------------------------------ */

static int same_files(const char *a, const char *b) {
    int same = 0, c;
    FILE *fa = fopen(a, "rb"), *fb = fopen(b, "rb");
    if (fa && fb) {
        do {
            c = fgetc(fa);
            same = c == fgetc(fb);
        } while (same && c != EOF);
    }
    if (fa) {
        fclose(fa);
    }
    if (fb) {
        fclose(fb);
    }
    return same;
}

/* The save that was there goes to a folder of its own for this kit. */
static int keep_save(const char *name, char folder[32]) {
    char kept[NAME];
    int n;
    if (!folder[0]) {
        mkdir(KEPT, 0777);
        for (n = 1; n < 1000; n++) {
            snprintf(folder, 32, KEPT "/%03d", n);
            if (mkdir(folder, 0777) == 0) {
                break;
            }
        }
    }
    snprintf(kept, sizeof kept, "%s/%s", folder, port_strrchr(name, '/') + 1);
    return rename(name, kept);
}

/* Do what update/ready says, or what is left of it. */
static int put_in_place(void) {
    char line[NAME + 16], folder[32] = "";
    int bad = 0;
    FILE *f = fopen(READY, "r");
    if (!f) {
        return -1;
    }
    mkdir("tests", 0777);
    mkdir("bu10", 0777);
    while (!bad && fgets(line, sizeof line, f)) {
        char part[32], *name = port_strchr(line, ' ');
        size_t n = port_strlen(line);
        if (!name || line[n - 1] != '\n') {
            bad = 1;
            break;
        }
        line[n - 1] = 0;
        name++;
        if (!limit_of(name)) {
            bad = 1;
            break;
        }
        part_name(part, atoi(line));
        if (!exists(part)) {
            continue; /* done before the console went off */
        }
        if (is_save(name) && exists(name) && !same_files(name, part)) {
            bad = keep_save(name, folder) != 0;
        } else if (port_strcmp(name, PROGRAM) == 0 && exists(name)) {
            remove(OLD_PROGRAM);
            bad = rename(name, OLD_PROGRAM) != 0;
        } else {
            remove(name);
        }
        bad = bad || rename(part, name) != 0;
    }
    fclose(f);
    if (bad) {
        return -1;
    }
    remove(OLD_PROGRAM);
    return remove(READY);
}

static int write_ready(Kit *kit) {
    int i;
    FILE *f = fopen(READY ".new", "w");
    if (!f) {
        return -1;
    }
    for (i = 0; i < kit->count; i++) {
        fprintf(f, "%d %s\n", i, kit->files[i].name);
    }
    if (ferror(f) | close_whole(f)) {
        return -1;
    }
    return rename(READY ".new", READY);
}

int kit_finish(void) {
    if (!exists(READY)) {
        return 0;
    }
    return put_in_place() == 0 ? 1 : -1;
}

void kit_clean(void) {
    char part[32];
    int i;
    if (!exists(KIT_FOLDER) || exists(READY)) { /* ready is for the next start */
        return;
    }
    for (i = 0; i < MAX_FILES; i++) {
        part_name(part, i);
        remove(part);
    }
    remove(READY ".new");
    remove(KIT_ZIP);
    rmdir(KIT_FOLDER);
}

void kit_begin(void) {
    if (kit_finish() < 0) {
        remove(READY); /* it can't be done, and the kit that comes has all of it */
    }
    kit_clean();
    mkdir(KIT_FOLDER, 0777);
}

static void swap(Entry *a, Entry *b) {
    Entry e = *a;
    *a = *b;
    *b = e;
}

static int install(Kit *kit) {
    uint64_t bytes = 0, there;
    uint32_t id = 0;
    int i;
    kit->zip = fopen(KIT_ZIP, "rb");
    if (!kit->zip || fseek(kit->zip, 0, SEEK_END) != 0) {
        return phone_say(kit->phone, 1, 0, "The card can't be read.");
    }
    kit->zip_size = (uint32_t)ftell(kit->zip);
    if (read_list(kit) != 0) {
        return -1;
    }
    /* The program comes last, and what belongs to it before it. */
    swap(find(kit, PROGRAM), &kit->files[kit->count - 1]);
    swap(find(kit, RELOCS), &kit->files[kit->count - 2]);
    for (i = 0; i < kit->count; i++) {
        bytes += kit->files[i].size + 0x8000; /* what a card takes for a file */
    }
    there = room();
    if (there < bytes + MB) {
        return full(kit->phone, bytes + MB - there);
    }
    phone_say(kit->phone, 0, (uint32_t)bytes, "Unpacking the kit");
    for (i = 0; i < kit->count; i++) {
        if (unpack(kit, i) != 0) {
            return -1;
        }
    }
    phone_say(kit->phone, 0, (uint32_t)bytes, "Checking it");
    for (i = 0; i < kit->count; i++) {
        if (read_back(kit, i, &id) != 0) {
            return -1;
        }
        if (i == kit->count - 2 && id == 0) {
            return refuse(kit, "psxrel.bin is damaged");
        }
    }
    if (id != 0) {
        return refuse(kit, "its psxrel.bin is for another program, or it is older than updates from a phone");
    }
    if (write_ready(kit) != 0) {
        return cant_write(kit->phone);
    }
    phone_say(kit->phone, 0, 0, "Putting it in place");
    kit->phone->tick(kit->phone); /* too late to stop */
    if (put_in_place() != 0) {
        return phone_say(kit->phone, 1, 0, "The files are checked but can't be put in place. The next start of ff8 tries again.");
    }
    return 0;
}

int kit_install(Phone *phone) {
    Kit *kit = calloc(1, sizeof *kit);
    int result;
    if (!kit) {
        return phone_say(phone, 1, 0, "There isn't enough memory.");
    }
    kit->phone = phone;
    result = install(kit);
    if (kit->zip) {
        fclose(kit->zip);
    }
    free(kit);
    kit_clean();
    return result;
}

/* --- the logs ------------------------------------------------------------------------------------- */

#define MAX_LOGS 20 /* the last starts of the program */

typedef struct {
    char path[NAME];
    int number;
    uint32_t size, crc, at;
} Log;

struct KitLogs {
    Log logs[MAX_LOGS + 2];
    int count, step; /* step: which part of the zip comes next */
    FILE *f;
    uint32_t left;
};

/* Returns 0 when it is there and can be read to its end. */
static int measure(Log *log) {
    uint8_t *buffer = malloc(KIT_CHUNK);
    FILE *f = fopen(log->path, "rb");
    size_t n;
    int bad = !f || !buffer;
    log->size = log->crc = 0;
    while (!bad && (n = fread(buffer, 1, KIT_CHUNK, f)) > 0) {
        log->crc = crc_more(log->crc, buffer, n);
        log->size += (uint32_t)n;
    }
    if (f) {
        bad = bad || ferror(f);
        fclose(f);
    }
    free(buffer);
    return bad ? -1 : 0;
}

static void find_logs(KitLogs *logs) {
    struct dirent *e;
    DIR *dir = opendir("logs");
    while (dir && (e = readdir(dir)) != NULL) {
        size_t n = port_strlen(e->d_name);
        int number = atoi(e->d_name), at;
        if (number < 1 || n + 5 >= NAME || n < 5 || port_strcmp(e->d_name + n - 4, ".log") != 0) {
            continue;
        }
        for (at = logs->count; at > 0 && logs->logs[at - 1].number < number; at--) {
        }
        if (at == MAX_LOGS) {
            continue;
        }
        if (logs->count < MAX_LOGS) {
            logs->count++;
        }
        memmove(&logs->logs[at + 1], &logs->logs[at], (size_t)(logs->count - 1 - at) * sizeof(Log));
        logs->logs[at].number = number;
        snprintf(logs->logs[at].path, NAME, "logs/%.*s", NAME - 6, e->d_name);
    }
    if (dir) {
        closedir(dir);
    }
}

KitLogs *kit_logs_open(uint32_t *size) {
    KitLogs *logs = calloc(1, sizeof *logs);
    uint32_t at = 0, list = 22;
    int i, n = 0;
    *size = 0;
    if (!logs) {
        return NULL;
    }
    find_logs(logs);
    snprintf(logs->logs[logs->count++].path, NAME, "ff8.log");
    snprintf(logs->logs[logs->count++].path, NAME, "build.txt");
    for (i = 0; i < logs->count; i++) {
        Log *log = &logs->logs[n];
        uint32_t names;
        *log = logs->logs[i];
        if (measure(log) != 0 || log->size > 256 * MB || at > 256 * MB) {
            continue;
        }
        names = (uint32_t)port_strlen(log->path);
        log->at = at;
        at += 30 + names + log->size;
        list += 46 + names;
        n++;
    }
    logs->count = n;
    if (n == 0) {
        free(logs);
        return NULL;
    }
    *size = at + list;
    return logs;
}

static uint8_t *set16(uint8_t *p, uint32_t value) {
    *p++ = (uint8_t)value;
    *p++ = (uint8_t)(value >> 8);
    return p;
}

static uint8_t *set32(uint8_t *p, uint32_t value) {
    return set16(set16(p, value & 0xFFFF), value >> 16);
}

/* What the two headers of a file in a zip share: version 1.0, stored, 1 January 1980. */
static uint8_t *set_log(uint8_t *p, const Log *log) {
    const uint32_t names = (uint32_t)port_strlen(log->path);
    p = set16(p, 10);
    p = set32(p, 0);
    p = set32(p, 0x00210000);
    p = set32(p, log->crc);
    p = set32(p, log->size);
    p = set32(p, log->size);
    p = set16(p, names);
    return set16(p, 0);
}

static uint8_t *set_name(uint8_t *p, const Log *log) {
    const char *c;
    for (c = log->path; *c; c++) {
        *p++ = (uint8_t)*c;
    }
    return p;
}

int kit_logs_read(KitLogs *logs, void *buffer) {
    uint8_t *p = buffer;
    int i;
    if (logs->f) {
        size_t n = logs->left < KIT_CHUNK ? logs->left : KIT_CHUNK;
        if (n > 0) {
            logs->left -= (uint32_t)n;
            return fread(buffer, 1, n, logs->f) == n ? (int)n : -1;
        }
        fclose(logs->f);
        logs->f = NULL;
    }
    if (logs->step < logs->count) {
        const Log *log = &logs->logs[logs->step++];
        logs->f = fopen(log->path, "rb");
        logs->left = log->size;
        p = set32(p, 0x04034B50);
        p = set_name(set_log(p, log), log);
        return logs->f ? (int)(p - (uint8_t *)buffer) : -1;
    }
    if (logs->step == logs->count) {
        const Log *last = &logs->logs[logs->count - 1];
        const uint32_t at = last->at + 30 + (uint32_t)port_strlen(last->path) + last->size;
        uint32_t size;
        for (i = 0; i < logs->count; i++) {
            const Log *log = &logs->logs[i];
            p = set32(p, 0x02014B50);
            p = set16(p, 20);
            p = set_log(p, log);
            p = set32(p, 0); /* no comment, disk 0 */
            p = set16(p, 0);
            p = set32(p, 0);
            p = set32(p, log->at);
            p = set_name(p, log);
        }
        size = (uint32_t)(p - (uint8_t *)buffer);
        p = set32(p, 0x06054B50);
        p = set32(p, 0);
        p = set16(p, (uint32_t)logs->count);
        p = set16(p, (uint32_t)logs->count);
        p = set32(p, size);
        p = set32(p, at);
        p = set16(p, 0);
        logs->step++;
        return (int)(p - (uint8_t *)buffer);
    }
    return 0;
}

void kit_logs_close(KitLogs *logs) {
    if (logs->f) {
        fclose(logs->f);
    }
    free(logs);
}
