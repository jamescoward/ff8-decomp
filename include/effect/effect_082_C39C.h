#ifndef EFFECT_EFFECT_082_C39C_H
#define EFFECT_EFFECT_082_C39C_H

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
    /** 0x4E */ u8 pad4E[0x54 - 0x4E];
} D_801AD454_Struct;

extern D_801AD454_Struct *D_801AD454;

void func_801ACCD4(EffectEntity *entity);

extern func_800B2A84_List D_801D79C4;

extern s16 D_801D6DD0;

extern s16 D_801D6DD2;

void func_801ACCDC(EffectEntity *entity);

extern func_800B2A84_List D_801D7854;

extern u8 D_801D7784[];

extern u8 D_801D7864[];

extern func_800B2A84_List D_801D6F44;

extern u8 D_801D6E64[];

extern u8 D_801D7204[];

extern func_800B2A84_List D_801D9534;

extern u8 D_801D79D4[];

extern func_800B2A84_List D_801D71D4;

extern u8 D_801D6F54[];

extern u8 D_801AD5B4[];

extern u8 D_801AD7A8[];

extern s32 D_801D6DE8;

extern u8 *D_801D6DF4;

extern u8 *D_801D776C;

extern u8 *D_801D7774;

extern u8 *D_801D7770;

extern u8 *D_801D7778;

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0);

extern s32 D_801D7768;

extern u8 D_801D6DD4[];

extern u8 D_801AD458[];

extern u8 D_801D9564[];

s32 func_801AD160(EffectEntity *entity);

#endif /* EFFECT_EFFECT_082_C39C_H */
