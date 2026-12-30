#ifndef EFFECT_EFFECT_004_33F0_H
#define EFFECT_EFFECT_004_33F0_H

#include "common.h"
#include "effect.h"
#include "effect/lib/particle.h"

// This task has its own layout from 0x40 on, where EffectEntity has other fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x38 - 0x24];
    /** 0x38 */ SVECTOR unk38;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ s16 unk4E;
} func_801A33F0_task; /* 0x50 */

s32 func_801A33F0(EffectEntity *entity);

void func_801A3760(EffectEntity *entity);

void func_801A385C(EffectPointSet *arg0, EffectPointSet *arg1, EffectPointSet *arg2, s16 arg3);

#endif /* EFFECT_EFFECT_004_33F0_H */
