#ifndef EFFECT_EFFECT_091_5140_H
#define EFFECT_EFFECT_091_5140_H

#include "common.h"
#include "effect.h"
#include "effect/lib/emit.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/lib/particle.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ EffectPrimColor unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ SVECTOR unk54[2];
    /** 0x64 */ u8 pad64[0x74 - 0x64];
    /** 0x74 */ SVECTOR unk74[2];
} func_801B0990_arg0;

void func_801A5298(func_801B0990_arg0 *arg0);

#endif /* EFFECT_EFFECT_091_5140_H */
