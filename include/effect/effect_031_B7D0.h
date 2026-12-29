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
    /** 0x58 */ u8 pad58[0x60 - 0x58];
} func_801AAACC_arg2;

extern SVECTOR D_801EBF40[];

extern func_800B2A84_List D_801F0840;

extern func_800B2A84_List D_801EBF30;

extern u8 *D_801EBC08;

extern u8 *D_801EBC0C;

extern u8 *D_801EBC10;

extern u8 *D_801EBC14;

s32 func_801ACF18(EffectEntity *entity);

#endif /* EFFECT_EFFECT_031_B7D0_H */
