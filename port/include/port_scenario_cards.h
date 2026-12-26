/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * A fixture's games of cards. The build includes this in its copies of the field's loop, src/field/fe_object1.c, and of
 * src/tripletriad/be_object1.c (port/config/patches.txt).
 */
#ifndef PORT_SCENARIO_CARDS_H
#define PORT_SCENARIO_CARDS_H

#include "gamestate.h"
#include "field.h"
#include "psxsdk/libetc.h"
#include "peripherals/gamepad.h"
#include "port_scenario.h"

/* card_game=1: Square starts a game with nobody there, as opHandler_CARDGAME does, with the numbers that the student in
 * Balamb Garden's hall gives it. */
static inline void port_scenario_card_game(void) {
    if (port_scenario.card_game == 1 && g_fieldContext.mode == FIELD_MODE_NONE && (GetNewlyPressedButtons(0, 0) & PADRleft)) {
        D_80082C90.encounterPtr = 0;
        D_80082C90.field_04 = 0;
        D_80082C90.field_05 = 203;
        D_80082C90.field_06 = 0;
        D_80082C90.field_07 = 1;
        D_80082C90.field_08 = 7;
        D_80082C90.field_09 = 20;
        g_fieldContext.counter = 0;
        g_fieldContext.mode = FIELD_MODE_CARD_GAME;
    }
}

/* card_rules= and card_trade=, in place of the opponent's. */
static inline void port_scenario_card_rules(void) {
    if (port_scenario.card_rules != PORT_SCENARIO_UNSET) {
        D_80082C90.encounterPtr = port_scenario.card_rules;
    }
    if (port_scenario.card_trade != PORT_SCENARIO_UNSET) {
        D_80082C90.field_04 = port_scenario.card_trade;
    }
}

#endif
