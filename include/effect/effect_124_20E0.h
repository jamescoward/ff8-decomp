#ifndef EFFECT_EFFECT_124_20E0_H
#define EFFECT_EFFECT_124_20E0_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

// func_801A2398 reads its request as this record instead of an EffectDrawRequest: it
// starts with a vector where that one has two pointers. effectPoseWalk only passes it on.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ SVECTOR *unk1C;
} func_801A2398_arg2;

extern MATRIX D_801AFF8C;
extern void *D_801D0000;

void func_801A20E0(MATRIX *arg0, MATRIX *arg1);
void func_801A2398(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_124_20E0_H */
