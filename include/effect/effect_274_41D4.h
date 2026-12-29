#ifndef EFFECT_EFFECT_274_41D4_H
#define EFFECT_EFFECT_274_41D4_H

#include "common.h"
#include "effect.h"
#include "effect/lib/emit.h"

extern void *D_801D3A58;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 pad8[0xC - 0x8];
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u8 pad10[0x12 - 0x10];
    /** 0x12 */ u16 unk12;
    /** 0x14 */ RECT unk14;
    /** 0x1C */ RECT unk1C;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ u8 pad2C[0x30 - 0x2C];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
} func_801A6EF4_arg0;

func_800B2A84_List *func_801A86F8(EffectAnimSet *arg0, s32 arg1, s32 arg2, s32 arg3);
u8 *func_801A4758(s32 arg0);
void *func_801A6934(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A6EF4(func_801A6EF4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

#endif /* EFFECT_EFFECT_274_41D4_H */
