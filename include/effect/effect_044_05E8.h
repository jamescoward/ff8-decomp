#ifndef EFFECT_EFFECT_044_05E8_H
#define EFFECT_EFFECT_044_05E8_H

#include "common.h"
#include "effect.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ MATRIX m;
    /** 0x20 */ SVECTOR *unk20;
} func_801A06EC_arg2;

extern void *D_801B05FC;

void func_801A06EC(s32 *pose, EffectPartPose *part, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_044_05E8_H */
