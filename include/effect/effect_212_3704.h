#ifndef EFFECT_EFFECT_212_3704_H
#define EFFECT_EFFECT_212_3704_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

// func_801A39BC reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ u8 *unk24;
    /** 0x28 */ u8 *unk28;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ s16 unk30;
    /** 0x34 */ SVECTOR *unk34;
} func_801A39BC_arg2;

void func_801A39BC(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_212_3704_H */
