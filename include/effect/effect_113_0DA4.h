#ifndef EFFECT_EFFECT_113_0DA4_H
#define EFFECT_EFFECT_113_0DA4_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u32 *unk8;
    /** 0x0C */ SVECTOR *unkC;
    /** 0x10 */ u8 pad10[0x30 - 0x10]; // The match needs the struct this large.
} func_801A0EA8_arg2;

extern void *D_801CA94C;

#define FUNC_801A0EA8_ARG2_UNK8_FLAG_10000000 0x10000000

void func_801A0EA8(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_113_0DA4_H */
