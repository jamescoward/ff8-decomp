#ifndef EFFECT_EFFECT_137_H
#define EFFECT_EFFECT_137_H

#include "common.h"
#include "effect.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x00 */ s32 unk0; // size of unk8 in bytes
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8[1]; // variable length
} func_801A106C_arg0_unk0;

typedef struct {
    /** 0x00 */ func_801A106C_arg0_unk0 *unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x8 - 0x6];
    /** 0x08 */ RECT unk8;
    /** 0x10 */ RECT unk10;
    /** 0x18 */ s32 *unk18;
    /** 0x1C */ s32 *unk1C;
    /** 0x20 */ u8 pad20[0x28 - 0x20];
    /** 0x28 */ s32 unk28;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ u8 pad30[0x54 - 0x30];
} func_801A106C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A00A8_arg0; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ SVECTOR unk24;
} func_801A01B8_arg0; /* 0x2C */

void func_801A0020(s32 arg0, s32 arg1, SVECTOR *arg2);

s32 func_801A00A8(func_801A00A8_arg0 *arg0);

s32 func_801A01B8(func_801A01B8_arg0 *arg0);

u8 *func_801A106C(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);

#endif /* EFFECT_EFFECT_137_H */
