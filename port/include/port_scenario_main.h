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

#include "ability.h"
#include "character.h"
#include "party_stats.h"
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

extern u8 D_80083756; /* not 0 once Squall is a SeeD (src/menu/menumain/menumain3.c) */

static void port_scenario_join(int slot, int character) {
    if (character != PORT_SCENARIO_UNSET) {
        PORT_SCENARIO_SET(g_gameState.mainData.party.partyMembers[slot], character);
        PORT_SCENARIO_SET(g_gameState.battleParty[slot], character);
        PORT_SCENARIO_SET(g_gameState.chars[character].exists, g_gameState.chars[character].exists | CHAR_FLAG_PRESENT);
    }
}

/* As the menu for a dream's party leaves it (src/menu/menupty/menupty2.c): the three have what Squall, Zell and Irvine have, and weapons
 * of their own. */
static void port_scenario_dream(void) {
    int i;
    PORT_SCENARIO_SET(g_gameState.mainData.partyLockFlag, g_gameState.mainData.partyLockFlag | PARTY_LOCK_LOCKED);
    for (i = 0; i < 3; i++) {
        port_scenario_join(i, i);
        PORT_SCENARIO_SET(g_gameState.battleParty[i], CHAR_LAGUNA + i);
        PORT_SCENARIO_SET(g_gameState.chars[i].characterId, CHAR_LAGUNA + i);
    }
}

static void port_scenario_members(int mask) {
    int i;
    if (mask == PORT_SCENARIO_UNSET) {
        return;
    }
    for (i = 0; i < CHARACTER_COUNT; i++) {
        if (mask >> i & 1) {
            /* as ADDMEMBER does: Rinoa, Seifer and Edea can't be in the junction party of a dream */
            int flags = i == CHAR_RINOA || i == CHAR_SEIFER || i == CHAR_EDEA ? CHAR_FLAG_PRESENT : CHAR_FLAG_PRESENT | CHAR_FLAG_UNK08;
            PORT_SCENARIO_SET(g_gameState.chars[i].exists, g_gameState.chars[i].exists | flags);
        }
    }
}

/* Before the field's menu opens. */
static void port_scenario_menu(void) {
    PORT_SCENARIO_SET(g_fieldContext.counter, port_scenario.menu);
    PORT_SCENARIO_SET(g_fieldContext.menuArg, port_scenario.menu_arg);
}

/* The menu's abilities are numbers 0x5C to 0x73. func_801F72C4 has room for 22 of one Guardian Force. */
static void port_scenario_abilities(void) {
    GfSaveData *gf = &g_gameState.gfs[0];
    gf->exists |= GF_EXISTS;
    gf->completeAbilities[0] = gf->completeAbilities[1] = 0;
    gf->completeAbilities[2] = 0xF0000000;
    gf->completeAbilities[3] = 0xFFFF;
    port_scenario_set(gf, sizeof *gf);
}

/* Before main looks whether the right disc is in the drive. */
static void port_scenario_disc(void) {
    PORT_SCENARIO_SET(g_fieldVars->expectedDiscId, port_scenario.disc);
}

static void port_scenario_equip(int slot) {
    static const unsigned char spells[] = {MAGIC_FIRE, MAGIC_THUNDER, MAGIC_BLIZZARD, MAGIC_CURE, MAGIC_ESUNA, MAGIC_SLEEP};
    int id = g_gameState.battleParty[slot], i;
    CharacterData *c = &g_gameState.chars[id];
    if (id == PARTY_SLOT_EMPTY) {
        return;
    }
    c->commands[0] = ABILITY_MAGIC;
    c->commands[1] = ABILITY_GF;
    c->commands[2] = slot == 2 ? ABILITY_DRAW : ABILITY_ITEM;
    for (i = 0; i < (int)sizeof spells; i++) {
        c->magic[i].magicId = spells[i];
        c->magic[i].quantity = 50;
    }
    /* Quezacotl, Shiva and Ifrit, one each */
    c->junctedGfs = 1 << slot;
    g_gameState.gfs[slot].exists |= GF_EXISTS;
    g_gameState.gfs[slot].hp = 500;
    if (port_scenario.kit == 2) {
        c->currentHp = 1;
    } else if (port_scenario.kit == 3) {
        c->experience = 60000;
        c->currentHp = 2000;
    }
    port_scenario_set(c, sizeof *c);
    port_scenario_set(&g_gameState.gfs[slot], sizeof g_gameState.gfs[slot]);
}

/* kit=4: what src/debug/debug_menu.c's InitTestPartyMaxed gives, for the party the fixture has, with
 * commands and spells that go by the seed. */
static void port_scenario_equip_all(int level, unsigned int seed) {
    static const u8 weapons[] = {WEAPON_LION_HEART, WEAPON_EHRGEIZ, WEAPON_EXETER, WEAPON_SAVE_THE_QUEEN,
                                 WEAPON_SHOOTING_STAR, WEAPON_STRANGE_VISION};
    static const u8 commands[][3] = {{ABILITY_MAGIC, ABILITY_GF, ABILITY_ITEM},
                                     {ABILITY_MAGIC, ABILITY_DRAW, 0},
                                     {ABILITY_GF, 0, ABILITY_ITEM}};
    int i, j;

    for (i = 0; i < GF_COUNT; i++) {
        GfSaveData *gf = &g_gameState.gfs[i];
        gf->exists |= GF_EXISTS;
        gf->exp = (level - 1) * 500;
        gf->completeAbilities[0] = -2;
        gf->completeAbilities[1] = gf->completeAbilities[2] = -1;
        gf->completeAbilities[3] = 0x3FFFFFF;
    }
    for (i = 0; i < 3; i++) {
        int id = g_gameState.mainData.party.partyMembers[i];
        CharacterData *c = &g_gameState.chars[id];
        if (id >= (int)sizeof weapons) {
            continue;
        }
        c->experience = (level - 1) * 1000;
        c->weaponId = weapons[id];
        c->junctedGfs = 0x9249 << i; /* every third GF */
        for (j = 0; j < 3; j++) {
            c->commands[j] = commands[i][j] ? commands[i][j] : ABILITY_CARD + (seed + i) % (ABILITY_MINIMOG - ABILITY_CARD + 1);
        }
        for (j = 0; j < MAGIC_SLOT_COUNT; j++) {
            c->magic[j].magicId = MAGIC_FIRE + (seed * 7 + i * 17 + j) % MAGIC_SCAN;
            c->magic[j].quantity = 100;
        }
    }
    for (i = 0; i < ITEM_SLOT_COUNT; i++) {
        g_gameState.mainData.itemSlots[i].id = i + 1;
        g_gameState.mainData.itemSlots[i].count = 100;
    }
    g_gameState.mainData.limitBreaks.quistisLimits = g_gameState.mainData.limitBreaks.zellLimits = 0xFFFF;
    g_gameState.mainData.limitBreaks.irvineLimits = 0xFF;
    g_gameState.mainData.limitBreaks.angeloCompleted = g_gameState.mainData.limitBreaks.angeloKnown = 0xFF;
    recalcPartyStats();
    for (i = 0; i < GF_COUNT; i++) {
        g_gameState.gfs[i].hp = g_battleChars.gfs[i].maxHp;
    }
    for (i = 0; i < 3; i++) {
        int id = g_gameState.mainData.party.partyMembers[i];
        if (id < (int)sizeof weapons) {
            g_gameState.chars[id].currentHp = i == 2 ? g_battleChars.chars[i].maxHp / 8 : g_battleChars.chars[i].maxHp;
        }
    }
    port_scenario_set(g_gameState.gfs, sizeof g_gameState.gfs);
    port_scenario_set(g_gameState.chars, sizeof g_gameState.chars);
    port_scenario_set(g_gameState.mainData.itemSlots, sizeof g_gameState.mainData.itemSlots);
    port_scenario_set(&g_gameState.mainData.limitBreaks, sizeof g_gameState.mainData.limitBreaks);
    port_scenario_set(&g_battleChars, sizeof g_battleChars);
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
    if (port_scenario.dream == 1) {
        port_scenario_dream();
    }
    port_scenario_members(port_scenario.members);
    if (port_scenario.cards != PORT_SCENARIO_UNSET) {
        int i;
        for (i = 0; i < TRIPLE_TRIAD_COMMON_CARD_COUNT; i++) {
            g_gameState.cards.cards[i] = 0x80 | port_scenario.cards; /* seen before, and how many */
        }
        port_scenario_set(g_gameState.cards.cards, sizeof g_gameState.cards.cards);
    }
    if (port_scenario.seed_rank != PORT_SCENARIO_UNSET) {
        PORT_SCENARIO_SET(g_gameState.fieldVars.seedExp, port_scenario.seed_rank * 100);
        PORT_SCENARIO_SET(D_80083756, 1);
    }
    if (port_scenario.kit == 4) {
        port_scenario_equip_all(port_scenario.level != PORT_SCENARIO_UNSET ? port_scenario.level : 40,
                                port_scenario.seed != PORT_SCENARIO_UNSET ? port_scenario.seed : 0);
    } else if (port_scenario.kit != PORT_SCENARIO_UNSET) {
        int i;
        for (i = 0; i < 3; i++) {
            port_scenario_equip(i);
        }
        for (i = 0; i < 8; i++) { /* the first items: potions and other medicine */
            g_gameState.mainData.itemSlots[i].id = i + 1;
            g_gameState.mainData.itemSlots[i].count = 20;
        }
        port_scenario_set(g_gameState.mainData.itemSlots, sizeof g_gameState.mainData.itemSlots);
    }
    if (port_scenario.abilities == 1) {
        port_scenario_abilities();
    }
    if (port_scenario.atb_wait != PORT_SCENARIO_UNSET) {
        PORT_SCENARIO_SET(g_gameState.config.flags, (g_gameState.config.flags & ~CONFIG_ATB) | (port_scenario.atb_wait ? CONFIG_ATB : 0));
    }
    PORT_SCENARIO_SET(*(u16 *)((u8 *)&g_gameState.fieldVars + 256), port_scenario.var256);
    port_scenario_vars((u8 *)&g_gameState + GAMESTATE_MISC3_OFFSET);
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
