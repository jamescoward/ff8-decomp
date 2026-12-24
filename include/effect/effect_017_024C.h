#ifndef EFFECT_EFFECT_017_024C_H
#define EFFECT_EFFECT_017_024C_H

#include "common.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ u32 *unk8;
    /** 0xC */ SVECTOR *unkC;
} func_801A0350_arg2;

#define FUNC_801A0350_ARG2_UNK8_FLAG_10000000 0x10000000

extern void *D_801C5088;

void func_801A0350(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_017_024C_H */
