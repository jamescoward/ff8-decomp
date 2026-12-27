#ifndef EFFECT_EFFECT_106_H
#define EFFECT_EFFECT_106_H

#include "common.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ CVECTOR unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ RECT unk10;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ SVECTOR unk38;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ SVECTOR unk48;
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ u8 pad58[0x4];
    /** 0x5C */ s16 unk5C;
    /** 0x5E */ s16 unk5E;
} func_801A146C_arg0;

void *func_801A146C(func_801A146C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

#endif /* EFFECT_EFFECT_106_H */
