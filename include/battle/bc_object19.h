#ifndef BATTLE_BC_OBJECT19_H
#define BATTLE_BC_OBJECT19_H

#include "common.h"
#include "battle.h"

/**
 * @file
 * @brief Battle scratchpad control bits.
 */

#define D_80102F38_COUNT 4

extern drawSlot D_80102F38[D_80102F38_COUNT];

BattleCommandArgument *func_800D8E88(s32 arg0);

BattleCommandArgument *func_800D6E8C(s32 arg0);

void func_800D6E98(s32 a0, s32 a1, s32 a2, BattleCommandArgument *(*a3)(s32));

void func_800D6F10(s32 a0, s32 a1, s32 a2, BattleCommandArgument *(*a3)(s32));

void func_800D8AB0(s32 a0, s32 a1, s32 a2, s32 a3);

void func_800D8EAC(s32 a0, s32 a1, s32 a2, s32 a3, BattleCommandArgument *(*a4)(s32));

void func_800D6AF4(s32 a0, s32 a1, s32 a2, BattleCommandArgument *(*a3)(s32));

/** @brief Set bit 14 of the scratchpad control halfword at @c 0x1F8003AE. */
void func_800D8A78(void);

/** @brief Set bit 13 of the scratchpad control halfword at @c 0x1F8003AE. */
void func_800D8A94(void);

void func_800D8F54(void);

#endif /* BATTLE_BC_OBJECT19_H */
