#ifndef EFFECT_EFFECT_117_H
#define EFFECT_EFFECT_117_H

#include "common.h"
#include "battle.h"

// A projected vertex: its screen position, its depth, which screen edges it is outside of and on which side of the level it is.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
} func_801A0020_arg1;

void func_801A0020(SVECTOR *arg0, func_801A0020_arg1 *arg1, s32 arg2, s32 arg3);
void *func_801A11B4(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3);
void func_801A1B20(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2, s32 arg3, s32 arg4);

#endif /* EFFECT_EFFECT_117_H */
