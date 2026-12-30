#ifndef EFFECT_EFFECT_069_2990_H
#define EFFECT_EFFECT_069_2990_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u8 *unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ SVECTOR *unk10;
} func_801A2BB8_arg2;

void func_801A2990(MATRIX *arg0, MATRIX *arg1);

void func_801A2BB8(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

extern void *D_801ADD40;

#endif /* EFFECT_EFFECT_069_2990_H */
