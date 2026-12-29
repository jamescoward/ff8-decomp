#ifndef EFFECT_EFFECT_034_35D4_H
#define EFFECT_EFFECT_034_35D4_H

#include "common.h"
#include "effect.h"
#include "effect/lib/pose.h"

// func_801A36D8 reads its request as this record instead of an EffectDrawRequest.
typedef struct {
    /** 0x00 */ u8 pad0[0x20];
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ u8 pad28[0x38 - 0x28];
    /** 0x38 */ CVECTOR unk38;
    /** 0x3C */ u8 pad3C[0x40 - 0x3C];
    /** 0x40 */ s32 unk40;
    /** 0x44 */ s32 unk44;
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ s16 unk4E;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
    /** 0x58 */ u8 pad58[0x60 - 0x58];
} func_801A36D8_arg2;

void func_801A36D8(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_034_35D4_H */
