#ifndef EFFECT_EFFECT_322_247C_H
#define EFFECT_EFFECT_322_247C_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ SVECTOR *unkC;
} func_801A2610_arg2;

void func_801A2610(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_322_247C_H */
