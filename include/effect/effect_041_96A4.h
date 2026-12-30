#ifndef EFFECT_EFFECT_041_96A4_H
#define EFFECT_EFFECT_041_96A4_H

#include "common.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ MATRIX unk40;
    /** 0x60 */ s32 *unk60;
    /** 0x64 */ EffectRenderPart *unk64;
    /** 0x68 */ BattleEffectSlot *unk68;
    /** 0x6C */ s32 *unk6C;
    /** 0x70 */ s32 *unk70;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0x8C - 0x84];
    /** 0x8C */ SVECTOR unk8C;
    /** 0x94 */ SVECTOR unk94;
    /** 0x9C */ SVECTOR unk9C;
    /** 0xA4 */ s32 unkA4;
    /** 0xA8 */ s16 unkA8;
    /** 0xAA */ s16 unkAA;
    /** 0xAC */ s16 unkAC;
    /** 0xAE */ s16 unkAE;
    /** 0xB0 */ s16 unkB0;
    /** 0xB2 */ s16 unkB2;
    /** 0xB4 */ s16 unkB4;
} D_801E2BCC_Struct; /* 0xB8 */

extern D_801E2BCC_Struct D_801E2BCC;

#define D_801DA0E4_COUNT 57

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u8 pad2[0x6 - 0x2];
} D_801DA0E4_Struct;

extern D_801DA0E4_Struct D_801DA0E4[D_801DA0E4_COUNT];

extern u8 D_801ADFF0[];

extern u8 D_801AC2C4[];

extern EffectRenderPart D_801DBE1C;

extern u8 D_801DBE4C[];

extern s32 D_801DDD8C[];

extern func_800B2A84_List D_801DACCC;

extern func_800B2A84_List D_801DBE0C;

extern BattleSpriteAnim D_801AC350;

extern u8 D_801ABFA8[];

extern u8 *D_801DA24C;

extern s16 D_801DA260;

extern s16 D_801DA262;

extern u8 *D_801DAA74;

extern u8 *D_801DAA7C;

extern u8 *D_801DAA78;

extern u8 *D_801DAA80;

extern s32 D_801DAA70;

s32 func_801ABCDC(EffectEntity *entity);

#endif /* EFFECT_EFFECT_041_96A4_H */
