#ifndef EFFECT_EFFECT_137_H
#define EFFECT_EFFECT_137_H

#include "common.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x00 */ s32 unk0; // size of unk8 in bytes
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8[1]; // variable length
} func_801A106C_arg0_unk0;

typedef struct {
    /** 0x00 */ func_801A106C_arg0_unk0 *unk0;
    /** 0x04 */ u8 pad4[0x18 - 0x4];
    /** 0x18 */ s32 *unk18;
    /** 0x1C */ s32 *unk1C;
    /** 0x20 */ u8 pad20[0x54 - 0x20];
} func_801A106C_arg0;

void func_801A0020(s32 arg0, s32 arg1, SVECTOR *arg2);

u8 *func_801A106C(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);

#endif /* EFFECT_EFFECT_137_H */
