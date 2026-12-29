#ifndef EFFECT_EFFECT_014_1EF4_H
#define EFFECT_EFFECT_014_1EF4_H

#include "common.h"
#include "effect/lib/emit.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/lib/particle.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
} func_801A5718_arg0;

void func_801A55AC(func_801A5718_arg0 *arg0, MATRIX *arg1);

EffectTri *func_801A5228(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

extern s32 D_801DDFFC;

#endif /* EFFECT_EFFECT_014_1EF4_H */
