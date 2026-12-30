#ifndef EFFECT_EFFECT_084_F7AC_H
#define EFFECT_EFFECT_084_F7AC_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"

void func_801B4500(EffectEntity *entity);

void func_801B31F8(EffectEntity *entity);

void func_801B3B64(EffectEntity *entity);

extern func_800B2A84_List D_801E4B6C;

extern u8 D_801B5B88[];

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

typedef struct {
    /** 0x00 */ D_801DE1CC_unk0 unk0[4];
    /** 0x50 */ u8 pad50[0x54 - 0x50];
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ u8 pad64[0xCE - 0x64];
    /** 0xCE */ s16 unkCE;
    /** 0xD0 */ u8 padD0[0xD8 - 0xD0];
    /** 0xD8 */ s16 unkD8;
    /** 0xDA */ s16 unkDA;
    /** 0xDC */ s16 unkDC;
    /** 0xDE */ s16 unkDE;
    /** 0xE0 */ s16 unkE0;
    /** 0xE2 */ u8 padE2[0xE6 - 0xE2];
    /** 0xE6 */ s16 unkE6;
    /** 0xE8 */ u8 padE8[0xEC - 0xE8];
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
    } parts;
} func_801B155C_arg0;

#endif /* EFFECT_EFFECT_084_F7AC_H */
