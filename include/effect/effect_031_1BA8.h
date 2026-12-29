#ifndef EFFECT_EFFECT_031_1BA8_H
#define EFFECT_EFFECT_031_1BA8_H

#include "common.h"
#include "effect.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "battle/bc_object15.h"

// func_801A2484's task keeps a matrix at 0x58, where EffectEntity has other fields.
typedef struct {
    /** 0x00 */ u8 pad00[0x58];
    /** 0x58 */ MATRIX unk58;
    /** 0x78 */ u8 pad78[0x80 - 0x78];
} func_801A2484_task;

s32 func_801A2484(EffectEntity *entity);

s32 func_801A2598(EffectEntity *entity);

s32 func_801A2744(EffectEntity *entity);

s32 func_801A2810(EffectEntity *entity);

s32 func_801A1BA8(BattleEffectSlot *arg0, s32 arg1, s32 arg2, MATRIX *arg3);

extern BattleSpriteAnim D_801AD8B0;

extern func_800B2A84_List D_801EF750;

#endif /* EFFECT_EFFECT_031_1BA8_H */
