#ifndef EFFECT_EFFECT_079_C6E4_H
#define EFFECT_EFFECT_079_C6E4_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"

void func_801B2870(EffectEntity *entity);

void func_801B29D4(EffectEntity *entity);

void func_801B204C(EffectEntity *entity);

void func_801B20BC(EffectEntity *entity);

void func_801B1D04(EffectEntity *entity);

void func_801B1E00(EffectEntity *entity);

void func_801B1F08(EffectEntity *entity);

void func_801B1FC4(EffectEntity *entity);

void func_801B2124(EffectEntity *entity);

void func_801B21EC(EffectEntity *entity);

void func_801B22E0(EffectEntity *entity);

void func_801B23E4(EffectEntity *entity);

typedef struct {
    /** 0x000 */ u8 *unk0[32];
    /** 0x080 */ u8 *unk80[32];
    /** 0x100 */ u8 *unk100;
    /** 0x104 */ u8 *unk104[4];
    /** 0x114 */ u8 *unk114[4];
    /** 0x124 */ u8 *unk124[8];
    /** 0x144 */ u8 *unk144[8];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ s16 unk166;
    /** 0x168 */ s16 unk168;
    /** 0x16A */ u8 unk16A;
} D_801DE2D8_Struct;

extern D_801DE2D8_Struct D_801DE16C;

extern D_801DE2D8_Struct *D_801DE2D8;

extern func_800B2A84_List D_801DF1BC;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x8 - 0x6];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801DE2DC_Struct;

extern D_801DE2DC_Struct D_801DE0D8[];

extern D_801DE2DC_Struct *D_801DE2DC;

extern u8 D_801B4C8C[];

extern s32 D_801DE150;

extern BattleSpriteAnim D_801B3BF0;

extern BattleSpriteAnim D_801B38CC;

extern BattleSpriteAnim D_801B3B14;

extern func_800B2A84_List D_801E3C1C;

extern SVECTOR D_801DF1CC[];

extern func_800B2A84_List D_801E472C;

extern s16 D_801DE148;

extern s16 D_801DE14A;

void func_801B29DC(EffectEntity *entity);

extern u8 *D_801DE15C;

extern func_800B2A84_List D_801DE49C;

extern func_800B2A84_List D_801DE34C;

extern func_800B2A84_List D_801E37FC;

extern func_800B2A84_List D_801E3ACC;

extern func_800B2A84_List D_801DE72C;

extern u8 *D_801DEF64;

extern u8 *D_801DEF6C;

extern u8 *D_801DEF68;

extern u8 *D_801DEF70;

extern s32 D_801DEF60;

s32 func_801B30A4(EffectEntity *entity);

extern u8 D_801B36A0[];

extern u8 D_801B37F0[];

#endif /* EFFECT_EFFECT_079_C6E4_H */
