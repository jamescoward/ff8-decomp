/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Scenario fixtures (docs/port-plan.md task C7): start in a field, on the world map or in a
 * battle, without playing there.
 *
 * A fixture is a text file of key=value lines (port/scenarios/). The program boots as usual and
 * the runtime presses Cross through the intro and the title menu's NEW GAME, so the game sets up
 * a new game's state itself. Where main would then go to the first field, it applies the
 * fixture (port/include/port_scenario_main.h) and goes where that says instead.
 *
 *   kind=field|world|battle
 *   field=ID        the field to start in (a new game's: 74)
 *   x= y= triangle= where the player stands in the field: a position and a walkmesh triangle
 *   facing=         the direction the player faces, 0 to 255
 *   entrance=       world: the place the player comes out of, an index into wm2field.tbl
 *   vehicle=        world: what the player is on or in
 *   battle=ID       battle: the encounter, met on the world map
 *   buffer=         battle: which of its two display buffers (0 or 1) is in use when the stage shows
 *   party1= party2= the characters who are with Squall, by id (1 Zell, 2 Irvine, 3 Quistis, 4 Rinoa,
 *                   5 Selphie, 6 Seifer, 7 Edea)
 *   dream=1         the party is Laguna, Kiros and Ward, as in a dream, with what Squall, Zell and Irvine have
 *   kit=1|2|3|4     the party can use magic, GFs, items and Draw, where a new game's can only attack: 1 as
 *                   strong as the game starts them, 2 with 1 HP each, 3 at a high level.
 *                   4 is for playing any battle to its end: every GF, 32 spells each, every item and limit
 *                   break, at the level level= gives (1 to 100, 40 if it isn't there), with commands and spells
 *                   that go by seed=. The third character is hurt enough for a limit break
 *   members=N       field, world: the characters who have joined, a bit for each by id, besides the party
 *   abilities=1     the first Guardian Force has learned 20 of the abilities in the main menu's Ability line, and
 *                   nothing else
 *   cards=N         that many of each common card
 *   card_rules=N    the rules of a game of cards, TT_RULE_* (include/tripletriad.h), and card_trade=N who takes cards
 *                   after it: 0 nobody, 1 one card, 2 the difference, 3 those that changed sides, 4 all. In the port only
 *   card_game=1     field: Square starts a game of cards with nobody there. In the port only
 *   card_confirm=1  a card that is put on a square by touch waits there to be placed (port_cards_confirm)
 *   atb_wait=N      Config's ATB is on Wait (1), as in a new game, or on Active (0)
 *   smooth=N        battle: 30 pictures a second (1) or 15 (0), whatever the Extras page says. In the port only
 *   wide=N          battle: 400 by 240 pixels (1) or the PS1's picture (0), whatever the Extras page says. In the port only
 *   sides=N         soft sides (1) or black ones (0), whatever the Extras page says. In the port only
 *   lose=N          field: lose every other picture for a while, on the way to the upper screen (1) or in the video memory (2), for
 *                   port/tools/black_check.py. On the 3DS only
 *   seed_rank=N     Squall is a SeeD of that rank, 1 to 31
 *   menu=N menu_arg=N
 *                   field: the menu that the menu button opens in place of the main one, and its argument, as
 *                   MenuId and the MENU_ALLOW_* flags in include/menu.h have them. menu=0 menu_arg=1 can save
 *   var256=N        the field scripts' variable 256, which most of them look at to see how far the
 *                   story is
 *   vars=N:V,N:V,... bytes of the field scripts' variables, by number. A long list takes several lines
 *   disc=N          the disc of the game it is on, 1 to 4, which the program needs the image of. Without it,
 *                   disc 1: a new game asks for that one
 *   effect=N        battle: the effect to show in place of every action's, 1 to 343. One of a Guardian Force that
 *                   runs at 0x80190000 only takes the place of a summon's. A limit break in several steps (Duel,
 *                   Shot, Blue Magic) keeps its own, which it waits for in ways of its own
 *   effect_monsters=1
 *                   battle: effect= is for the monsters' actions only. Some of their attacks can't be the party's:
 *                   they have room for three targets, or make the monster speak
 *   reads=F,F,...   battle: the frames, counted as --ram-at counts them, in which the first reads the
 *                   battle starts after frame 1 count as done. A PS1 takes longer over each than the port
 *   pad=F:B,F:B,... pad 1's buttons from frame F of the mode on, counted as --ram-at counts them, as
 *                   --pad's numbers. Pads are nothing pressed until the first. A long list
 *                   takes several lines
 *   stick=F:N,F:N,...  the same for the left stick: from frame F on it is at N, 0xXXYY, with 0x80 in the middle, 0 at the left and
 *                   the top and 0xFF at the right and the bottom. Pad 1 is a DualShock then, and else a digital pad
 *   movie=N         the movie to play in place of the opening one, which field 74 starts with: 0 to 30
 *                   on disc 1. The log then says when each of its pictures is decoded
 *   sleep=N         after the console has slept, the log opens on the lower screen and says how it went. N: for how many
 *                   minutes it should. On the 3DS only
 *   sleep_keep=1    the program lets go of no hardware for that (port/runtime/3ds/power.c), to compare
 *   seed=N          what the game's rand starts from (the BIOS's srand), and the random sequences
 *                   the battle and the world map start from the vblank count
 *
 * Numbers are decimal or 0x hex. A key left out keeps the game's own value. Blank lines and
 * lines starting with # are skipped.
 */
#include <stdio.h>

#include "runtime.h"

PortScenario port_scenario; /* clear_scenario sets what is unset */

#define MAX_READS 512
#define MAX_PADS 4096
#define MAX_VARS 64
#define MAX_STICKS 64

static int started;
static unsigned int reads[MAX_READS], nreads, read_step; /* reads=, and the next one */
static int *held_read, held_value;                       /* a read that ended before its frame */
typedef struct {
    unsigned int frame, held;
} Step;
static Step pads[MAX_PADS], sticks[MAX_STICKS]; /* pad= and stick= */
static unsigned int npads, nsticks;
static struct {
    int number, value;
} vars[MAX_VARS]; /* vars= */
static int nvars;
static unsigned int title_vblanks;

static const char *const kind_names[] = {"none", "field", "world", "battle"};

static const struct {
    const char *key;
    int *value;
} keys[] = {
    {"field", &port_scenario.field},       {"x", &port_scenario.x},
    {"y", &port_scenario.y},               {"triangle", &port_scenario.triangle},
    {"facing", &port_scenario.facing},     {"entrance", &port_scenario.entrance},
    {"vehicle", &port_scenario.vehicle},   {"battle", &port_scenario.battle},
    {"seed", &port_scenario.seed},         {"buffer", &port_scenario.buffer},
    {"movie", &port_scenario.movie},       {"party1", &port_scenario.party1},
    {"party2", &port_scenario.party2},     {"dream", &port_scenario.dream},
    {"var256", &port_scenario.var256},
    {"kit", &port_scenario.kit},           {"level", &port_scenario.level},
    {"disc", &port_scenario.disc},         {"effect", &port_scenario.effect},
    {"effect_monsters", &port_scenario.effect_monsters},
    {"members", &port_scenario.members},   {"menu", &port_scenario.menu},
    {"menu_arg", &port_scenario.menu_arg}, {"abilities", &port_scenario.abilities},
    {"seed_rank", &port_scenario.seed_rank}, {"cards", &port_scenario.cards},
    {"card_rules", &port_scenario.card_rules}, {"card_trade", &port_scenario.card_trade}, {"card_game", &port_scenario.card_game}, {"card_confirm", &port_scenario.card_confirm},
    {"atb_wait", &port_scenario.atb_wait},
    {"smooth", &port_scenario.smooth},     {"sleep", &port_scenario.sleep}, {"sleep_keep", &port_scenario.sleep_keep},
    {"sides", &port_scenario.sides},       {"wide", &port_scenario.wide},
    {"lose", &port_scenario.lose},
};

/* No fixture yet. Before the program's main, since the game asks for these without a fixture too. */
__attribute__((constructor)) static void clear_scenario(void) {
    int *value = (int *)&port_scenario;
    size_t i;
    for (i = 0; i < sizeof port_scenario / sizeof *value; i++) {
        value[i] = PORT_SCENARIO_UNSET;
    }
    port_scenario.kind = PORT_SCENARIO_NONE;
}

/* A whole decimal or 0x number, with an optional minus sign. Returns 0 when s isn't one. */
static int parse_number(const char *s, int *out) {
    unsigned int v = 0, base = 10, digit;
    int negative = 0, digits = 0;
    if (*s == '-') {
        negative = 1;
        s++;
    }
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        base = 16;
        s += 2;
    }
    for (; *s; s++, digits++) {
        if (*s >= '0' && *s <= '9') {
            digit = (unsigned int)(*s - '0');
        } else if (base == 16 && *s >= 'a' && *s <= 'f') {
            digit = (unsigned int)(*s - 'a') + 10;
        } else if (base == 16 && *s >= 'A' && *s <= 'F') {
            digit = (unsigned int)(*s - 'A') + 10;
        } else {
            return 0;
        }
        if (v > (0x7FFFFFFFu - digit) / base) {
            return 0;
        }
        v = v * base + digit;
    }
    *out = negative ? -(int)v : (int)v;
    return digits != 0;
}

/* FRAME:N,FRAME:N,... with rising frames, after the steps there are. */
static void read_steps(const char *path, unsigned int lineno, const char *key, char *value, Step *steps, unsigned int *count, unsigned int max) {
    while (value) {
        int frame, held;
        char *comma = port_strchr(value, ','), *colon = port_strchr(value, ':');
        if (comma) {
            *comma++ = 0;
        }
        if (colon) {
            *colon++ = 0;
        }
        if (*count == max || !colon || !parse_number(value, &frame) || !parse_number(colon, &held) || frame < 1 ||
            (*count && (unsigned int)frame <= steps[*count - 1].frame)) {
            port_fatal("%s:%u: %s is up to %u FRAME:NUMBER with rising frames", path, lineno, key, max);
        }
        steps[*count].frame = (unsigned int)frame;
        steps[(*count)++].held = (unsigned int)held;
        value = comma;
    }
}

void port_scenario_load(const char *path) {
    char line[512]; /* pad= can be long */
    unsigned int lineno = 0, i;
    FILE *f = fopen(path, "r");
    if (!f) {
        port_fatal("can't open the scenario %s", path);
    }
    while (fgets(line, sizeof line, f)) {
        char *value, *end = line + port_strlen(line);
        lineno++;
        if (end == line + sizeof line - 1 && end[-1] != '\n') {
            port_fatal("%s:%u: the line is longer than %d characters", path, lineno, (int)sizeof line - 2);
        }
        while (end > line && (end[-1] == '\n' || end[-1] == '\r' || end[-1] == ' ' || end[-1] == '\t')) {
            *--end = 0;
        }
        if (!line[0] || line[0] == '#') {
            continue;
        }
        value = port_strchr(line, '=');
        if (!value) {
            port_fatal("%s:%u: not key=value", path, lineno);
        }
        *value++ = 0;
        if (port_strcmp(line, "kind") == 0) {
            for (i = PORT_SCENARIO_FIELD; i <= PORT_SCENARIO_BATTLE && port_strcmp(value, kind_names[i]) != 0; i++) {
            }
            if (i > PORT_SCENARIO_BATTLE) {
                port_fatal("%s:%u: kind is field, world or battle", path, lineno);
            }
            port_scenario.kind = (int)i;
            continue;
        }
        if (port_strcmp(line, "reads") == 0) {
            while (value) {
                int frame;
                char *comma = port_strchr(value, ',');
                if (comma) {
                    *comma++ = 0;
                }
                if (nreads == MAX_READS || !parse_number(value, &frame) || frame <= 1 ||
                    (nreads && (unsigned int)frame <= reads[nreads - 1])) {
                    port_fatal("%s:%u: reads is up to %d rising frame numbers", path, lineno, MAX_READS);
                }
                reads[nreads++] = (unsigned int)frame;
                value = comma;
            }
            continue;
        }
        if (port_strcmp(line, "pad") == 0) {
            read_steps(path, lineno, line, value, pads, &npads, MAX_PADS);
            continue;
        }
        if (port_strcmp(line, "stick") == 0) {
            read_steps(path, lineno, line, value, sticks, &nsticks, MAX_STICKS);
            continue;
        }
        if (port_strcmp(line, "vars") == 0) {
            while (value) {
                char *comma = port_strchr(value, ','), *colon = port_strchr(value, ':');
                if (comma) {
                    *comma++ = 0;
                }
                if (colon) {
                    *colon++ = 0;
                }
                if (nvars == MAX_VARS || !colon || !parse_number(value, &vars[nvars].number) || !parse_number(colon, &vars[nvars].value) ||
                    vars[nvars].number < 0 || vars[nvars].number >= PORT_SCENARIO_VARS || (vars[nvars].value & ~255)) {
                    port_fatal("%s:%u: vars is up to %d NUMBER:BYTE", path, lineno, MAX_VARS);
                }
                nvars++;
                value = comma;
            }
            continue;
        }
        for (i = 0; i < sizeof keys / sizeof keys[0] && port_strcmp(line, keys[i].key) != 0; i++) {
        }
        if (i == sizeof keys / sizeof keys[0]) {
            port_fatal("%s:%u: no key named %s", path, lineno, line);
        }
        if (!parse_number(value, keys[i].value)) {
            port_fatal("%s:%u: %s isn't a number", path, lineno, value);
        }
    }
    fclose(f);
    if (port_scenario.kind == PORT_SCENARIO_NONE) {
        port_fatal("%s: no kind= line", path);
    }
    if (port_scenario.kind == PORT_SCENARIO_BATTLE && port_scenario.battle == PORT_SCENARIO_UNSET) {
        port_fatal("%s: a battle needs battle=", path);
    }
    port_log("scenario: %s from %s\n", kind_names[port_scenario.kind], path);
}

int port_scenario_waiting(void) {
    return port_scenario.kind != PORT_SCENARIO_NONE && !started;
}

/* Cross, about twice a second: it ends the intro and chooses NEW GAME on the title menu, where
 * the hand starts while a fixture is waiting (port/config/patches.txt). */
unsigned int port_scenario_title_pad(void) {
    return title_vblanks++ % 32 < 4 ? 0x0040 : 0;
}

/* --- what the fixture changed, and psx_ram at a frame of the game (task C8) ---------------------- */

static FILE *pokes;

#define MAX_RAM_DUMPS 64
static struct {
    unsigned int frame;
    const char *path;
} ram_dumps[MAX_RAM_DUMPS];
static unsigned int nram_dumps, ram_dump_step, game_frames;

/* The file lists what the emulator needs to start the same scenario (tools/emu/scenario.lua):
 * "seed N", "effect N ADDRESS MONSTERS", "pad FRAME BUTTONS", and "ADDRESS HEXBYTES" with the PS1's address for each variable the fixture set. */
void port_scenario_write_pokes(const char *path) {
    pokes = fopen(path, "w");
    if (!pokes) {
        port_fatal("can't write %s", path);
    }
}

int port_scenario_ram_at(unsigned int frame, const char *path) {
    if (nram_dumps == MAX_RAM_DUMPS || frame == 0 || (nram_dumps && frame <= ram_dumps[nram_dumps - 1].frame)) {
        return -1;
    }
    ram_dumps[nram_dumps].frame = frame;
    ram_dumps[nram_dumps].path = path;
    nram_dumps++;
    return 0;
}

void port_scenario_set(const void *p, unsigned int size) {
    const unsigned char *bytes = p;
    unsigned int i;
    if (bytes < psx_ram || bytes + size > psx_ram + PSX_RAM_SIZE) {
        port_fatal("a scenario set %u bytes at %p, outside psx_ram", size, p);
    }
    if (pokes) {
        fprintf(pokes, "%08X ", 0x80000000u + (unsigned int)(bytes - psx_ram));
        for (i = 0; i < size; i++) {
            fprintf(pokes, "%02x", bytes[i]);
        }
        fputc('\n', pokes);
    }
}

void port_scenario_vars(unsigned char *variables) {
    int i;
    for (i = 0; i < nvars; i++) {
        variables[vars[i].number] = (unsigned char)vars[i].value;
        port_scenario_set(&variables[vars[i].number], 1);
    }
}

void port_scenario_started(void) {
    unsigned int i;
    started = 1;
    if (port_scenario.smooth != PORT_SCENARIO_UNSET) {
        port_smooth_on = port_scenario.smooth;
    }
    if (port_scenario.sides != PORT_SCENARIO_UNSET) {
        port_sides_on = port_scenario.sides;
    }
    if (port_scenario.wide != PORT_SCENARIO_UNSET) {
        port_wide_on = port_scenario.wide;
    }
    port_log("scenario: %s started, %u vblanks after the game\n", kind_names[port_scenario.kind], title_vblanks);
    if (pokes) {
        if (port_scenario.seed != PORT_SCENARIO_UNSET) {
            fprintf(pokes, "seed %u\n", (unsigned int)port_scenario.seed);
        }
        if (port_scenario.disc > 1) {
            fprintf(pokes, "disc %d\n", port_scenario.disc);
        }
        if (port_scenario.effect != PORT_SCENARIO_UNSET) {
            char name[16];
            const PsxOverlay *effect;
            snprintf(name, sizeof name, "mag%03d", port_scenario.effect);
            effect = psx_overlay_by_name(name);
            fprintf(pokes, "effect %d %08X %d\n", port_scenario.effect, effect ? effect->vram : 0,
                    port_scenario.effect_monsters == 1);
        }
        for (i = 0; i < npads; i++) {
            fprintf(pokes, "pad %u %u\n", pads[i].frame, pads[i].held);
        }
        for (i = 0; i < nsticks; i++) {
            fprintf(pokes, "stick %u %u %u\n", sticks[i].frame, sticks[i].held >> 8, sticks[i].held & 0xFF);
        }
        if (fclose(pokes) != 0) {
            port_fatal("can't write the scenario's pokes");
        }
        pokes = NULL;
    }
}

unsigned int port_scenario_pad(void) {
    unsigned int i, buttons = 0;
    for (i = 0; i < npads && pads[i].frame <= game_frames; i++) {
        buttons = pads[i].held;
    }
    return buttons;
}

int port_scenario_stick(void) {
    unsigned int i;
    int at = nsticks ? 0x8080 : -1;
    for (i = 0; i < nsticks && sticks[i].frame <= game_frames; i++) {
        at = (int)sticks[i].held;
    }
    return at;
}

#define OPENING_MOVIE 30

void port_scenario_field_landed(void) {
    /* The first sector and the size of movie.ovl, then of each movie of the disc. */
    uint32_t(*movies)[2] = (uint32_t(*)[2])port_field_movies + 1;
    int movie = port_scenario.movie;
    if (movie == PORT_SCENARIO_UNSET) {
        return;
    }
    if (movie < 0 || movie >= (int)port_field_movie_count - 1 || movies[movie][1] == 0) {
        port_fatal("the disc has no movie %d", movie);
    }
    port_log("scenario: movie %d, %u bytes from sector %u\n", movie, (unsigned int)movies[movie][1],
             (unsigned int)movies[movie][0]);
    movies[OPENING_MOVIE][0] = movies[movie][0];
    movies[OPENING_MOVIE][1] = movies[movie][1];
}

void port_scenario_movie_picture(const void *data) {
    if (port_scenario.movie != PORT_SCENARIO_UNSET) {
        const unsigned char *bytes = data;
        uint32_t hash = 0x811C9DC5; /* FNV-1a */
        int i;
        for (i = 0; i < PORT_SCENARIO_PICTURE_BYTES; i++) {
            hash = (hash ^ bytes[i]) * 0x01000193;
        }
        port_log("movie: picture %08X at sample %u\n", (unsigned int)hash, port_wav_position());
    }
}

int port_scenario_seed(int value) {
    return started && port_scenario.seed != PORT_SCENARIO_UNSET ? port_scenario.seed : value;
}

int port_scenario_buffer(int buffer) {
    return !started || port_scenario.buffer == PORT_SCENARIO_UNSET || port_scenario.buffer == buffer;
}

void port_scenario_read_done(int *done, int value) {
    if (!started || game_frames == 0 || read_step == nreads) {
        *done = value;
    } else if (game_frames >= reads[read_step]) {
        *done = value;
        read_step++;
    } else {
        held_read = done;
        held_value = value;
    }
}

void port_field_room(int room) {
    static int last = -1;
    port_wide_room();
    port_black_room(room);
    if (room != last) {
        port_log("field: room %d\n", room);
        port_exam_room(room);
        port_sides_cut();
        last = room;
    }
}

unsigned int port_frames; /* of the game, with a fixture or without */

unsigned int port_scenario_frames(void) {
    return game_frames;
}

void port_scenario_frame(void) {
    FILE *f;
    port_frames++;
    if (!started) {
        return;
    }
    game_frames++;
    if (held_read && game_frames >= reads[read_step]) {
        *held_read = held_value;
        held_read = NULL;
        read_step++;
    }
    if (ram_dump_step == nram_dumps || game_frames != ram_dumps[ram_dump_step].frame) {
        return;
    }
    f = fopen(ram_dumps[ram_dump_step].path, "wb");
    if (!f || fwrite(psx_ram, 1, PSX_RAM_SIZE, f) != PSX_RAM_SIZE || fclose(f) != 0) {
        port_fatal("can't write %s", ram_dumps[ram_dump_step].path);
    }
    port_log("scenario: psx_ram at the start of frame %u written to %s\n", game_frames, ram_dumps[ram_dump_step].path);
    if (++ram_dump_step == nram_dumps) {
        port_log("scenario: stopping after the last --ram-at\n");
        plat_exit(0);
    }
}
