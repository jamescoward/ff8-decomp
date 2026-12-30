/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * "Update from a phone" in the start menu: the console shows an address, as text and as a QR code, and a code of four
 * digits. A phone on the same network opens it in its browser, sends a console kit, and gets the logs (phone.c, kit.c).
 * The network is on only while this screen is there, and goes off when no phone has asked for anything for a while. With it on the
 * console can't sleep, and one that is put away with this screen open would run until its battery is flat.
 */
#include <3ds.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "../runtime.h"
#include "ctr.h"
#include "kit.h"

#define PORT 5080
#define PATIENCE 240 /* seconds without a phone, or without a network */

/* --- the QR code ---------------------------------------------------------------------------------- */

/* The smallest kind that an address fits in: version 2 with error correction L holds 32 bytes (ISO/IEC 18004). */
#define QR_SIZE 25
#define QR_DATA 34
#define QR_CHECK 10
#define QR_PIXELS 4
#define QR_QUIET 4 /* modules of white around it */

static u8 times(u8 a, u8 b) {
    int product = 0;
    for (; b; b >>= 1, a = (u8)(a << 1 ^ (a & 0x80 ? 0x1D : 0))) {
        product ^= b & 1 ? a : 0;
    }
    return (u8)product;
}

static void qr_words(const char *text, u8 words[QR_DATA + QR_CHECK]) {
    u8 divisor[QR_CHECK] = {0}, root = 1;
    const int n = (int)strlen(text);
    int i, j;
    memset(words, 0, QR_DATA + QR_CHECK);
    /* 4 bits that say bytes, 8 with how many, the bytes, 4 of end, and then these two in turn. */
    words[0] = (u8)(0x40 | n >> 4);
    words[1] = (u8)(n << 4);
    for (i = 0; i < n; i++) {
        words[i + 1] |= (u8)(text[i] >> 4);
        words[i + 2] = (u8)(text[i] << 4);
    }
    for (i = n + 2; i < QR_DATA; i++) {
        words[i] = (i - n) % 2 ? 0x11 : 0xEC;
    }
    divisor[QR_CHECK - 1] = 1;
    for (i = 0; i < QR_CHECK; i++, root = times(root, 2)) {
        for (j = 0; j < QR_CHECK; j++) {
            divisor[j] = (u8)(times(divisor[j], root) ^ (j + 1 < QR_CHECK ? divisor[j + 1] : 0));
        }
    }
    for (i = 0; i < QR_DATA; i++) {
        const u8 factor = words[i] ^ words[QR_DATA];
        memmove(&words[QR_DATA], &words[QR_DATA + 1], QR_CHECK - 1);
        words[QR_DATA + QR_CHECK - 1] = 0;
        for (j = 0; j < QR_CHECK; j++) {
            words[QR_DATA + j] ^= times(divisor[j], factor);
        }
    }
}

/* 0: free, 2: white and 3: black, both of the pattern. The letters become 0 or 1. */
static void qr_square(u8 qr[QR_SIZE][QR_SIZE], int cx, int cy, int size) {
    int x, y;
    for (y = cy - size; y <= cy + size; y++) {
        for (x = cx - size; x <= cx + size; x++) {
            int far = abs(x - cx) > abs(y - cy) ? abs(x - cx) : abs(y - cy);
            if (x >= 0 && y >= 0 && x < QR_SIZE && y < QR_SIZE) {
                qr[y][x] = far == size - (size == 4) || far <= (size == 4 ? 1 : 0) ? 3 : 2;
            }
        }
    }
}

static void qr_make(const char *text, u8 qr[QR_SIZE][QR_SIZE]) {
    static const u16 format = 0x77C4; /* correction L, mask 0 */
    u8 words[QR_DATA + QR_CHECK];
    int i, x, y, bit = 0, up = 1;
    memset(qr, 0, QR_SIZE * QR_SIZE);
    for (i = 8; i < QR_SIZE - 8; i++) {
        qr[6][i] = qr[i][6] = i % 2 ? 2 : 3;
    }
    qr_square(qr, 3, 3, 4);
    qr_square(qr, QR_SIZE - 4, 3, 4);
    qr_square(qr, 3, QR_SIZE - 4, 4);
    qr_square(qr, 18, 18, 2);
    for (i = 0; i < 15; i++) { /* the format twice, from its lowest bit on */
        const u8 colour = format >> i & 1 ? 3 : 2;
        qr[i < 6 ? i : i < 8 ? i + 1 : QR_SIZE - 15 + i][8] = colour;
        qr[8][i < 8 ? QR_SIZE - 1 - i : i == 8 ? 7 : 14 - i] = colour;
    }
    qr[QR_SIZE - 8][8] = 3;
    qr_words(text, words);
    for (x = QR_SIZE - 1; x > 0; x -= 2, up = !up) {
        x -= x == 6;
        for (i = 0; i < QR_SIZE; i++) {
            int side;
            y = up ? QR_SIZE - 1 - i : i;
            for (side = 0; side < 2; side++) {
                if (qr[y][x - side] == 0) {
                    const int set = bit < 8 * (QR_DATA + QR_CHECK) && (words[bit / 8] >> (7 - bit % 8) & 1);
                    qr[y][x - side] = (u8)(set ^ ((x - side + y) % 2 == 0));
                    bit++;
                }
            }
        }
    }
}

/* On the lower screen, whose picture is in columns from the bottom up. */
static void draw_qr(const char *text, int left, int top) {
    static const int size = (QR_SIZE + 2 * QR_QUIET) * QR_PIXELS;
    u8 qr[QR_SIZE][QR_SIZE];
    u16 *to = (u16 *)gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);
    int x, y;
    qr_make(text, qr);
    for (x = 0; x < size; x++) {
        for (y = 0; y < size; y++) {
            const int column = x / QR_PIXELS - QR_QUIET, row = y / QR_PIXELS - QR_QUIET;
            const int black = column >= 0 && row >= 0 && column < QR_SIZE && row < QR_SIZE && (qr[row][column] & 1);
            to[(left + x) * 240 + 239 - top - y] = black ? 0 : 0xFFFF;
        }
    }
    gfxFlushBuffers();
}

/* --- the screen ----------------------------------------------------------------------------------- */

#define SIDE 18 /* the column beside the QR code */
#define SIDE_WIDTH 22

static int left_screen; /* B, or the system ends the program */
static int ending;
static char shown[sizeof((Phone *)0)->text]; /* beside the QR code */

/* Text in the space beside the QR code, a line at a time, and blank lines to the foot. */
static void write_side(int row, const char *colour, const char *text) {
    while (row <= 28) {
        size_t n = strlen(text);
        if (n > SIDE_WIDTH) {
            for (n = SIDE_WIDTH; n > 0 && text[n] != ' '; n--) {
            }
            n = n ? n : SIDE_WIDTH;
        }
        printf("\x1b[%d;%dH%s%-*.*s\x1b[0m", row++, SIDE, colour, SIDE_WIDTH, (int)n, text);
        text += n;
        text += *text == ' ';
    }
}

static int on_tick(Phone *phone) {
    static u32 shown_part;
    static u64 last;
    const u64 now = osGetTime();
    if (now - last >= 16 && !left_screen) {
        const u32 part = phone->total ? (u32)((u64)phone->done * 100 / phone->total) : 101;
        last = now;
        if (!aptMainLoop()) {
            left_screen = ending = 1;
        }
        hidScanInput();
        if (hidKeysDown() & KEY_B) {
            left_screen = 1;
        }
        if (strcmp(shown, phone->text) != 0) {
            snprintf(shown, sizeof shown, "%s", phone->text);
            write_side(20, phone->bad ? "\x1b[31;1m" : "\x1b[32;1m", shown);
            shown_part = 102;
        }
        if (part != shown_part) {
            shown_part = part;
            if (part <= 100) {
                printf("\x1b[24;%dH%3lu%% of %lu.%lu MB  ", SIDE, (unsigned long)part, (unsigned long)(phone->total >> 20),
                       (unsigned long)((phone->total >> 10) % 1024 * 10 / 1024));
            }
        }
        gfxFlushBuffers();
    }
    return left_screen;
}

/* The console's address on its network, or 0 when B was pressed first or it took too long (*idle). */
static u32 wait_for_address(int *idle) {
    int frames, seconds = 16; /* a person waits: ask for the access point after 4 */
    const u64 start = osGetTime();
    for (frames = 0;; frames++) {
        if (!aptMainLoop()) {
            ending = 1;
            return 0;
        }
        hidScanInput();
        if (hidKeysDown() & KEY_B) {
            return 0;
        }
        if (osGetTime() - start > PATIENCE * 1000) {
            *idle = 1;
            return 0;
        }
        if (frames % 60 == 0) {
            if (ctr_join_wifi(seconds++) && ctr_network_on()) {
                const u32 address = (u32)gethostid();
                if (address != 0 && address != 0xFFFFFFFF && (address & 0xFF) != 127) {
                    return address;
                }
                ctr_network_off(); /* and once more, for the address that comes after the network */
            }
            if (frames == 180) {
                printf("\x1b[5;1HThe console isn't on Wi-Fi yet. Is it\non in the HOME Menu's settings?\n");
            }
        }
        gspWaitForVBlank();
    }
}

static int start_listening(u32 address) {
    struct sockaddr_in at = {0};
    int fd = socket(AF_INET, SOCK_STREAM, 0), on = 1;
    at.sin_family = AF_INET;
    at.sin_port = htons(PORT);
    at.sin_addr.s_addr = address;
    if (fd < 0) {
        return -1;
    }
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof on);
    fcntl(fd, F_SETFL, fcntl(fd, F_GETFL, 0) | O_NONBLOCK);
    if (bind(fd, (struct sockaddr *)&at, sizeof at) != 0 || listen(fd, 5) != 0) {
        close(fd);
        return -1;
    }
    return fd;
}

/* The network off, and sleep allowed again: libctru then lets the console sleep at once if the lid is shut already. */
static void let_it_sleep(void) {
    ctr_network_off();
    aptSetSleepAllowed(true);
}

/* The console may sleep meanwhile. Returns the key, or 0 when the system ends the program. */
static u32 wait_for_key(void) {
    let_it_sleep();
    while (aptMainLoop()) {
        hidScanInput();
        if (hidKeysDown() & (KEY_A | KEY_B | KEY_START)) {
            return hidKeysDown();
        }
        gspWaitForVBlank();
    }
    ending = 1;
    return 0;
}

/* The new program is the ff8.3dsx in the data folder, whatever this one was started as. */
static int start_new(void) {
    char path[256];
    if (!ctr_can_relaunch() || !getcwd(path, sizeof path - 16) || strncmp(path, "sdmc:/", 6) != 0) {
        return 0;
    }
    strcat(path, path[strlen(path) - 1] == '/' ? "ff8.3dsx" : "/ff8.3dsx");
    return ctr_start_next(path + 5);
}

/* Returns whether it ended because no phone asked for anything. */
static int serve(u32 address, const char *code) {
    Phone phone = {0};
    char url[40];
    int listener;
    snprintf(url, sizeof url, "http://%s:%d", inet_ntoa((struct in_addr){address}), PORT);
    snprintf(phone.code, sizeof phone.code, "%s", code);
    phone.tries = 5;
    phone.patience = PATIENCE;
    phone.restarts = ctr_can_relaunch();
    phone.tick = on_tick;
    shown[0] = 0;
    phone_say(&phone, 0, 0, "Waiting for the phone.");
    printf("\x1b[2J\x1b[1;1H\x1b[33mUpdate from a phone\x1b[0m           B: leave\n\n"
           "1. Put the phone on the same Wi-Fi as\n   this console.\n"
           "2. Point its camera at the picture, or\n   type this into its browser:\n\n"
           "   \x1b[36m%s\x1b[0m\n\n"
           "3. Type this code on the page there.",
           url);
    printf("\x1b[14;%dHThe code:\x1b[16;%dH\x1b[33m%c %c %c %c\x1b[0m", SIDE, SIDE, phone.code[0], phone.code[1], phone.code[2],
           phone.code[3]);
    draw_qr(url, 0, 240 - (QR_SIZE + 2 * QR_QUIET) * QR_PIXELS);
    listener = start_listening(address);
    if (listener < 0) {
        write_side(20, "\x1b[31;1m", "The network can't be used. Press A, and try again.");
        wait_for_key();
        return 0;
    }
    phone_serve(&phone, listener);
    close(listener);
    if (phone.installed) {
        /* This program's psxrel.bin is gone, so it ends in any case. */
        if (!start_new()) {
            write_side(20, "\x1b[32;1m", "The new build is in place. Press A to close ff8, then start it again.");
            wait_for_key();
        }
        ctr_network_off();
        exit(0);
    }
    return phone.idle;
}

/* Returns whether to go on, with A. */
static int rest(void) {
    printf("\x1b[2J\x1b[1;1H\x1b[33mUpdate from a phone\x1b[0m           B: leave\n\n"
           "Wi-Fi is off again, to save the battery:\nno phone has asked for anything for a\nwhile. You can shut the lid.\n\n"
           "\x1b[33mA: Wi-Fi on, with the same code\x1b[0m\n");
    gfxFlushBuffers();
    return (wait_for_key() & KEY_A) != 0;
}

void ctr_update(void) {
    char code[5];
    int idle;
    /* The clock counts 268 million a second, and a person has pressed a button. */
    snprintf(code, sizeof code, "%04u", (unsigned int)(svcGetSystemTick() % 10000));
    do {
        u32 address;
        aptSetSleepAllowed(false); /* Wi-Fi goes off with the lid closed */
        left_screen = idle = 0;
        printf("\x1b[2J\x1b[1;1H\x1b[33mUpdate from a phone\x1b[0m           B: leave\n\nLooking for the network");
        address = wait_for_address(&idle);
        if (address) {
            idle = serve(address, code);
        }
        let_it_sleep();
        kit_clean();
    } while (idle && rest());
    if (ending) {
        exit(0);
    }
}

void ctr_update_finish(void) {
    int done = kit_finish();
    if (done > 0 && start_new()) {
        exit(0);
    }
    if (done != 0) {
        printf(done > 0 ? "\x1b[2JThe new build is in place now. Press A to\nclose ff8, then start it again.\n"
                        : "\x1b[2JAn update from a phone couldn't be put in\nplace. Send it again. A: go on\n");
        wait_for_key();
        if (done > 0) {
            exit(0);
        }
    }
}
