#ifndef EFFECT_EFFECT_100_CADC_H
#define EFFECT_EFFECT_100_CADC_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"

void func_801A38B4(EffectEntity *entity);

typedef struct {
    /** 0x000 */ u8 *unk0[32];
    /** 0x080 */ u8 *unk80[32];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x168 - 0x166];
    /** 0x168 */ s16 unk168;
    /** 0x16A */ u8 unk16A;
} D_801CE26C_Struct;

extern D_801CE26C_Struct *D_801CE26C;

extern func_800B2A84_List D_801CF3F0;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801CE270_Struct;

extern D_801CE270_Struct *D_801CE270;

extern u8 D_801A4EA8[];

extern s32 D_801CE0E4;

extern func_800B2A84_List D_801D3A00;

// func_8019CC70 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_8019CC70_arg2;

extern SVECTOR D_801CF400[];

extern func_800B2A84_List D_801D4F10;

void func_801A38BC(EffectEntity *entity);

extern u8 *D_801CE0F0;

extern func_800B2A84_List D_801CE430;

extern func_800B2A84_List D_801CE2E0;

extern func_800B2A84_List D_801D30E0;

extern func_800B2A84_List D_801D3770;

extern func_800B2A84_List D_801CE6C0;

extern u8 *D_801CF198;

extern u8 *D_801CF1A0;

extern u8 *D_801CF19C;

extern u8 *D_801CF1A4;

extern s32 D_801CF194;

s32 func_801A4010(EffectEntity *entity);

#endif /* EFFECT_EFFECT_100_CADC_H */
