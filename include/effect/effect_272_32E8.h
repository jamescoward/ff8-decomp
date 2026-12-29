#ifndef EFFECT_EFFECT_272_32E8_H
#define EFFECT_EFFECT_272_32E8_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

// func_801A35A0 reads its request as this record instead of an EffectDrawRequest.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s16 unk1C;
    /** 0x20 */ SVECTOR *unk20;
} func_801A35A0_arg2; /* 0x24 */

extern MATRIX D_801A9EC0;

extern void *D_801CA3FC;

void func_801A35A0(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

void func_801A32E8(MATRIX *arg0, MATRIX *arg1);

#endif /* EFFECT_EFFECT_272_32E8_H */
