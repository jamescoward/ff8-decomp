#ifndef EFFECT_EFFECT_013_4570_H
#define EFFECT_EFFECT_013_4570_H

#include "common.h"
#include "effect.h"

// EffectEntity has SVECTORs at 0x30, 0x38 and 0x40, but this function uses 0x30 as a VECTOR, 0x40 as a colour and 0x44 as an SVECTOR.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR pos;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ u8 pad52[0x54 - 0x52];
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
} func_801A4570_arg0;

void func_801A4570(func_801A4570_arg0 *arg0);

void func_801A4690(s32 *arg0);

void func_801A482C(s32 *arg0, s32 *arg1, s16 arg2);

#endif /* EFFECT_EFFECT_013_4570_H */
