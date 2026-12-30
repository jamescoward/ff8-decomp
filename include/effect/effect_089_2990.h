#ifndef EFFECT_EFFECT_089_2990_H
#define EFFECT_EFFECT_089_2990_H

#include "effect/lib/func_801A2ABC.h"
#include "effect/lib/pose.h"

// func_801A2A94 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ EffectTri *unk20;
    /** 0x24 */ s16 unk24;
    /** 0x28 */ SVECTOR *unk28;
} func_801A2A94_arg2; /* 0x2C */

void func_801A2A94(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_089_2990_H */
