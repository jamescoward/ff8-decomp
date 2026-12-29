#ifndef EFFECT_EFFECT_117_1EE4_H
#define EFFECT_EFFECT_117_1EE4_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ SVECTOR *unk18;
} func_801A219C_arg2;

void func_801A1EE4(MATRIX *arg0, MATRIX *arg1);
void func_801A219C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_117_1EE4_H */
