#ifndef EFFECT_EFFECT_079_C6E4_H
#define EFFECT_EFFECT_079_C6E4_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"

void func_801B29D4(void);

typedef struct {
    /** 0x000 */ u8 pad0[0x164];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801DE2D8_Struct;

extern D_801DE2D8_Struct *D_801DE2D8;

extern func_800B2A84_List D_801DF1BC;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x10 - 0x2];
} D_801DE2DC_Struct;

extern D_801DE2DC_Struct *D_801DE2DC;

extern u8 D_801B4C8C[];

extern s32 D_801DE150;

extern BattleSpriteAnim D_801B3BF0;

extern BattleSpriteAnim D_801B38CC;

extern BattleSpriteAnim D_801B3B14;

#endif /* EFFECT_EFFECT_079_C6E4_H */
