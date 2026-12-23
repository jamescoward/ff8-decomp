/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The game's side of a scenario fixture (docs/port-plan.md task C7). The build includes this in
 * its copy of src/main.c (port/config/patches.txt), and main calls port_scenario_apply() once
 * the title menu has set up a new game, where it would go to the first field. The fixture
 * changes where main goes next, in the variables the game itself sets to go there:
 *
 *   field    the field's id, and where the player stands, as a map jump leaves them
 *   world    the way out of a field onto the world map
 *   battle   an encounter met on the world map, which is where the battle returns to. A battle
 *            started from a field loads its music over that field's data, which a new game
 *            doesn't have yet
 */
#ifndef PORT_SCENARIO_MAIN_H
#define PORT_SCENARIO_MAIN_H

#include "port_scenario.h"

/* Set a variable of the game's, and tell the runtime, which lists what a fixture set for the
 * emulator (--scenario-pokes). */
#define PORT_SCENARIO_SET(lvalue, value)                    \
    do {                                                    \
        if ((value) != PORT_SCENARIO_UNSET) {               \
            (lvalue) = (value);                             \
            port_scenario_set(&(lvalue), sizeof(lvalue));   \
        }                                                   \
    } while (0)

static void port_scenario_join(int slot, int character) {
    if (character != PORT_SCENARIO_UNSET) {
        PORT_SCENARIO_SET(g_gameState.mainData.party.partyMembers[slot], character);
        PORT_SCENARIO_SET(g_gameState.battleParty[slot], character);
        PORT_SCENARIO_SET(g_gameState.chars[character].exists, g_gameState.chars[character].exists | CHAR_FLAG_PRESENT);
    }
}

static void port_scenario_apply(void) {
    if (port_scenario.kind == PORT_SCENARIO_NONE) {
        return;
    }
    if (port_scenario.seed != PORT_SCENARIO_UNSET) {
        port_rand_seed(port_scenario.seed);
    }
    PORT_SCENARIO_SET(g_curFieldId, port_scenario.field);
    PORT_SCENARIO_SET(g_fieldContext.position_x, port_scenario.x);
    PORT_SCENARIO_SET(g_fieldContext.position_y, port_scenario.y);
    PORT_SCENARIO_SET(g_fieldContext.spawnTriIdx, port_scenario.triangle);
    PORT_SCENARIO_SET(g_fieldContext.facingDirection, port_scenario.facing);
    if (port_scenario.party1 != PORT_SCENARIO_UNSET || port_scenario.party2 != PORT_SCENARIO_UNSET) {
        port_scenario_join(0, 0); /* Squall, who isn't in a new game's battle party yet */
    }
    port_scenario_join(1, port_scenario.party1);
    port_scenario_join(2, port_scenario.party2);
    PORT_SCENARIO_SET(*(u16 *)((u8 *)&g_gameState.fieldVars + 256), port_scenario.var256);
    switch (port_scenario.kind) {
    case PORT_SCENARIO_WORLD:
        PORT_SCENARIO_SET(g_gameMode, GAME_MODE_WORLD);
        PORT_SCENARIO_SET(g_previousGameMode, GAME_MODE_FIELD);
        PORT_SCENARIO_SET(g_worldTransfer.param.entrance.entranceIndex, port_scenario.entrance);
        PORT_SCENARIO_SET(g_worldTransfer.vehicle, port_scenario.vehicle);
        PORT_SCENARIO_SET(g_worldTransfer.param.entrance.facingDirection, port_scenario.facing);
        break;
    case PORT_SCENARIO_BATTLE:
        PORT_SCENARIO_SET(g_gameMode, GAME_MODE_BATTLE);
        PORT_SCENARIO_SET(g_previousGameMode, GAME_MODE_WORLD);
        PORT_SCENARIO_SET(g_worldTransfer.mode, WORLD_EXIT_TO_BATTLE);
        PORT_SCENARIO_SET(g_worldTransfer.param.battle.sceneLow, port_scenario.battle & 0xFF);
        PORT_SCENARIO_SET(g_worldTransfer.param.battle.sceneHigh, port_scenario.battle >> 8);
        break;
    }
    port_scenario_started();
}

#endif
