#ifndef EFFECT_EFFECT_287_2D2C_H
#define EFFECT_EFFECT_287_2D2C_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

// func_801A2E30 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one. effectPoseWalk only passes it on.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ u8 unk22;
    /** 0x23 */ u8 unk23;
    /** 0x24 */ SVECTOR *unk24;
} func_801A2E30_arg2;

void func_801A2E30(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_287_2D2C_H */
