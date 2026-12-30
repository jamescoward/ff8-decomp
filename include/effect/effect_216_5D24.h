#ifndef EFFECT_EFFECT_216_5D24_H
#define EFFECT_EFFECT_216_5D24_H

#include "common.h"
#include "effect.h"
#include "effect/lib/pose.h"
#include "psxsdk/libgte.h"

void func_801A5D24(MATRIX *arg0, MATRIX *arg1);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2C */ SVECTOR *unk2C;
} func_801A5FDC_arg2; /* 0x30 */

void func_801A5FDC(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

extern MATRIX D_801C3C28;

#endif /* EFFECT_EFFECT_216_5D24_H */
