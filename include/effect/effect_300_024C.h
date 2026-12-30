#ifndef EFFECT_EFFECT_300_024C_H
#define EFFECT_EFFECT_300_024C_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ SVECTOR *unk18;
} func_801A0350_arg2;

void func_801A0350(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_300_024C_H */
