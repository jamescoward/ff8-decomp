#ifndef EFFECT_EFFECT_049_73E4_H
#define EFFECT_EFFECT_049_73E4_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"

void func_801A8FE4(EffectEntity *entity);

extern func_800B2A84_List D_801D32FC;

extern u8 D_801A9A00[];

// func_801A66E0 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801A66E0_arg2;

extern SVECTOR D_801D330C[];

extern func_800B2A84_List D_801D2DFC;

void func_801A8FEC(EffectEntity *entity);

#endif /* EFFECT_EFFECT_049_73E4_H */
