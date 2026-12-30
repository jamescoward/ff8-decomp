#ifndef EFFECT_EFFECT_037_BE28_H
#define EFFECT_EFFECT_037_BE28_H

#include "common.h"
#include "psxsdk/libgte.h"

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
    /** 0x54 */ s16 unk54;
    /** 0x56 */ u8 pad56[0x58 - 0x56];
    /** 0x58 */ s16 unk58;
    /** 0x5A */ u8 pad5A[0x5E - 0x5A];
    /** 0x5E */ s16 unk5E;
} func_801ABF3C_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
} func_801ABE28_arg1;

void func_801ABE28(s32 *arg0, func_801ABE28_arg1 *arg1);

void func_801ABF3C(func_801ABF3C_arg0 *arg0);

#endif /* EFFECT_EFFECT_037_BE28_H */
