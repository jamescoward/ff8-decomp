#ifndef EFFECT_EFFECT_098_A928_H
#define EFFECT_EFFECT_098_A928_H

#include "common.h"
#include "effect.h"
#include "effect/lib/pose.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"
#include "battle/bc_object15.h"

void func_801A00A0(EffectEntity *entity);
void func_8019DBB4(void);
s32 func_8019D698(void);

typedef struct {
    /** 0x000 */ u8 *unk0[32];
    /** 0x080 */ u8 *unk80[32];
    /** 0x100 */ u8 *unk100;
    /** 0x104 */ u8 *unk104[4];
    /** 0x114 */ u8 *unk114[4];
    /** 0x124 */ union {
        /** 0x00 */ u8 *ptr[8];
        /** 0x00 */ EffectPoseModel *model[8];
    } unk124;
    /** 0x144 */ u8 *unk144[8];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ s16 unk166;
    /** 0x168 */ s16 unk168;
    /** 0x16A */ u8 unk16A;
} D_801CA558_Struct;

extern D_801CA558_Struct *D_801CA558;

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[2];
} D_801CA1F8_unk0;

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
} func_8019DBE4_arg0;

typedef struct {
    /** 0x00 */ D_801CA1F8_unk0 unk0[4];
    /** 0x50 */ u16 *unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ SVECTOR unk6C;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0xA4 - 0x84];
    /** 0xA4 */ SVECTOR unkA4;
    /** 0xAC */ func_8019DBE4_arg0 *unkAC;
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
} D_801CA1F8_Struct;

extern D_801CA1F8_Struct *D_801CA1F8;

extern func_800B2A84_List D_801CB1AC;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x8 - 0x6];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801CA55C_Struct;

extern D_801CA55C_Struct *D_801CA55C;

extern u8 D_801A12B0[];

extern s32 D_801CA3D0;

extern func_800B2A84_List D_801CF03C;

// func_8019AABC reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_8019AABC_arg2;

extern SVECTOR D_801CB1BC[];

extern func_800B2A84_List D_801D11DC;

void func_801A00A8(EffectEntity *entity);

extern u8 *D_801CA3DC;

extern func_800B2A84_List D_801CA71C;

extern func_800B2A84_List D_801CA5CC;

extern func_800B2A84_List D_801CEEEC;

extern u8 *D_801CAF54;

extern u8 *D_801CAF5C;

extern u8 *D_801CAF58;

extern u8 *D_801CAF60;

extern u8 D_801A0C00[];

extern s32 D_801CAF50;

extern s32 D_801CA3CC;

s32 func_801A063C(EffectEntity *entity);

extern EffectEntityUnk110 D_801CA3AC[];

extern BattleSpriteAnim D_801A0F48;

extern func_800B2A84_List D_801CB03C;

extern u8 D_801CAF6C[];

extern u8 D_801CB04C[];

extern u8 D_801CA63C[];

extern u8 D_801CA74C[];

extern u8 D_801CF04C[];

extern u8 D_801CC32C[];

extern u8 D_801CEEFC[];

extern u8 D_801CA56C[];

#endif /* EFFECT_EFFECT_098_A928_H */
