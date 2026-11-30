#ifndef BATTLE_BC_OBJECT14_H
#define BATTLE_BC_OBJECT14_H

#include "common.h"
#include "battle.h"

void func_800C65A8(void);

/**
 * @file
 * @brief Battle sound-effect callbacks.
 */

/** @brief Clear @c D_800F1B90 and register the callback with mode 1. */
void func_800C5304(s32 a0, s32 a1);

void func_800C550C(BattleEffectSlot *arg0, s32 arg1, s32 arg2);

s32 func_800C5A34(BattleEffectSlot *arg0, s32 arg1, s32 arg2);

s32 func_800C5A94(s32 arg0, s32 arg1);

void func_800C5BC8(BattleEffectSlot *arg0);

void func_800C5E68(BattleEffectSlot *arg0);

void func_800C6DEC(BattleEffectSlot *arg0, SVECTOR *arg1);

s32 func_800C63D4(BattleEffectSlot *arg0, s32 arg1);

/** @brief Look up a word from the @c D_800E662C array. */
s32 func_800C6B1C(s32 idx);

#endif /* BATTLE_BC_OBJECT14_H */
