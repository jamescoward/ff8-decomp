#ifndef EFFECT_EFFECT_030_9AE0_H
#define EFFECT_EFFECT_030_9AE0_H

#include "common.h"
#include "battle/bc_object9.h"
#include "effect.h"
#include "effect/lib/particle.h"
#include "battle/bc_object15.h"

extern func_800B2A84_List D_801D5884;

extern func_800B2A84_List D_801D4DF4;

extern u8 D_801AAC9C[];

extern func_800B2A84_List D_801D5E34;

extern func_800B2A84_List D_801D74C4;

extern s32 D_801D4120[];

extern s32 D_801D4838[];

extern s32 D_801D48E0[];

extern s32 D_801D5628;

extern EffectPoseTables D_801D74F4;

s32 func_801AA9B4(EffectEntity *entity);

extern BattleSpriteAnim D_801D49F8;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
} D_801D4ABC_entry;

extern D_801D4ABC_entry D_801D4ABC[];

#endif /* EFFECT_EFFECT_030_9AE0_H */
