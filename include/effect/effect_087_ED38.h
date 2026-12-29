#ifndef EFFECT_EFFECT_087_ED38_H
#define EFFECT_EFFECT_087_ED38_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"

void func_801B6064(EffectEntity *entity);

typedef struct {
    /** 0x000 */ u8 pad0[0x100];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801E9928_Struct;

extern D_801E9928_Struct *D_801E9928;

extern func_800B2A84_List D_801EAAAC;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801E992C_Struct;

extern D_801E992C_Struct *D_801E992C;

extern u8 D_801BA1A0[];

extern s32 D_801E97A0;

extern BattleSpriteAnim D_801B6D48;

// func_801AEE3C reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801AEE3C_arg2;

extern SVECTOR D_801EAABC[];

extern s16 D_801E321C;

extern s16 D_801E321E;

void func_801B606C(EffectEntity *entity);

extern u8 *D_801E97AC;

extern func_800B2A84_List D_801E9AEC;

extern func_800B2A84_List D_801E999C;

extern func_800B2A84_List D_801EFC5C;

extern func_800B2A84_List D_801ECB3C;

extern func_800B2A84_List D_801EFACC;

extern func_800B2A84_List D_801F0A9C;

extern func_800B2A84_List D_801E9D7C;

extern u8 *D_801EA854;

extern u8 *D_801EA85C;

extern u8 *D_801EA858;

extern u8 *D_801EA860;

s32 func_801B650C(EffectEntity *entity);

#endif /* EFFECT_EFFECT_087_ED38_H */
