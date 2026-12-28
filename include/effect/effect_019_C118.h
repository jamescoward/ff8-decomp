#ifndef EFFECT_EFFECT_019_C118_H
#define EFFECT_EFFECT_019_C118_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "effect/lib/tint.h"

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
} D_801AF23C_Struct; /* 0x54 */

extern D_801AF23C_Struct *D_801AF23C;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ MATRIX unk40;
    /** 0x60 */ s32 *unk60;
    /** 0x64 */ EffectRenderPart *unk64;
    /** 0x68 */ BattleEffectSlot *unk68;
    /** 0x6C */ void **unk6C;
    /** 0x70 */ void **unk70;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ SVECTOR unk84;
    /** 0x8C */ SVECTOR unk8C;
    /** 0x94 */ SVECTOR unk94;
    /** 0x9C */ SVECTOR unk9C;
    /** 0xA4 */ s16 unkA4;
    /** 0xA6 */ s16 unkA6;
    /** 0xA8 */ s16 unkA8;
    /** 0xAA */ s16 unkAA;
    /** 0xAC */ s16 unkAC;
    /** 0xAE */ u8 padAE[0xB0 - 0xAE];
    /** 0xB0 */ SVECTOR unkB0;
    /** 0xB8 */ SVECTOR unkB8;
    /** 0xC0 */ s16 unkC0;
    /** 0xC2 */ s16 unkC2;
} D_801E2340_Struct; /* 0xC4 */

extern D_801E2340_Struct D_801E2340;

extern s16 D_801D8834;

extern s16 D_801D8836;

extern EffectTintStep D_801D8838[];

extern u8 *D_801D8850;

extern void *D_801D8F24;

extern void *D_801D8F28;

extern void *D_801D8F2C;

extern void *D_801D8F30;

extern void *D_801D8F34;

extern EffectRenderPart D_801DB590;

extern u8 D_801DB5C0[];

extern s32 D_801DD500[];

extern u8 D_801AF240[];

void func_801AEA28(EffectEntity *entity);

void func_801AEA30(EffectEntity *entity);

s32 func_801AEF1C(EffectEntity *entity);

void func_801AE094(EffectEntity *entity);

extern func_800B2A84_List D_801DB580;

extern func_800B2A84_List D_801D9180;

extern func_800B2A84_List D_801D89A0;

extern func_800B2A84_List D_801D8C30;

extern BattleSpriteAnim D_801AF34C;

extern BattleSpriteAnim D_801AF45C;

#endif /* EFFECT_EFFECT_019_C118_H */
