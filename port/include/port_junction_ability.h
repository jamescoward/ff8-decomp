/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * What an ability does to the numbers, HP+20% for one, while the hand is on it in the junction menu's list: the upper screen shows that as it
 * does for a spell. In the original the numbers only change once the ability is on. The build includes this in its copy of
 * src/menu/menujnc2/menujnc2.c (port/config/patches.txt).
 *
 * The ability is put on as assignJunctionSlot would do it, the game works its numbers out, and everything is put back. Pointing at one that is
 * in this slot already takes it off, as confirming would.
 */
#ifndef PORT_JUNCTION_ABILITY_H
#define PORT_JUNCTION_ABILITY_H

#include "port_junction_sets.h"

#define PORT_JNC_LISTED(state) ((state) >= 0x1C && (state) <= 0x20) /* the hand is in the list, or a page of it turns */

static void port_junction_choose(u8 *slots, s32 slot, s32 ability) {
    const s32 there = slots[slot];
    s32 i;
    for (i = 0; i < 4; i++) {
        if (slots[i] == ability) {
            slots[i] = 0;
        }
    }
    if (there != ability) {
        slots[slot] = ability;
    }
}

/* Once for each picture of the menu, before its numbers are shown. */
static void port_junction_try_ability(const JunctionMenuCtx *ctx) {
    static PortSetsState before;
    static struct {
        s32 there, who, slot, ability;
    } was;
    const s32 index = ctx->statByte[ctx->unk56], slot = ctx->unk5E, who = ctx->charIdx;
    s32 ability = 0;
    if (PORT_JNC_LISTED(ctx->state) && port_extras_there() && port_upper_shows()) {
        ability = index >= ctx->unk57 ? 0 : slot < PORT_JNC_COMMANDS ? D_801EEF10[index * 2] : D_801EEF40[index * 2];
    }
    if (!ability && !was.there) {
        return;
    }
    if (ability && was.there && was.who == who && was.slot == slot && was.ability == ability) {
        return;
    }
    port_sets_save(&before);
    if (ability) {
        if (slot < PORT_JNC_COMMANDS) {
            port_junction_choose(g_gameState.chars[who].commands, slot, ability);
        } else {
            port_junction_choose(g_gameState.chars[who].abilities, slot - PORT_JNC_COMMANDS, ability);
        }
    }
    previewJunctionChange(who, -1, -1, -1);
    port_sets_restore(&before);
    was.there = ability != 0;
    was.who = who;
    was.slot = slot;
    was.ability = ability;
}

#endif
