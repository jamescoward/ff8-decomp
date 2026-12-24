#ifndef EFFECT_EFFECT_097_A944_H
#define EFFECT_EFFECT_097_A944_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"

typedef struct {
    /** 0x000 */ u8 pad0[0x100];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801C9EF8_Struct;

extern D_801C9EF8_Struct *D_801C9EF8;

void func_8019FB74(void);

extern func_800B2A84_List D_801CAB4C;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801C9EFC_Struct;

extern D_801C9EFC_Struct *D_801C9EFC;

extern u8 D_801A0D00[];

extern s32 D_801C9D70;

extern func_800B2A84_List D_801CEC2C;

#endif /* EFFECT_EFFECT_097_A944_H */
