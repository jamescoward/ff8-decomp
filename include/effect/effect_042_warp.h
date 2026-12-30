#ifndef EFFECT_EFFECT_042_WARP_H
#define EFFECT_EFFECT_042_WARP_H

#include "common.h"
#include "battle/bc_object9.h"
#include "effect.h"
#include "battle/bc_object15.h"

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
    /** 0xA4 */ SVECTOR unkA4;
    /** 0xAC */ SVECTOR unkAC;
    /** 0xB4 */ SVECTOR unkB4;
    /** 0xBC */ SVECTOR unkBC;
    /** 0xC4 */ s32 unkC4;
    /** 0xC8 */ s16 unkC8;
    /** 0xCA */ s16 unkCA;
    /** 0xCC */ s16 unkCC;
    /** 0xCE */ s16 unkCE;
    /** 0xD0 */ s16 unkD0;
    /** 0xD2 */ s16 unkD2;
    /** 0xD4 */ s16 unkD4;
    /** 0xD6 */ s16 unkD6;
    /** 0xD8 */ s16 unkD8;
    /** 0xDA */ s16 unkDA;
    /** 0xDC */ s16 unkDC;
    /** 0xDE */ s16 unkDE;
} D_801E9BC0_Struct; /* 0xE0 */

extern D_801E9BC0_Struct D_801E9BC0;

#define D_801DC120_COUNT 77

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
} D_801DC120_Struct;

extern D_801DC120_Struct D_801DC120[D_801DC120_COUNT];

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 pad4[2];
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
} D_801DC558_Struct;

extern D_801DC558_Struct D_801DC558[];

extern u8 D_801AE9E0[];

extern BattleSpriteAnim D_801AEC18;

extern BattleSpriteAnim D_801AED90;

extern EffectRenderPart D_801E2310;

extern u8 D_801E2340[];

extern s32 D_801E4280[];

extern func_800B2A84_List D_801E2300;

s32 func_801AC544(EffectEntity *entity);

extern BattleSpriteAnim D_801AEA6C;

#endif /* EFFECT_EFFECT_042_WARP_H */
