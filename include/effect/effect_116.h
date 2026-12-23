#ifndef EFFECT_EFFECT_116_H
#define EFFECT_EFFECT_116_H

#include "common.h"
#include "psxsdk/libgpu.h"
#include "effect/lib/emit.h"

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B364C_Entry;

#define D_801B364C_UNK8_COUNT 8

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B364C_Entry unk8[D_801B364C_UNK8_COUNT];
} D_801B364C_Struct; /* 0x48 */

// Callers pass the same memory to func_801A1C88 as an EffectPrimBuild, whose cursor at 0x20 overlaps unk1C here.
typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u32 *unk4;
    /** 0x08 */ EffectPrimColor unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u8 pad10[0x12 - 0x10];
    /** 0x12 */ u16 unk12;
    /** 0x14 */ RECT unk14;
    /** 0x1C */ RECT unk1C;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ u32 unk34;
    /** 0x38 */ u8 pad38[0x58 - 0x38];
} func_80190FC0_arg0; /* 0x58 */

extern s32 D_8019B3C8;

void func_80190060(D_801B364C_Struct *arg0);

void func_801901C0(s16 arg0, u8 *arg1, s16 arg2);

void func_801901F8(void);

s32 func_801902A4(void);

void func_801904B0(void);

void func_8019054C(void);

EffectTri *func_80190FC0(func_80190FC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

#endif /* EFFECT_EFFECT_116_H */
