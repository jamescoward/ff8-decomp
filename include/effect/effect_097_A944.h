#ifndef EFFECT_EFFECT_097_A944_H
#define EFFECT_EFFECT_097_A944_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x000 */ u8 pad0[0x100];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801C9EF8_Struct;

extern D_801C9EF8_Struct *D_801C9EF8;

void func_8019FB74(EffectEntity *entity);

extern func_800B2A84_List D_801CAB4C;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801C9EFC_Struct;

extern D_801C9EFC_Struct *D_801C9EFC;

extern u8 D_801A0D00[];

extern s32 D_801C9D70;

extern func_800B2A84_List D_801CEC2C;

// func_8019AAD8 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_8019AAD8_arg2;

extern SVECTOR D_801CAB5C[];

extern func_800B2A84_List D_801D013C;

void func_8019FB7C(EffectEntity *entity);

extern u8 *D_801C9D7C;

extern func_800B2A84_List D_801CA0BC;

extern func_800B2A84_List D_801C9F6C;

extern func_800B2A84_List D_801CEADC;

extern MATRIX *D_801C9D74;

extern u8 *D_801CA8F4;

extern u8 *D_801CA8FC;

extern u8 *D_801CA8F8;

extern u8 *D_801CA900;

extern s32 D_801CA8F0;

s32 func_801A0148(EffectEntity *entity);

#endif /* EFFECT_EFFECT_097_A944_H */
