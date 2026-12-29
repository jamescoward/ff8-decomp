#ifndef EFFECT_EFFECT_286_2990_H
#define EFFECT_EFFECT_286_2990_H

#include "common.h"
#include "effect/lib/pose.h"

// func_801A2A94 reads its request as this record instead of an EffectDrawRequest: it starts with a whole matrix, not a
// pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ SVECTOR *unk24;
} func_801A2A94_arg2; /* 0x28 */

void func_801A2A94(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_286_2990_H */
