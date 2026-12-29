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

extern MATRIX *D_801D2CAC;

extern void *D_801D2CB0;

extern func_800B2A84_List D_801D308C;

extern void *D_801D30A8;

extern void *D_801D30AC;

extern void *D_801D30B0;

extern void *D_801D30B4;

extern void *D_801D30B8;

extern func_800B2A84_List D_801D3ACC;

extern func_800B2A84_List D_801D41AC;

s32 func_801A94E4(EffectEntity *entity);

#endif /* EFFECT_EFFECT_049_73E4_H */
