/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Soft sides (port/README.md, "Soft sides"): when the black around the picture on the upper screen is filled with its own edges,
 * mirrored and blurred. The platform draws them (Psyz_3dsSetSides), and this says how bright they are at each vblank.
 *
 * They are there with a room, the world map, a battle and a game of cards. Menus, titles and films are as without them. How much is
 * left to fill is plat_upper_area's to say: a picture over the whole screen has none, and nothing here needs to know of it.
 */
#include "runtime.h"

int port_sides_on;

#define INNER 210 /* of 255, beside the picture */
#define OUTER 150 /* at the edges of the screen */
#define STEPS 12  /* vblanks from none to all, when a film goes on in the room */
#define CUT 30    /* so many vblanks after another room has begun the sides follow at once */
#define MENU_W 384 /* on the upper screen. Triple Triad is as wide */
#define TOLD_EVERY 600 /* vblanks: 10 seconds */

/* A frame of a film has these bits (MOVIE_FRAME_* in src/movie/movie.c). */
#define FILM_24BIT 0x01
#define FILM_HIDES_ACTORS 0x40

static int film, whole; /* one plays, and it has nothing to do with the room */
static int drawn; /* pictures of the room since the last one ended */
static int level, rising, cut;
static const PsxOverlay *mode;
static struct {
    unsigned int vblanks, shown, cuts;
} told;

/* A film that begins in the room, with people in front of it, stays a part of the room to its end, also where it fills the picture for
 * a while: the sides may not come and go in it. */
void port_sides_film(int flags) {
    const int in_room = !(flags & (FILM_24BIT | FILM_HIDES_ACTORS));
    if (!film) {
        film = 1;
        whole = !in_room;
        port_log("sides: a film %s\n", whole ? "of its own" : "in the room");
    } else if (whole && in_room) {
        whole = 0;
        rising = 1;
        port_log("sides: the film goes on in the room\n");
    }
}

/* Its last picture stays on the screen until the room is drawn again, or another one. */
void port_sides_film_ends(void) {
    film = drawn = 0;
}

int port_sides_film_plays(void) {
    return film;
}

void port_sides_room(void) {
    if (whole && !film && ++drawn == 2) { /* the first is on the screen now */
        whole = 0;
        rising = !cut; /* in another room they are there with its first picture */
    }
}

void port_sides_cut(void) {
    cut = CUT;
    told.cuts++;
}

static int is(const char *path) {
    return mode && port_strcmp(mode->path, path) == 0;
}

static int wanted(void) {
    int x, y, w, h;
    if (is("bin/card/card.ovl")) {
        return 1;
    }
    plat_upper_area(&x, &y, &w, &h);
    if (w == MENU_W) {
        return 0;
    }
    return is("bin/world/world.ovl") || is("bin/battle/battle.ovl") || (is("bin/field/field.ovl") && !whole);
}

void port_sides_vsync(void) {
    const PsxOverlay *now = psx_overlay_by_id(psx_ovl_resident[0]);
    if (!port_sides_on && !level) {
        return;
    }
    if (now != mode) {
        mode = now;
        whole = whole && film;
        port_sides_cut();
    }
    if (!port_sides_on || !wanted()) {
        level = rising = 0;
    } else {
        level = rising ? level + 1 : STEPS;
        rising = rising && level < STEPS;
    }
    plat_sides(INNER * level / STEPS, OUTER * level / STEPS, cut > 0);
    cut -= cut > 0;
    told.shown += level > 0;
    if (++told.vblanks == TOLD_EVERY) {
        int x, y, w, h;
        plat_upper_area(&x, &y, &w, &h);
        port_log("sides: %u of %u vblanks, %u cuts, around %dx%d\n", told.shown, told.vblanks, told.cuts, w, h);
        told.vblanks = told.shown = told.cuts = 0;
    }
}
