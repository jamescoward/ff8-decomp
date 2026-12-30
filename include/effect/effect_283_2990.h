#ifndef EFFECT_EFFECT_283_2990_H
#define EFFECT_EFFECT_283_2990_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

// func_801A2BB8 reads its request as this record instead of an EffectDrawRequest: it starts with a position, not a
// pointer to a matrix.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ SVECTOR *unk1C;
} func_801A2BB8_arg2;

void func_801A2BB8(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_283_2990_H */
