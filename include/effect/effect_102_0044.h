#ifndef EFFECT_EFFECT_102_0044_H
#define EFFECT_EFFECT_102_0044_H

#include "common.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
} func_801A016C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
} func_801A0320_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ func_801A016C_arg0 *unk1C[20];
} func_801A0764_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A0FF0_arg0;

extern u8 D_801A1364[][0x8000];
extern BattleSpriteAnim D_801C9F84;
extern BattleSpriteAnim D_801CA09C;
extern BattleSpriteAnim D_801CA2E0;
extern BattleSpriteAnim D_801CA4D4;
extern BattleSpriteAnim D_801CA6F0;
extern BattleSpriteAnim D_801CA90C;
extern BattleSpriteAnim D_801CAA68;
extern BattleSpriteAnim D_801CAC7C;
extern BattleSpriteAnim D_801CADD8;
extern BattleSpriteAnim D_801CB28C;
extern BattleSpriteAnim D_801CB798;
extern s32 D_801CB8F4[];
extern s32 D_801CBFDC[];
extern s32 D_801CC6C4[];
extern u8 D_801CCDAC[];
extern u8 D_801CD3FC[];
extern func_800B2A84_List D_801CD558;
extern func_800B2A84_List D_801CD568;
extern func_800B2A84_List D_801CD578;
extern func_800B2A84_List D_801CD588;
extern u32 D_801CD598;
extern EffectAnimSet *D_801CD59C;
extern func_801A0FF0_arg0 D_801CD5AC;
extern func_801A0764_arg0 D_801CD5CC[];
extern func_801A016C_arg0 D_801CD71C[];
extern func_801A0320_arg0 D_801CE16C[];
extern void *D_801CE46C;
extern u8 (*D_801CE470)[0x8000];

func_800B2A84_List *func_801A1258(EffectAnimSet *arg0);

#endif /* EFFECT_EFFECT_102_0044_H */
