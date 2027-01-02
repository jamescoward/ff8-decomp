/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * A scenario fixture (docs/port-plan.md task C7): where the program goes instead of the first
 * field of a new game. The runtime reads the fixture (port/runtime/scenario.c), and the game's
 * main applies it once the title menu has set up a new game (port_scenario_main.h).
 */
#ifndef PORT_SCENARIO_H
#define PORT_SCENARIO_H

enum { PORT_SCENARIO_NONE, PORT_SCENARIO_FIELD, PORT_SCENARIO_WORLD, PORT_SCENARIO_BATTLE };

/* A value the fixture doesn't give is PORT_SCENARIO_UNSET, and the game's own is kept. */
#define PORT_SCENARIO_UNSET (-0x7FFFFFFF - 1)

typedef struct {
    int kind;
    int field;                    /* the field's id */
    int x, y, triangle, facing;   /* where the player stands in the field */
    int entrance, vehicle;        /* world map: the place the player comes out of, and on what */
    int battle;                   /* the encounter's id */
    int buffer;                   /* battle: the display buffer in use when the stage shows, 0 or 1 */
    int seed;                     /* what rand starts from */
    int party1, party2;           /* the second and third character of the party, by id */
    int dream;                    /* 1 when the party is Laguna, Kiros and Ward */
    int kit;                      /* what the party can do in a battle */
    int level;                    /* the party's level with kit=4 */
    int var256;                   /* the field scripts' variable 256 */
    int disc;                     /* the disc of the game it is on, 1 to 4 */
    int effect;                   /* battle: the effect to load in place of the actions' own */
    int effect_monsters;          /* battle: 1 to do that for the monsters' actions only */
    int members;                  /* who has joined besides the party, a bit for each */
    int menu, menu_arg;           /* field: what the menu button opens, and its argument */
    int abilities;                /* 1 when a Guardian Force has learned the menu's abilities */
    int seed_rank;                /* Squall's as a SeeD */
    int cards;                    /* how many of each common card */
    int card_rules, card_trade;   /* a game of cards: its rules, and who takes which cards after it */
    int card_game;                /* field: 1 when Square starts one */
    int card_confirm;             /* 1 when a card put on a square by touch waits there to be placed */
    int smooth;                   /* 1 or 0 for that extra on or off (port_smooth_on) */
    int wide;                     /* the same for battles in widescreen (port_wide_on) */
    int lose;                     /* lose every other picture of a room, to test black.c: PSYZ_3DS_LOSE_* */
    int sides;                    /* the same for soft sides (port_sides_on) */
    int atb_wait;                 /* 1 when Config's ATB is on Wait */
    int sleep;                    /* the minutes a sleep test is for */
    int sleep_keep;               /* 1: the program lets go of no hardware for it */
    int movie;                    /* the movie to play where the game plays the opening */
} PortScenario;

extern PortScenario port_scenario;

/* The fixture set size bytes of the game's at p, in psx_ram. */
void port_scenario_set(const void *p, unsigned int size);
/* vars=: puts those bytes into the field scripts' variables, of which there are so many. */
#define PORT_SCENARIO_VARS 1280
void port_scenario_vars(unsigned char *variables);
/* The game's main has applied the fixture and is about to enter its mode. */
void port_scenario_started(void);

/* The BIOS's srand, which the game's rand reads (port/sdk/libc.c). */
void port_rand_seed(unsigned int seed);

#endif
