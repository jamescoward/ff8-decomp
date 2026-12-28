#ifndef EFFECT_EFFECT_111_02E0_H
#define EFFECT_EFFECT_111_02E0_H

#include "common.h"
#include "effect.h"
#include "effect/lib/pose.h"

// func_801A03E4 reads its request as this record instead of an EffectDrawRequest: it starts with a
// whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ SVECTOR *unk24;
} func_801A03E4_arg2;

#define FUNC_801A03E4_ARG2_UNK20_FLAG_10000000 0x10000000

extern void *D_801D772C;

void func_801A03E4(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_111_02E0_H */
