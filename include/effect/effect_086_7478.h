#ifndef EFFECT_EFFECT_086_7478_H
#define EFFECT_EFFECT_086_7478_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"

void func_801AD674(EffectEntity *entity);

typedef struct {
    /** 0x000 */ u8 pad0[0x100];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801E2820_Struct;

extern D_801E2820_Struct *D_801E2820;

extern func_800B2A84_List D_801E2EE4;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801E2824_Struct;

extern D_801E2824_Struct *D_801E2824;

extern u8 D_801B2938[];

extern s32 D_801E2698;

extern BattleSpriteAnim D_801AE204;

// func_801A757C reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801A757C_arg2;

extern SVECTOR D_801E2EF4[];

extern s16 D_801DBDA4;

extern s16 D_801DBDA6;

void func_801AD67C(EffectEntity *entity);

extern func_800B2A84_List D_801E29E4;

extern func_800B2A84_List D_801E2894;

extern func_800B2A84_List D_801E7854;

extern func_800B2A84_List D_801E5334;

extern func_800B2A84_List D_801E76E4;

extern func_800B2A84_List D_801E9244;

extern func_800B2A84_List D_801E2C74;

extern u8 *D_801E26A0;

extern MATRIX *D_801E269C;

extern u8 *D_801E2C8C;

extern u8 *D_801E2C94;

extern u8 *D_801E2C90;

extern u8 *D_801E2C98;

s32 func_801ADB30(EffectEntity *entity);

#endif /* EFFECT_EFFECT_086_7478_H */
