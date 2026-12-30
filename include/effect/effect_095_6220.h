#ifndef EFFECT_EFFECT_095_6220_H
#define EFFECT_EFFECT_095_6220_H

#include "common.h"
#include "psxsdk/libgte.h"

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
    /** 0x52 */ s16 unk52;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
} func_80196220_arg0;

void func_80196220(func_80196220_arg0 *arg0);

void func_80196340(func_80196220_arg0 *arg0);

#endif /* EFFECT_EFFECT_095_6220_H */
