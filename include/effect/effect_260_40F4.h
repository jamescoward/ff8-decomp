#ifndef EFFECT_EFFECT_260_40F4_H
#define EFFECT_EFFECT_260_40F4_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

// func_801A443C reads its request as this record instead of an EffectDrawRequest: it
// starts with a vector where that one has two pointers. effectPoseWalk only passes it on.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u8 *unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ SVECTOR *unk10;
} func_801A443C_arg2;

extern void *D_801BA854;
extern void *D_801BA858;
extern MATRIX D_801BA900;

void func_801A40F4(MATRIX *arg0, MATRIX *arg1);
void func_801A443C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_260_40F4_H */
