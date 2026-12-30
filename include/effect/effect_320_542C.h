#ifndef EFFECT_EFFECT_320_542C_H
#define EFFECT_EFFECT_320_542C_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"

// func_801A55C0 reads its request as this record instead of an EffectDrawRequest: it starts with a whole matrix, not a
// pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ u8 *unk24;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ SVECTOR *unk2C;
} func_801A55C0_arg2; /* 0x30 */

void func_801A55C0(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_320_542C_H */
