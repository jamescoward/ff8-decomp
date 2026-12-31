#ifndef EFFECT_EFFECT_084_F7AC_H
#define EFFECT_EFFECT_084_F7AC_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"

void func_801B4500(EffectEntity *entity);

void func_801B31F8(EffectEntity *entity);

void func_801B3244(EffectEntity *entity);

void func_801B3134(EffectEntity *entity);

void func_801B3290(EffectEntity *entity);

void func_801B3C0C(EffectEntity *entity);

void func_801B3B64(EffectEntity *entity);

void func_801B3B80(EffectEntity *entity);
void func_801B3E98(EffectEntity *entity);

void func_801B40F4(EffectEntity *entity);

extern func_800B2A84_List D_801E4B6C;

extern u8 D_801B4E6C[];

extern u8 D_801B5B88[];

extern u8 D_801F1C70[];

extern BattleSpriteAnim D_801B5808;

extern BattleSpriteAnim D_801B50A8;

extern func_800B2A84_List D_801E85EC;

extern s16 D_801DE1D0;

extern s16 D_801DE1D2;

void func_801B4508(EffectEntity *entity);

extern u8 *D_801E3A5C;

extern func_800B2A84_List D_801E3BAC;

extern func_800B2A84_List D_801E6D4C;

extern func_800B2A84_List D_801E690C;

extern func_800B2A84_List D_801E6BDC;

extern func_800B2A84_List D_801E3E3C;

extern u8 *D_801E4914;

extern u8 *D_801E491C;

extern u8 *D_801E4918;

extern u8 *D_801E4920;

s32 func_801B4A6C(EffectEntity *entity);

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[2];
} D_801DE1CC_unk0;

typedef struct func_801B0928_arg0 func_801B0928_arg0;

typedef struct {
    /** 0x00 */ D_801DE1CC_unk0 unk0[4];
    /** 0x50 */ u16 *unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ SVECTOR unk6C;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0xA4 - 0x84];
    /** 0xA4 */ SVECTOR unkA4;
    /** 0xAC */ func_801B0928_arg0 *unkAC;
    /** 0xB0 */ u8 padB0[0xB4 - 0xB0];
    /** 0xB4 */ s16 unkB4;
    /** 0xB6 */ s16 unkB6;
    /** 0xB8 */ s16 unkB8;
    /** 0xBA */ s16 unkBA;
    /** 0xBC */ s16 unkBC;
    /** 0xBE */ s16 unkBE;
    /** 0xC0 */ s16 unkC0;
    /** 0xC2 */ s16 unkC2;
    /** 0xC4 */ s16 unkC4;
    /** 0xC6 */ s16 unkC6;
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
    /** 0xE0 */ s16 unkE0;
    /** 0xE2 */ u16 unkE2;
    /** 0xE4 */ u8 padE4[0xE6 - 0xE4];
    /** 0xE6 */ s16 unkE6;
    /** 0xE8 */ s16 unkE8;
    /** 0xEA */ u8 padEA[0xEC - 0xEA];
} D_801DE1CC_Struct;

extern D_801DE1CC_Struct *D_801DE1CC;

// unk30 overlaps EffectEntity's fields from unk030 to unk0C4, which hold separate values in other scripts.
typedef union {
    EffectEntity entity;
    struct {
        /** 0x000 */ u8 pad0[0x30];
        /** 0x030 */ BattleEffectSlot unk30;
        /** 0x0CC */ EffectMesh unkCC;
        /** 0x0DC */ D_800F05F0_Entry unkDC;
        /** 0x110 */ u8 pad110[0x114 - 0x110];
        /** 0x114 */ VECTOR unk114;
        /** 0x124 */ u8 pad124[0x13E - 0x124];
        /** 0x13E */ s16 unk13E;
        /** 0x140 */ u8 pad140[0x154 - 0x140];
    } parts;
} func_801B155C_arg0;

#endif /* EFFECT_EFFECT_084_F7AC_H */
