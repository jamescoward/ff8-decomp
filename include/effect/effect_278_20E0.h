#ifndef EFFECT_EFFECT_278_20E0_H
#define EFFECT_EFFECT_278_20E0_H

#include "effect.h"
#include "effect/lib/pose.h"

// func_801A2274 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ SVECTOR *unk24;
} func_801A2274_arg2;

extern void *D_801B8C0C;

func_800B2A84_List *func_801A7DB8(EffectAnimSet *arg0);
void func_801A2274(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif
