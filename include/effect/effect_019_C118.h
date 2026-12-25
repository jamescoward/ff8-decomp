#ifndef EFFECT_EFFECT_019_C118_H
#define EFFECT_EFFECT_019_C118_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"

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
    /** 0x4A */ u8 pad4A[0x4C - 0x4A];
    /** 0x4C */ s16 unk4C;
} D_801AF23C_Struct;

extern D_801AF23C_Struct *D_801AF23C;

typedef struct {
    /** 0x00 */ u8 pad00[0x7C];
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0xA4 - 0x84];
    /** 0xA4 */ s16 unkA4;
} D_801E2340_Struct;

extern D_801E2340_Struct D_801E2340;

extern u8 *D_801D8850;

extern u8 D_801AF240[];

void func_801AEA28(void);

void func_801AE094(EffectEntity *entity);

extern func_800B2A84_List D_801DB580;

extern func_800B2A84_List D_801D9180;

extern BattleSpriteAnim D_801AF34C;

extern BattleSpriteAnim D_801AF45C;

#endif /* EFFECT_EFFECT_019_C118_H */
