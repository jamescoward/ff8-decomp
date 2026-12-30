#ifndef EFFECT_EFFECT_285_2990_H
#define EFFECT_EFFECT_285_2990_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

// func_801A2BB8 reads its request as this record instead of an EffectDrawRequest: it starts with a position, not a
// pointer to a matrix.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ SVECTOR *unkC;
} func_801A2BB8_arg2;

void func_801A2990(MATRIX *arg0, MATRIX *arg1);

void func_801A2BB8(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_285_2990_H */
