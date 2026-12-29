#ifndef EFFECT_EFFECT_049_73E4_H
#define EFFECT_EFFECT_049_73E4_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"

void func_801A8FE4(EffectEntity *entity);

extern func_800B2A84_List D_801D32FC;

extern u8 D_801A9A00[];

extern u8 *D_801D2CB4;

// func_801A66E0 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x38 - 0x20];
    /** 0x38 */ CVECTOR unk38;
    /** 0x3C */ u8 pad3C[0x44 - 0x3C];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ s16 unk4E;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ u8 pad5A[0x60 - 0x5A];
} func_801A66E0_arg2;

extern SVECTOR D_801D330C[];

extern func_800B2A84_List D_801D2DFC;

void func_801A8FEC(EffectEntity *entity);

extern MATRIX *D_801D2CAC;

extern void *D_801D2CB0;

extern func_800B2A84_List D_801D308C;

extern void *D_801D30A8;

extern u8 *D_801D30AC;

extern u8 *D_801D30B0;

extern u8 *D_801D30B4;

extern u8 *D_801D30B8;

extern func_800B2A84_List D_801D3ACC;

extern func_800B2A84_List D_801D41AC;

s32 func_801A94E4(EffectEntity *entity);

#endif /* EFFECT_EFFECT_049_73E4_H */
