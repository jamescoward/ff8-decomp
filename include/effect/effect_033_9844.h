#ifndef EFFECT_EFFECT_033_9844_H
#define EFFECT_EFFECT_033_9844_H

#include "common.h"
#include "effect/lib/pose.h"

// func_801A9948 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x38 - 0x20];
    /** 0x38 */ CVECTOR unk38;
    /** 0x3C */ u8 pad3C[0x44 - 0x3C];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ s16 unk4E;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
    /** 0x58 */ u8 pad58[0x60 - 0x58];
} func_801A9948_arg2;

void func_801A9948(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_033_9844_H */
