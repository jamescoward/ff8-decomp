#ifndef EFFECT_EFFECT_063_2990_H
#define EFFECT_EFFECT_063_2990_H

#include "common.h"
#include "effect.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ char *unk20;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ SVECTOR *unk30;
} func_801A2B24_arg2; /* 0x34 */

void func_801A2B24(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_063_2990_H */
