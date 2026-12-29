#ifndef EFFECT_EFFECT_274_2118_H
#define EFFECT_EFFECT_274_2118_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

// func_801A23D0 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ SVECTOR *unk28;
} func_801A23D0_arg2;

void func_801A2118(MATRIX *arg0, MATRIX *arg1);

void func_801A23D0(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_274_2118_H */
