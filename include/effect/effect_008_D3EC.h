#ifndef EFFECT_EFFECT_008_D3EC_H
#define EFFECT_EFFECT_008_D3EC_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"

void func_801B2D8C(void);

typedef struct {
    /** 0x000 */ u8 pad0[0x100];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801E2888_Struct;

extern D_801E2888_Struct *D_801E2888;

extern func_800B2A84_List D_801E322C;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801E288C_Struct;

extern D_801E288C_Struct *D_801E288C;

extern u8 D_801B5610[];

extern s32 D_801E2700;

extern u8 *D_801E270C;

extern func_800B2A84_List D_801E660C;

#endif /* EFFECT_EFFECT_008_D3EC_H */
