#ifndef EFFECT_EFFECT_060_D420_H
#define EFFECT_EFFECT_060_D420_H

#include "common.h"
#include "battle.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x20 - 0x10];
    /** 0x20 */ s32 unk20[D_800EF2D0_COUNT];
    /** 0x3C */ u8 pad3C[0x40 - 0x3C];
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ u8 pad4E[0x54 - 0x4E];
} D_801AF71C_Struct;

extern D_801AF71C_Struct *D_801AF71C;

void func_801AEEB4(EffectEntity *entity);

extern func_800B2A84_List D_801D92E0;

extern u8 D_801AFCC4[];

extern BattleSpriteAnim D_801AF804;

// func_801AC6E8 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801AC6E8_arg2;

extern SVECTOR D_801D92F0[];

extern func_800B2A84_List D_801DB6E0;

extern s16 D_801D86FC;

extern s16 D_801D86FE;

void func_801AEEBC(EffectEntity *entity);

extern u8 *D_801D8710;

extern func_800B2A84_List D_801D8860;

extern func_800B2A84_List D_801DB220;

extern func_800B2A84_List D_801D8AF0;

extern u8 *D_801D9088;

extern u8 *D_801D9090;

extern u8 *D_801D908C;

extern u8 *D_801D9094;

extern s32 D_801D9084;

s32 func_801AF3CC(EffectEntity *entity);

extern u8 D_801AF720[];

#endif /* EFFECT_EFFECT_060_D420_H */
