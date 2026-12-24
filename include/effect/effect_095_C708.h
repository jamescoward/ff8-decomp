#ifndef EFFECT_EFFECT_095_C708_H
#define EFFECT_EFFECT_095_C708_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"

void func_801A6E9C(EffectEntity *entity);
void func_801A8050(void);

typedef struct {
    /** 0x000 */ u8 pad0[0x164];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801C38AC_Struct;

extern D_801C38AC_Struct *D_801C38AC;

extern s32 D_801C3720;

extern func_800B2A84_List D_801C5D30;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x10 - 0x2];
} D_801C38B0_Struct;

extern D_801C38B0_Struct *D_801C38B0;

extern u8 D_801A9EE0[];

extern s32 D_801C3724;

extern BattleSpriteAnim D_801A9B30;

#endif /* EFFECT_EFFECT_095_C708_H */
