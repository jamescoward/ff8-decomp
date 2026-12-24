#ifndef EFFECT_EFFECT_136_20E0_H
#define EFFECT_EFFECT_136_20E0_H

#include "effect/lib/pose.h"

// func_801A2398 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ SVECTOR *unk28;
} func_801A2398_arg2;

extern MATRIX D_801AB204;

void func_801A2398(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif
