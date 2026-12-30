#ifndef EFFECT_EFFECT_095_C708_H
#define EFFECT_EFFECT_095_C708_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"

void func_801A6E9C(EffectEntity *entity);
void func_801A8050(EffectEntity *entity);

typedef struct {
    /** 0x000 */ u8 *unk0[32];
    /** 0x080 */ u8 *unk80[32];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ s16 unk166;
    /** 0x168 */ s16 unk168;
    /** 0x16A */ u8 unk16A;
} D_801C38AC_Struct;

extern D_801C38AC_Struct *D_801C38AC;

extern s32 D_801C3720;

extern func_800B2A84_List D_801C5D30;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801C38B0_Struct;

extern D_801C38B0_Struct *D_801C38B0;

extern u8 D_801A9EE0[];

extern s32 D_801C3724;

extern BattleSpriteAnim D_801A9B30;

extern func_800B2A84_List D_801D0A00;

// func_8019C80C reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_8019C80C_arg2;

extern SVECTOR D_801C5D40[];

void func_801A8058(EffectEntity *entity);

extern u8 *D_801C3730;

extern func_800B2A84_List D_801C3A70;

extern func_800B2A84_List D_801C3920;

extern func_800B2A84_List D_801D33B0;

extern func_800B2A84_List D_801CF130;

extern func_800B2A84_List D_801D08B0;

extern func_800B2A84_List D_801C3D00;

extern u8 *D_801C5AD8;

extern u8 *D_801C5AE0;

extern u8 *D_801C5ADC;

extern u8 *D_801C5AE4;

extern s32 D_801C5AD4;

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[2];
} D_801C3288_unk0;

typedef struct {
    /** 0x00 */ D_801C3288_unk0 unk0[4];
    /** 0x50 */ u8 pad50[0x5E - 0x50];
    /** 0x5E */ s16 unk5E;
    /** 0x60 */ u8 pad60[0xD8 - 0x60];
    /** 0xD8 */ s16 unkD8;
    /** 0xDA */ s16 unkDA;
    /** 0xDC */ u8 padDC[0xDE - 0xDC];
    /** 0xDE */ s16 unkDE;
    /** 0xE0 */ u8 padE0[0xE6 - 0xE0];
    /** 0xE6 */ s16 unkE6;
    /** 0xE8 */ u8 padE8[0xEC - 0xE8];
} D_801C3288_Struct;

extern D_801C3288_Struct *D_801C3288;

s32 func_801A8AF8(EffectEntity *entity);

#endif /* EFFECT_EFFECT_095_C708_H */
