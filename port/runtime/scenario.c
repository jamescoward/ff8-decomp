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
 *
 * Numbers are decimal or 0x hex. A key left out keeps the game's own value. Blank lines and
 * lines starting with # are skipped.
 */
#include <stdio.h>

#include "runtime.h"

PortScenario port_scenario = {
    PORT_SCENARIO_NONE,  PORT_SCENARIO_UNSET, PORT_SCENARIO_UNSET, PORT_SCENARIO_UNSET, PORT_SCENARIO_UNSET,
    PORT_SCENARIO_UNSET, PORT_SCENARIO_UNSET, PORT_SCENARIO_UNSET, PORT_SCENARIO_UNSET,
};

static int started;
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
};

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

void port_scenario_load(const char *path) {
    char line[128];
    unsigned int lineno = 0, i;
    FILE *f = fopen(path, "r");
    if (!f) {
        port_fatal("can't open the scenario %s", path);
    }
    while (fgets(line, sizeof line, f)) {
        char *value, *end = line + port_strlen(line);
        lineno++;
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

void port_scenario_started(void) {
    started = 1;
    port_log("scenario: %s started, %u vblanks after the game\n", kind_names[port_scenario.kind], title_vblanks);
}
