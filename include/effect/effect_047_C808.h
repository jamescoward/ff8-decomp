#ifndef EFFECT_EFFECT_047_C808_H
#define EFFECT_EFFECT_047_C808_H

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
} D_801D955C_Struct;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801D9560_Struct;

extern D_801D955C_Struct *D_801D955C;

extern D_801D9560_Struct *D_801D9560;

void func_801AE044(void);

void func_801AF4C0(void);

extern func_800B2A84_List D_801D9F00;

extern u8 D_801B0144[];

extern s32 D_801D93D4;

#endif /* EFFECT_EFFECT_047_C808_H */
