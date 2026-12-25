#ifndef EFFECT_EFFECT_031_B7D0_H
#define EFFECT_EFFECT_031_B7D0_H

#include "common.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"
#include "effect.h"

extern func_800B2A84_List D_801EBE60;

extern func_800B2A84_List D_801EB3D0;

// func_801AAACC reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801AAACC_arg2;

extern SVECTOR D_801EBF40[];

extern func_800B2A84_List D_801F0840;

#endif /* EFFECT_EFFECT_031_B7D0_H */
