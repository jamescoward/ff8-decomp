#ifndef BATTLE_BC_OBJECT13_H
#define BATTLE_BC_OBJECT13_H

#include "common.h"
#include "psxsdk/libgte.h"

void func_800C42DC(void);

s32 func_800C42FC(void);

void func_800C45FC(void);

void func_800C3C00(void);
/**
 * @file
 * @brief Battle sound sequences.
 */

/** @brief Publish the two tables inside @p base for the sequencer to read. */
void func_800C3BBC(u8 *base);

void func_800C3BE0(u8 *base);

/** @brief Queue the AKAO sequence at @p sequence for playback. */
void func_800C4764(u8 *sequence, s32 arg1, s32 arg2);

void func_800C4784(u8 *sequence, s32 arg1, SVECTOR *arg2);

u8 *func_800C2CBC(u8 *arg0, s32 (*arg1)(s32, u8 **), s32 (*arg2)(s16), void (*arg3)(s16, s32));

s32 func_800C2C28(u8 *arg0);

void func_800C434C(u32 *a0, u8 *a1);

s32 func_800C438C(SVECTOR *v);

void func_800C4864(struct BattleEffectSlot *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_800C4900(s32 a0, s32 a1, s32 a2);

void func_800C4920(s32 a0, s32 a1, SVECTOR *a2);

void func_800C49A8(u8 *a0, u8 *a1);

void func_800C4A00(s32 a0, s32 a1, s32 a2);

void func_800C48A8(struct BattleEffectSlot *arg0, s32 arg1, s32 arg2, SVECTOR *arg3);

/** @brief Reset @p slot when its entity's flags call for it. */
s32 func_800C2BD0(struct BattleEffectSlot *slot, s32 arg1);

void func_800C2B88(struct BattleEffectSlot *arg0, s32 arg1);

u8 *func_800C4228(struct BattleEffectSlot *arg0, s32 arg1, s32 arg2, u8 *arg3);

void func_800C3B6C(void);

void func_800C3568(struct BattleEffectSlot *arg0, u8 arg1, SVECTOR *arg2, s32 arg3);

extern u8 D_800F1B7C;

void func_800C3518(struct BattleEffectSlot *a0, s32 a1);

void func_800C3DD4(struct BattleEffectSlot *a0, struct BattleEffectSlot *a1, s32 a2, s32 a3, s32 a4);

void func_800C3E64(struct BattleEffectSlot *a0, struct BattleEffectSlot *a1, s32 a2, s32 a3, s32 a4, s32 a5);

void func_800C3F88(s32 a0, s32 a1, s32 a2);

void func_800C40B4(struct BattleEffectSlot *a0, struct BattleEffectSlot *a1, s32 a2);

void func_800C3704(void);
void func_800C47CC(s32 a0, s32 a1, s32 a2, s32 a3);

#endif /* BATTLE_BC_OBJECT13_H */
