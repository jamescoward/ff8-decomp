#ifndef EFFECT_EFFECT_131_024C_H
#define EFFECT_EFFECT_131_024C_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ SVECTOR *unk8;
} func_801A0350_arg2;

extern void *D_801DB4E4;

void func_801A0350(s32 *pose, EffectPartPose *part, EffectDrawRequest *req);

#endif /* EFFECT_EFFECT_131_024C_H */
