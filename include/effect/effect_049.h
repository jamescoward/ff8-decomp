#ifndef EFFECT_EFFECT_049_H
#define EFFECT_EFFECT_049_H

#include "common.h"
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
    /** 0x4E */ u8 pad4E[0x54 - 0x4E];
} D_801A97AC_Struct;

extern D_801A97AC_Struct *D_801A97AC;

extern u8 D_801A97B0[];

extern u8 D_801A98E0[];

extern s32 D_801D2CA8;

extern u8 D_801D2D1C[];

extern u8 D_801D2E0C[];

extern u8 D_801D30BC[];

extern func_800B2A84_List D_801D318C;

extern u8 D_801D319C[];

extern u8 D_801D36CC[];

extern u8 D_801D3ADC[];

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0);

s32 func_801A0228(s16 arg0);

s32 func_801A02F0(s16 arg0);

void func_801A026C(EffectEntity *entity);

#endif /* EFFECT_EFFECT_049_H */
