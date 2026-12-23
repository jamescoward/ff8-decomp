#ifndef EFFECT_EFFECT_207_542C_H
#define EFFECT_EFFECT_207_542C_H

#include "common.h"
#include "effect/lib/pose.h"
#include "psxsdk/libgte.h"

// func_801A56E4 reads its request as this record instead of an EffectDrawRequest: it
// starts with a vector where that one has two pointers. effectPoseWalk only passes it on.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u8 *unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR *unk10;
} func_801A56E4_arg2;

void func_801A542C(MATRIX *arg0, MATRIX *arg1);
void func_801A56E4(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_207_542C_H */
