#ifndef EFFECT_EFFECT_226_20E0_H
#define EFFECT_EFFECT_226_20E0_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

// func_801A2398 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ SVECTOR *unk24;
} func_801A2398_arg2;

extern void *D_801A722C;
extern MATRIX D_801A7234;

void func_801A20E0(MATRIX *arg0, MATRIX *arg1);
void func_801A2398(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_226_20E0_H */
