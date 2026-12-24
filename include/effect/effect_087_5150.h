#ifndef EFFECT_EFFECT_087_5150_H
#define EFFECT_EFFECT_087_5150_H

#include "common.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ EffectPrimColor unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
} func_801A5150_arg0;

void func_801A5150(func_801A5150_arg0 *arg0);

#endif /* EFFECT_EFFECT_087_5150_H */
