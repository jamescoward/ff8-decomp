#ifndef EFFECT_EFFECT_095_C708_H
#define EFFECT_EFFECT_095_C708_H

#include "common.h"
#include "effect.h"
#include "effect/lib/pose.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"

void func_801A6E9C(EffectEntity *entity);
void func_801A8050(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801A1788_arg1;

typedef struct {
    /** 0x000 */ u8 pad0[0x100];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x10C - 0x104];
    /** 0x10C */ s32 *unk10C;
    /** 0x110 */ u8 pad110[0x114 - 0x110];
    /** 0x114 */ func_801A1788_arg1 *unk114;
    /** 0x118 */ u8 pad118[0x128 - 0x118];
    /** 0x128 */ EffectPoseModel *unk128;
    /** 0x12C */ EffectPoseModel *unk12C;
    /** 0x130 */ EffectPoseModel *unk130;
    /** 0x134 */ EffectPoseModel *unk134;
    /** 0x138 */ EffectPoseModel *unk138;
    /** 0x13C */ EffectPoseModel *unk13C;
    /** 0x140 */ u8 pad140[0x144 - 0x140];
    /** 0x144 */ BattleSpriteAnim *unk144;
    /** 0x148 */ u8 pad148[0x164 - 0x148];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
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

typedef struct {
    /** 0x00 */ u8 pad0[0xE0];
    /** 0xE0 */ s16 unkE0;
} D_801C3288_Struct;

extern D_801C3288_Struct *D_801C3288;

extern EffectPoseModel D_801D4F64;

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

s32 func_801A8AF8(EffectEntity *entity);

#endif /* EFFECT_EFFECT_095_C708_H */
