/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * A net under faults that lose every other picture of a room (port/README.md, "Black pictures in a room"). That flashes 15 times a second. The
 * one that a console showed on 2 January 2027 is mended in PSY-Z. This is for any other.
 *
 * A room draws two pictures in turn, each at its own place in the video memory. This looks at what the upper screen got at each
 * vblank. When one of the two places is black and the other isn't, for LONG_ENOUGH pictures in turn, it writes to the log where the picture was lost, and
 * the upper screen keeps the good one in place of each black one. The black ones are still drawn, unseen, to find out when they are
 * whole again.
 *
 * It is only for rooms, without films and the title. Battles have flashes of their own.
 */
#include <stdio.h>

#include <libetc.h>

#include "runtime.h"

#define BLACK 7       /* of 255: no place of the picture is brighter */
#define LIT 32        /* some place of a good one is at least so bright: the last steps of a fade aren't a fault */
#define LONG_ENOUGH 6 /* pictures, a fifth of a second */
#define WHOLE 4       /* black ones in turn that aren't black any more */
#define GONE 3        /* good ones in turn that are black too */
#define TITLE_ROOM 75 /* and Game Over */
#define LOSE_FROM 200 /* lose= in a fixture: from this picture of a room to that one */
#define LOSE_TO 500

int port_black_counts; /* the host's --black-check: look everywhere and say what this would do */

static const char *const events[PORT_BLACK_EVENTS] = {"sleep", "HOME", "wide switched", "smooth picture"};
static struct {
    int there;
    unsigned int vblank;
} last_event[PORT_BLACK_EVENTS];

static int room, pictures;
static PortUpper last, before; /* the last picture, and the last one from the other place */
static int there;              /* how many of the two are known */
static int run;                /* pictures in turn that were black, good, black and so on */
static int holds;              /* the black ones aren't shown */
static int bad_x, bad_y, whole, gone;
static unsigned int since, hidden;
static struct {
    uint64_t sum;
    uint64_t worst;
    unsigned int count;
} looks;

void port_black_event(int which) {
    last_event[which].there = 1;
    last_event[which].vblank = (unsigned int)VSync(-1);
}

void port_black_room(int now) {
    room = now;
    pictures++;
    if (port_scenario.lose > 0) {
        plat_upper_lose(pictures >= LOSE_FROM && pictures < LOSE_TO ? port_scenario.lose : 0);
    }
}

static int is_black(const PortUpper *p) {
    return p->most <= BLACK;
}

static int is_lit(const PortUpper *p) {
    return p->most >= LIT;
}

static void describe(const char *name, const PortUpper *p) {
    port_log("black pictures: %s at %d, %d: brightest %d, mean %d, sides %d, %d vertices, %d draws, %d flushes, commands %d%%, framebuffer %p\n", name,
             p->x, p->y, p->most, p->mean, p->sides, p->vertices, p->calls, p->flushes, p->commands, p->pixels);
}

static void begins(void) {
    const PortUpper *black = is_black(&last) ? &last : &before, *good = black == &last ? &before : &last;
    const int in_memory = plat_upper_memory_black();
    const unsigned int now = (unsigned int)VSync(-1);
    int i;
    holds = 1;
    bad_x = black->x;
    bad_y = black->y;
    whole = gone = 0;
    hidden = 0;
    since = now;
    port_log("black pictures: every other one in room %d at vblank %u, %d pictures after a mode began. The video memory %s\n", room, now, pictures,
             in_memory < 0   ? "can't tell"
             : in_memory > 0 ? "is black there too: it was lost while it was drawn"
                             : "has the picture: it was lost on the way to the screen");
    describe("the black one", black);
    describe("the good one", good);
    for (i = 0; i < PORT_BLACK_EVENTS; i++) {
        if (last_event[i].there) {
            port_log("black pictures: the last %s was %u vblanks before\n", events[i], now - last_event[i].vblank);
        }
    }
}

static void ends(const char *why) {
    port_log("black pictures: over after %u vblanks, %u weren't shown: %s. A look takes %u us, %u at most\n", (unsigned int)VSync(-1) - since, hidden, why,
             looks.count ? plat_ms(looks.sum * 1000 / looks.count) : 0, plat_ms(looks.worst * 1000));
    holds = run = there = 0;
}

/* While the black ones aren't shown. */
static void follow(const PortUpper *now) {
    if (now->x == bad_x && now->y == bad_y) {
        whole = is_black(now) ? 0 : whole + 1;
        hidden += now->hidden != 0;
        if (whole == WHOLE) {
            ends("they are whole again");
        }
    } else {
        gone = is_black(now) ? gone + 1 : 0;
        if (gone == GONE) {
            ends("the others are black too");
        }
    }
}

static void look_for(const PortUpper *now) {
    if (there && now->x == last.x && now->y == last.y) {
        run = is_black(now) == is_black(&last) ? run : 0; /* the same picture for another vblank */
    } else {
        const int in_turn = there == 2 && ((is_black(now) && is_lit(&last)) || (is_lit(now) && is_black(&last))) && is_black(now) == is_black(&before) && now->x == before.x && now->y == before.y;
        run = in_turn ? run + 1 : 0;
        before = last;
        there += there < 2;
    }
    last = *now;
}

static int watches(void) {
    const PsxOverlay *mode = psx_overlay_by_id(psx_ovl_resident[0]);
    const int field = mode && port_strcmp(mode->path, "bin/field/field.ovl") == 0;
    if (!field) {
        pictures = 0;
    }
    return field && room != TITLE_ROOM && !port_sides_film_plays();
}

void port_black_vsync(void) {
    const int can = watches();
    PortUpper now;
    uint64_t began;
    int seen;
    if (!can && !port_black_counts) {
        if (holds) {
            ends("the room is over");
        }
        run = there = 0;
        return;
    }
    began = plat_ticks();
    seen = plat_upper_seen(&now) == 0;
    began = plat_ticks() - began;
    looks.sum += began;
    looks.worst = began > looks.worst ? began : looks.worst;
    looks.count++;
    if (seen && holds) {
        follow(&now);
    } else if (seen) {
        look_for(&now);
    }
    if (!holds && run >= LONG_ENOUGH) {
        const PortUpper *black = is_black(&last) ? &last : &before;
        if (port_black_counts) {
            port_log("black pictures: would act at vblank %u, in %s\n", port_script_vblank(), can ? "a room" : "what it leaves alone");
            run = 0;
        } else if (now.next_x == black->x && now.next_y == black->y) { /* the video memory can only be asked about the next one */
            begins();
        }
    }
    if (holds && now.next_x == bad_x && now.next_y == bad_y) {
        plat_upper_hide();
    }
}
