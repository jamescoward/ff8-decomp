#ifndef BATTLE_BC_OBJECT19_H
#define BATTLE_BC_OBJECT19_H

#include "common.h"
#include "battle.h"

/**
 * @file
 * @brief Battle scratchpad control bits.
 */

BattleCommandArgument *func_800D8E88(s32 arg0);

/** @brief Set bit 14 of the scratchpad control halfword at @c 0x1F8003AE. */
void func_800D8A78(void);

/** @brief Set bit 13 of the scratchpad control halfword at @c 0x1F8003AE. */
void func_800D8A94(void);

#endif /* BATTLE_BC_OBJECT19_H */
