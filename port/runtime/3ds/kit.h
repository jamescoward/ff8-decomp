/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Putting a console kit (port/tools/console_kit.py) in place from its zip on the card, and packing the logs (kit.c);
 * and the web server that a phone talks to (phone.c). Neither calls the 3DS's system, so that
 * port/tools/phone_check.py can test them on a computer.
 */
#ifndef PORT_3DS_KIT_H
#define PORT_3DS_KIT_H

#include <stddef.h>
#include <stdint.h>

#define KIT_FOLDER "update" /* everything is written there first */
#define KIT_ZIP KIT_FOLDER "/kit.zip"
#define KIT_MAX (64u << 20) /* a kit is some 8 MB */
#define KIT_CHUNK 0x8000

/* What is going on, for both screens. */
typedef struct Phone {
    char code[5];  /* that the page has to give */
    int tries;     /* wrong ones left */
    int restarts;  /* the console can start the new program by itself */
    int installed; /* the new program is in place */
    int patience;  /* stop after so many seconds without a phone. 0: never */
    int sent;      /* the logs have been sent, or a kit has come: PHONE_AFTERWARDS is enough from then on */
    int idle;      /* it has stopped because of that */
    int bad;       /* text says what went wrong */
    char text[240];
    uint32_t done, total; /* of what text says, in bytes; no total: nothing to count */
    /* Called many times a second, to draw this and look at the buttons. What isn't 0 stops everything. */
    int (*tick)(struct Phone *phone);
} Phone;

/* Set text and what goes with it. Returns -1 when bad. */
int phone_say(Phone *phone, int bad, uint32_t total, const char *fmt, ...) __attribute__((format(printf, 4, 5)));

#define PHONE_AFTERWARDS 60 /* seconds */

/* Serve the page on that socket, which listens and doesn't block, until tick stops it, a kit is in place or no phone has
 * asked for anything for phone->patience seconds. That is never in the middle of an answer or a kit. */
void phone_serve(Phone *phone, int listener);

/* Whether a file of size bytes and what comes out of it has room on the card. Says so when not, and returns -1. */
int kit_room(Phone *phone, uint32_t size);
/* Before KIT_ZIP is written: empty KIT_FOLDER. */
void kit_begin(void);
/* Check KIT_ZIP and put its files in place. Returns 0, or -1 with text saying why nothing was changed. */
int kit_install(Phone *phone);
/* At the program's start: put the rest in place when the console went off in the middle of that. Returns 1 when
 * it did, 0 when there was nothing to do, and -1 when it can't. */
int kit_finish(void);
/* Remove what an unfinished try left in KIT_FOLDER. */
void kit_clean(void);

/* The last logs as a zip: its size, or 0 when there are none. */
typedef struct KitLogs KitLogs;
KitLogs *kit_logs_open(uint32_t *size);
/* The next bytes of it, at most KIT_CHUNK. Returns 0 at the end and -1 when a log can't be read. */
int kit_logs_read(KitLogs *logs, void *buffer);
void kit_logs_close(KitLogs *logs);

#endif
