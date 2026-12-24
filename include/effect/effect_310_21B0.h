#ifndef EFFECT_EFFECT_310_21B0_H
#define EFFECT_EFFECT_310_21B0_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ SVECTOR *unk1C;
} func_801A22B4_arg2;

extern void *D_801A4CE0;

void func_801A22B4(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_310_21B0_H */
