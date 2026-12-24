#ifndef EFFECT_EFFECT_070_40F4_H
#define EFFECT_EFFECT_070_40F4_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

// func_801A443C reads its request as this record instead of an EffectDrawRequest: it
// starts with a vector where that one has two pointers. effectPoseWalk only passes it on.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ u8 *unk18;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u8 pad1E[0x2];
    /** 0x20 */ SVECTOR *unk20;
} func_801A443C_arg2;

extern void *D_801B8C14;
extern MATRIX D_801B8CBC;

void func_801A40F4(MATRIX *arg0, MATRIX *arg1);
void func_801A443C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_070_40F4_H */
