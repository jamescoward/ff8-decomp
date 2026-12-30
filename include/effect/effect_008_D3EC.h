#ifndef EFFECT_EFFECT_008_D3EC_H
#define EFFECT_EFFECT_008_D3EC_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"
#include "battle/bc_object15.h"

void func_801B2D8C(EffectEntity *entity);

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
} D_801E2888_Struct;

extern D_801E2888_Struct *D_801E2888;

extern func_800B2A84_List D_801E322C;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801E288C_Struct;

extern D_801E288C_Struct *D_801E288C;

extern D_801E288C_Struct D_801DE6AC[];

extern D_801E2888_Struct D_801E271C;

extern u8 D_801B5610[];

extern s32 D_801E2700;

extern u8 *D_801E270C;

extern func_800B2A84_List D_801E660C;

// func_801AD580 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801AD580_arg2;

extern SVECTOR D_801E323C[];

extern BattleSpriteAnim D_801B3934;

extern s16 D_801DE71C;

extern s16 D_801DE71E;

void func_801B2D94(EffectEntity *entity);

extern func_800B2A84_List D_801E2A4C;

extern func_800B2A84_List D_801E28FC;

extern func_800B2A84_List D_801E61EC;

extern func_800B2A84_List D_801E64BC;

extern func_800B2A84_List D_801E732C;

extern func_800B2A84_List D_801E2CDC;

extern u8 *D_801E2FD4;

extern u8 *D_801E2FDC;

extern u8 *D_801E2FD8;

extern u8 *D_801E2FE0;

s32 func_801B3348(EffectEntity *entity);

extern u8 D_801B3770[];

#endif /* EFFECT_EFFECT_008_D3EC_H */
