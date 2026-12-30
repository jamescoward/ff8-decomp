#ifndef EFFECT_EFFECT_345_1EF4_H
#define EFFECT_EFFECT_345_1EF4_H

#include "common.h"
#include "effect/lib/emit.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
} func_801A5718_arg0;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u32 *unk4;
    /** 0x08 */ EffectPrimColor unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s32 *unk2C;
    /** 0x30 */ u8 pad30[0x68 - 0x30];
} func_801A5228_arg0;

EffectTri *func_801A5228(func_801A5228_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

extern s32 D_801DDFC4;

void func_801A55AC(func_801A5718_arg0 *arg0, MATRIX *arg1);

#endif /* EFFECT_EFFECT_345_1EF4_H */
