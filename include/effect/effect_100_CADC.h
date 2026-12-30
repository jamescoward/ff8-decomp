#ifndef EFFECT_EFFECT_100_CADC_H
#define EFFECT_EFFECT_100_CADC_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"
#include "battle/bc_object15.h"
#include "effect/lib/pose.h"
#include "battle.h"

void func_801A38B4(EffectEntity *entity);

void func_8019DF6C(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801A0524_arg1;

typedef struct {
    /** 0x000 */ u8 *unk0[32];
    /** 0x080 */ u8 *unk80[32];
    /** 0x100 */ u8 *unk100;
    /** 0x104 */ u8 *unk104[4];
    /** 0x114 */ union {
        /** 0x00 */ u8 *ptr[4];
        /** 0x00 */ func_801A0524_arg1 *scripts[4];
    } unk114;
    /** 0x124 */ union {
        /** 0x00 */ u8 *ptr[8];
        /** 0x00 */ EffectPoseModel *models[8];
    } unk124;
    /** 0x144 */ u8 *unk144[8];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ s16 unk166;
    /** 0x168 */ s16 unk168;
    /** 0x16A */ u8 unk16A;
} D_801CE26C_Struct;

extern D_801CE26C_Struct *D_801CE26C;

extern func_800B2A84_List D_801CF3F0;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x8 - 0x6];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801CE270_Struct;

extern D_801CE270_Struct *D_801CE270;

extern u8 D_801A4EA8[];

extern u8 D_801A468C[];

extern s32 D_801CE0E4;

extern func_800B2A84_List D_801D3A00;

// func_8019CC70 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[8];
    /** 0x54 */ s16 unk54;
    /** 0x56 */ u8 pad56[0xA];
} func_8019CC70_arg2;

extern SVECTOR D_801CF400[];

extern func_800B2A84_List D_801D4F10;

extern u8 *D_801CE0F0;

extern func_800B2A84_List D_801CE430;

extern func_800B2A84_List D_801CE2E0;

extern func_800B2A84_List D_801D30E0;

extern func_800B2A84_List D_801D3770;

extern func_800B2A84_List D_801CE6C0;

extern u8 *D_801CF198;

extern u8 *D_801CF1A0;

extern u8 *D_801CF19C;

extern u8 *D_801CF1A4;

extern s32 D_801CF194;

extern s32 D_801CE0E0;

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[2];
} D_801CDE30_unk0;

typedef struct {
    /** 0x00 */ u16 *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ u8 pad46[2];
} func_8019F8F0_arg0;

typedef struct {
    /** 0x00 */ D_801CDE30_unk0 unk0[4];
    /** 0x50 */ u16 *unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ SVECTOR unk6C;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0xA4 - 0x84];
    /** 0xA4 */ SVECTOR unkA4;
    /** 0xAC */ func_8019F8F0_arg0 *unkAC;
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
} D_801CDE30_Struct;

extern D_801CDE30_Struct *D_801CDE30;

extern EffectEntityUnk110 D_801CE074[];

extern BattleSpriteAnim D_801A4B40;

s32 func_801A00A4(EffectEntity *entity);

void func_8019DAC4(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5);

s32 func_801A37F0(EffectEntity *entity);

void func_801A0C18(EffectEntity *arg0);

s32 func_8019EB58(EffectEntity *entity);

void func_8019E724(void);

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
        /** 0x124 */ s16 unk124;
        /** 0x126 */ s16 unk126;
        /** 0x128 */ u8 pad128[0x134 - 0x128];
        /** 0x134 */ s16 unk134;
        /** 0x136 */ u8 pad136[0x13A - 0x136];
        /** 0x13A */ s16 unk13A;
        /** 0x13C */ s16 unk13C;
        /** 0x13E */ s16 unk13E;
    } parts;
} func_801A0524_arg0;

void func_801A0524(func_801A0524_arg0 *arg0, func_801A0524_arg1 *arg1, u16 arg2);

s32 func_8019E240(EffectEntity *entity);

s32 func_8019E424(EffectEntity *entity);

s32 func_801A14F8(EffectEntity *entity);

s32 func_801A1614(EffectEntity *entity);

s32 func_801A2FE4(EffectEntity *arg0);

extern s16 D_801CE0CC[];

s32 func_8019E04C(EffectEntity *entity);

s32 func_801A25A0(EffectEntity *entity);

extern func_800B2A84_List D_801CF280;

extern u8 D_801CF1B0[];

extern u8 D_801CF290[];

extern u8 D_801CE350[];

extern u8 D_801CE6F0[];

extern u8 D_801D3A10[];

extern u8 D_801D0520[];

extern u8 D_801D30F0[];

extern u8 D_801CE440[];

extern u8 D_801D3780[];

extern u8 D_801CE280[];

#endif /* EFFECT_EFFECT_100_CADC_H */
