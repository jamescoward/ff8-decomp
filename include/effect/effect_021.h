#ifndef EFFECT_EFFECT_021_H
#define EFFECT_EFFECT_021_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "battle/bc_object9.h"

extern u8 D_801A85B8[];

extern u8 D_801A8F44[];

extern u8 D_801C9BB4[];

extern u8 D_801C9D14[];

extern func_800B2A84_List D_801C9DE4;

extern u8 D_801C9DF4[];

extern u8 D_801C9F74[];

extern u8 D_801CA984[];

extern u8 D_801D0114[];

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0);

void func_801A037C(MATRIX *m);

void func_801A03B4(MATRIX *m, s32 angle);

void func_801A0544(MATRIX *m, s32 angle);

s32 func_801A06D0(s16 arg0);

s32 func_801A071C(s16 arg0);

void func_801A0768(EffectEntity *entity, s16 arg1, s16 arg2);

void func_801A0804(EffectEntity *entity, s16 arg1);

#endif /* EFFECT_EFFECT_021_H */
