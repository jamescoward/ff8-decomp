#ifndef EFFECT_EFFECT_098_A928_H
#define EFFECT_EFFECT_098_A928_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"

void func_801A00A0(void);

typedef struct {
    /** 0x000 */ u8 pad0[0x100];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801CA558_Struct;

extern D_801CA558_Struct *D_801CA558;

extern func_800B2A84_List D_801CB1AC;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801CA55C_Struct;

extern D_801CA55C_Struct *D_801CA55C;

extern u8 D_801A12B0[];

extern s32 D_801CA3D0;

extern func_800B2A84_List D_801CF03C;

#endif /* EFFECT_EFFECT_098_A928_H */
