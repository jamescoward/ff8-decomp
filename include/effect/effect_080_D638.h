#ifndef EFFECT_EFFECT_080_D638_H
#define EFFECT_EFFECT_080_D638_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"

void func_801B27E8(EffectEntity *entity);

extern func_800B2A84_List D_801DB5D8;

extern u8 D_801B3ABC[];

extern BattleSpriteAnim D_801B36E0;

extern func_800B2A84_List D_801DE618;

// func_801AC900 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801AC900_arg2;

extern SVECTOR D_801DB5E8[];

extern func_800B2A84_List D_801DEC28;

extern u8 *D_801DA768;

extern s16 D_801D5688;

extern s16 D_801D568A;

void func_801B27F0(EffectEntity *entity);

extern func_800B2A84_List D_801DA8B8;

extern func_800B2A84_List D_801DE1F8;

extern func_800B2A84_List D_801DE4C8;

extern func_800B2A84_List D_801DAB48;

extern u8 *D_801DB380;

extern u8 *D_801DB388;

extern u8 *D_801DB384;

extern u8 *D_801DB38C;

extern s32 D_801DB37C;

s32 func_801B2DA4(EffectEntity *entity);

#endif /* EFFECT_EFFECT_080_D638_H */
