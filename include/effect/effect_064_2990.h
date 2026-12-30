#ifndef EFFECT_EFFECT_064_2990_H
#define EFFECT_EFFECT_064_2990_H

#include "common.h"
#include "effect.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ u8 *unk30;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ u16 unk36;
    /** 0x38 */ SVECTOR unk38;
    /** 0x40 */ SVECTOR *unk40;
} func_801A2B24_arg2;

void func_801A2B24(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_064_2990_H */
