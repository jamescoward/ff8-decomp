#ifndef EFFECT_EFFECT_121_0AD8_H
#define EFFECT_EFFECT_121_0AD8_H

#include "effect.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ SVECTOR *unk8;
} func_801A0BDC_arg2;

void func_801A0BDC(s32 *pose, EffectPartPose *part, EffectDrawRequest *req);

#endif /* EFFECT_EFFECT_121_0AD8_H */
