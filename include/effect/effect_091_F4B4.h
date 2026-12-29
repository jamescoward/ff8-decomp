#ifndef EFFECT_EFFECT_091_F4B4_H
#define EFFECT_EFFECT_091_F4B4_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"

void func_801B1BD4(EffectEntity *entity);

extern func_800B2A84_List D_801DFB98;

extern u8 D_801B2D54[];

extern BattleSpriteAnim D_801B25BC;

// func_801AE7C0 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801AE7C0_arg2;

extern SVECTOR D_801DFBA8[];

void func_801B1BDC(EffectEntity *entity);

extern func_800B2A84_List D_801DF3B8;

#endif /* EFFECT_EFFECT_091_F4B4_H */
