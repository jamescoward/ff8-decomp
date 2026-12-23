#ifndef EFFECT_EFFECT_288_20E0_H
#define EFFECT_EFFECT_288_20E0_H

#include "effect/lib/pose.h"

// func_801A2274 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ SVECTOR *unk34;
} func_801A2274_arg2;

extern void *D_801A80B0;

void func_801A2274(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif
