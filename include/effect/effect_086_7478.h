#ifndef EFFECT_EFFECT_086_7478_H
#define EFFECT_EFFECT_086_7478_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"

void func_801AD674(void);

typedef struct {
    /** 0x000 */ u8 pad0[0x100];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801E2820_Struct;

extern D_801E2820_Struct *D_801E2820;

extern func_800B2A84_List D_801E2EE4;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801E2824_Struct;

extern D_801E2824_Struct *D_801E2824;

extern u8 D_801B2938[];

extern s32 D_801E2698;

extern BattleSpriteAnim D_801AE204;

#endif /* EFFECT_EFFECT_086_7478_H */
