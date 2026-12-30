#ifndef EFFECT_EFFECT_137_31DC_H
#define EFFECT_EFFECT_137_31DC_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

// func_801A3370 reads its request as this record instead of an EffectDrawRequest: it starts with a whole matrix, not a
// pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ SVECTOR *unk28;
} func_801A3370_arg2; /* 0x2C */

void func_801A3370(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_137_31DC_H */
