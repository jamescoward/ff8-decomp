/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Three times the speed (port/README.md, "Three times the speed").
 *
 * The game does just what it always does, step for step, and counts its vblanks as before. But only each third of those is waited for
 * (port_speed_waits), and only each third of its pictures is drawn, since nobody would see the others (port_speed_draws). The sound
 * driver has a clock of its own, so music keeps its pace.
 *
 * It is on and off by a tap on the lower screen. The game keeps its own pace all the same where speed would spoil something: the parts of the
 * game say so themselves.
 */
#include <libetc.h>
#include <libgpu.h>

#include "runtime.h"

static int on;
static int slow = 1;      /* the game is where it keeps its own pace */
static int plays;         /* there is a room, the world map or a battle, and no film */
static int owed;          /* vblanks of the game's that haven't been waited for, less than PORT_SPEED */
static int controlled;    /* pictures of the room in which the player can't walk, in a row */
static int speech;        /* vblanks until a monster's words are given up, which haven't shown yet, or -1 while they show */

int port_speed_button(void) {
    return !port_touch_on || !port_extras_speed() || !plays ? PORT_SPEED_NO_BUTTON : on ? PORT_SPEED_FAST : PORT_SPEED_NORMAL;
}

int port_speed_fast(void) {
    return on && !slow;
}

void port_speed_tap(void) {
    on = !on;
    owed = 0;
    port_log("speed: %s\n", on ? "three times" : "normal");
}

void port_speed_off(void) {
    if (on) {
        port_speed_tap();
    }
}

static void keep_pace(int own) {
    if (slow != own && on) {
        port_log("speed: the game %s\n", own ? "keeps its own pace here" : "may go fast again");
    }
    slow = own;
}

int port_speed_waits(int vblanks) {
    int waits;
    if (!port_speed_fast()) {
        owed = 0;
        return vblanks;
    }
    owed += vblanks;
    waits = owed / PORT_SPEED;
    owed %= PORT_SPEED;
    return waits;
}

/* In a scripted run a held button repeats with the game's steps, so that the run is the same at either speed. */
int port_speed_third(void) {
    return !port_speed_fast() || owed == 0 || port_script_repeats();
}

/* --- where it goes fast ---------------------------------------------------------------------------- */

/* A door often takes the player's control for a moment before the next room is there, and a room gives it a few pictures after it has
 * begun. A scene takes longer. */
#define SCENE 12

void port_speed_room(int walks, int no_room, int own_pace) {
    controlled = walks ? 0 : controlled + 1;
    plays = !no_room && (walks || plays);
    keep_pace(no_room || own_pace || controlled > SCENE);
}

void port_speed_world(int own_pace) {
    plays = 1;
    keep_pace(own_pace);
}

void port_speed_menu(void) {
    plays = 0;
    keep_pace(1);
}

#define SPEECH 300 /* five seconds */

void port_speed_speech(void) {
    speech = SPEECH;
}

void port_speed_battle(int own_pace, int window) {
    plays = 1;
    if (window && speech) {
        speech = -1;
    } else if (speech) {
        speech = speech < 0 ? 0 : speech - 1;
    }
    keep_pace(own_pace || speech);
}

/* --- the pictures ---------------------------------------------------------------------------------- */

/* The game draws in two places in turn, and shows the one while it draws in the other. What it hasn't drawn isn't shown: then the last
 * picture stays. */
static struct Place {
    int there, skipped;
    RECT at;
} places[2];
static int step, drew = 1, held;
static const DISPENV *wanted; /* what the game believes is on the screen while it isn't */
static RECT shown;
#define TOLD_EVERY 300
static struct {
    unsigned int pictures, drawn;
} told;

/* The copies to somewhere else in the last list that was drawn: from where, to where and how large. Some effects keep a ghost of
 * the last picture with one in every list. The same one again can wait for the next list that is drawn. */
#define COPIES 8
static uint32_t copies[COPIES][3];
static int ncopies;

static struct Place *place(int x, int y) {
    int i;
    for (i = 0; i < 2; i++) {
        if (places[i].there && places[i].at.x == x && places[i].at.y == y) {
            return &places[i];
        }
    }
    return NULL;
}

void port_speed_pictures_begin(void) {
    places[0].there = places[1].there = 0;
    step = held = ncopies = 0;
    drew = 1;
    wanted = NULL;
    controlled = speech = 0;
}

static int is_picture(int x, int y) {
    int i;
    for (i = 0; i < 2; i++) {
        const RECT *r = &places[i].at;
        if (places[i].there && x >= r->x && x < r->x + r->w && y >= r->y && y < r->y + r->h) {
            return 1;
        }
    }
    return 0;
}

#define END 0xFFFFFF

static int is_copied_each_time(const uint32_t *copy) {
    int i;
    for (i = 0; i < ncopies && port_memcmp(copies[i], copy, sizeof copies[i]) != 0; i++) {
    }
    return i < ncopies;
}

/* Whether a list changes something in the video memory that is there for longer than its picture. */
static int lasts(const void *list) {
    const uint32_t *packet = list;
    uint32_t found[COPIES][3];
    int steps, nfound = 0, once = 0;
    for (steps = 0; steps < 0x10000; steps++) {
        const int count = (int)(packet[0] >> 24);
        int i = 1;
        while (i <= count) {
            const uint32_t code = packet[i] >> 24;
            if (code == 0x02) { /* a fill */
                if (i + 2 > count || !is_picture((int)(packet[i + 1] & 0x3FF), (int)(packet[i + 1] >> 16 & 0x1FF))) {
                    return 1;
                }
                i += 3;
            } else if (code >= 0x80 && code < 0xA0) { /* a copy */
                if (i + 3 > count) {
                    return 1;
                }
                if (!is_picture((int)(packet[i + 2] & 0x3FF), (int)(packet[i + 2] >> 16 & 0x1FF))) {
                    if (nfound == COPIES) {
                        return 1;
                    }
                    once |= !is_copied_each_time(&packet[i + 1]);
                    port_copy(found[nfound++], &packet[i + 1], sizeof found[0]);
                }
                i += 4;
            } else if (code >= 0xA0 && code < 0xE0) {
                return 1;
            } else if (code == 0xE3) { /* a drawing area */
                if (!is_picture((int)(packet[i] & 0x3FF), (int)(packet[i] >> 10 & 0x1FF))) {
                    return 1;
                }
                i++;
            } else if (code < 0x20 || code >= 0xE0) {
                i++;
            } else {
                break; /* a polygon, a line or a sprite, the last in its packet */
            }
        }
        if ((packet[0] & END) == END) {
            if (once) { /* so this one is drawn */
                port_copy(copies, found, sizeof found);
                ncopies = nfound;
            }
            return once;
        }
        packet = (const uint32_t *)(psx_ram + (packet[0] & (PSX_RAM_SIZE - 1)));
    }
    return 1;
}

int port_speed_draws(const short *clip, const void *list) {
    struct Place *p = place(clip[0], clip[1]);
    if (!p) {
        p = &places[places[0].there && !places[1].there];
        if (p->there) { /* neither is one of the two any more */
            places[0].there = places[1].there = 0;
            p = &places[0];
        }
    }
    p->there = 1;
    p->at = *(const RECT *)clip;
    step++;
    drew = !port_speed_fast() || step >= PORT_SPEED || !places[0].there || !places[1].there || (list && lasts(list));
    step = drew ? 0 : step;
    if (port_speed_fast()) {
        told.pictures++;
        told.drawn += (unsigned int)drew;
        if (told.pictures == TOLD_EVERY) {
            port_log("speed: %u of %u pictures drawn\n", told.drawn, told.pictures);
            told.pictures = told.drawn = 0;
        }
    }
    p->skipped = !drew;
    return drew;
}

int port_speed_drew(void) {
    return drew;
}

int port_speed_shows(const void *env) {
    const DISPENV *disp = env;
    const struct Place *p = place(disp->disp.x, disp->disp.y);
    held = p && p->skipped;
    if (held) {
        wanted = disp;
    } else if (p) {
        shown = p->at;
    }
    return !held;
}

int port_speed_held(void) {
    return held;
}

void port_speed_settle(void) {
    int i;
    if (!places[0].there || !places[1].there || (!places[0].skipped && !places[1].skipped)) {
        return;
    }
    i = places[0].at.x == shown.x && places[0].at.y == shown.y;
    DrawSync(0);
    MoveImage(&shown, places[i].at.x, places[i].at.y);
    DrawSync(0);
    places[0].skipped = places[1].skipped = 0;
    if (held && wanted) {
        PutDispEnv((DISPENV *)wanted);
    }
    held = step = 0;
}
