#ifndef EFFECT_EFFECT_032_1B9C_H
#define EFFECT_EFFECT_032_1B9C_H

#include "common.h"
#include "effect/lib/pose.h"

// func_801A1CA0 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801A1CA0_arg2;

void func_801A1CA0(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_032_1B9C_H */
