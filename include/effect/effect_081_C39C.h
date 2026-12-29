#ifndef EFFECT_EFFECT_081_C39C_H
#define EFFECT_EFFECT_081_C39C_H

#include "common.h"
#include "battle.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "battle/bc_object9.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x20 - 0x10];
    /** 0x20 */ s32 unk20[D_800EF2D0_COUNT];
    /** 0x3C */ u8 pad3C[0x40 - 0x3C];
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ u8 pad4E[0x52 - 0x4E];
    /** 0x52 */ s16 unk52;
} D_801AD488_Struct;

extern D_801AD488_Struct *D_801AD488;

void func_801ACD08(EffectEntity *entity);

extern func_800B2A84_List D_801D6F70;

extern s16 D_801D637C;

extern s16 D_801D637E;

void func_801ACD10(EffectEntity *entity);

extern func_800B2A84_List D_801D6E00;

extern u8 D_801D6D30[];

extern u8 D_801D6E10[];

extern func_800B2A84_List D_801D64F0;

extern u8 D_801D6410[];

extern u8 D_801D67B0[];

extern func_800B2A84_List D_801D8AE0;

extern u8 D_801D6F80[];

extern func_800B2A84_List D_801D6780;

extern u8 D_801D6500[];

extern u8 D_801AD59C[];

extern u8 D_801AD754[];

extern s32 D_801D6394;

extern u8 *D_801D63A0;

extern u8 *D_801D6D18;

extern u8 *D_801D6D20;

extern u8 *D_801D6D1C;

extern u8 *D_801D6D24;

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0);

extern s32 D_801D6D14;

extern u8 D_801DDC48[];

extern u8 D_801D6380[];

extern u8 D_801AD48C[];

extern u8 D_801D8B10[];

s32 func_801AD194(EffectEntity *entity);

#endif /* EFFECT_EFFECT_081_C39C_H */
