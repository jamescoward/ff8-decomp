#ifndef EFFECT_EFFECT_122_20E0_H
#define EFFECT_EFFECT_122_20E0_H

#include "effect.h"
#include "effect/lib/pose.h"

// func_801A21E4 reads its request as this record instead of an EffectDrawRequest: it
// starts with a vector where that one has two pointers. effectPoseWalk only passes it on.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ SVECTOR *unkC;
} func_801A21E4_arg2;

void func_801A21E4(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_122_20E0_H */
