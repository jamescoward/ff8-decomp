#ifndef EFFECT_EFFECT_090_6E64_H
#define EFFECT_EFFECT_090_6E64_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"

void func_8019D1E0(EffectEntity *entity);

typedef struct {
    /** 0x000 */ u8 pad0[0x100];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801A5E34_Struct;

extern D_801A5E34_Struct *D_801A5E34;

extern func_800B2A84_List D_801A6278;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801A5E38_Struct;

extern D_801A5E38_Struct *D_801A5E38;

extern u8 D_801CEDC0[];

extern s32 D_801A5CB4;

// func_80196F68 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_80196F68_arg2;

extern SVECTOR D_801A6288[];

extern func_800B2A84_List D_801ABA98;

void func_8019D1E8(EffectEntity *entity);

extern s16 D_8019E298;

extern s16 D_8019E29A;

extern func_800B2A84_List D_801A5FF8;

extern func_800B2A84_List D_801A5EA8;

extern func_800B2A84_List D_801AB048;

extern func_800B2A84_List D_801AAEE8;

extern u8 *D_801A5CBC;

extern MATRIX *D_801A5CB8;

extern u8 *D_801A6020;

extern u8 *D_801A6028;

extern u8 *D_801A6024;

extern u8 *D_801A602C;

s32 func_8019D70C(EffectEntity *entity);

#endif /* EFFECT_EFFECT_090_6E64_H */
