#ifndef EFFECT_EFFECT_100_CADC_H
#define EFFECT_EFFECT_100_CADC_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"

void func_801A38B4(void);

typedef struct {
    /** 0x000 */ u8 pad0[0x100];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801CE26C_Struct;

extern D_801CE26C_Struct *D_801CE26C;

extern func_800B2A84_List D_801CF3F0;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801CE270_Struct;

extern D_801CE270_Struct *D_801CE270;

extern u8 D_801A4EA8[];

extern s32 D_801CE0E4;

extern func_800B2A84_List D_801D3A00;

#endif /* EFFECT_EFFECT_100_CADC_H */
