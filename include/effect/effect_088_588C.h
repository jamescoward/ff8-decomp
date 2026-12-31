#ifndef EFFECT_EFFECT_088_588C_H
#define EFFECT_EFFECT_088_588C_H

#include "common.h"
#include "effect.h"
#include "effect/lib/particle.h"
#include "psxsdk/libgte.h"

void func_801A59E4(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ EffectPrimColor unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
} func_801A588C_arg0;

void func_801A588C(func_801A588C_arg0 *arg0);

#endif /* EFFECT_EFFECT_088_588C_H */
