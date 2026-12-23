#ifndef EFFECT_EFFECT_123_024C_H
#define EFFECT_EFFECT_123_024C_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ SVECTOR *unk30;
} func_801A0474_arg2;

void func_801A024C(MATRIX *arg0, MATRIX *arg1);

void func_801A0474(s32 *arg0, EffectPartPose *arg1, func_801A0474_arg2 *arg2);

#endif /* EFFECT_EFFECT_123_024C_H */
