#ifndef EFFECT_EFFECT_099_B8C4_H
#define EFFECT_EFFECT_099_B8C4_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "effect/lib/pose.h"
#include "effect/lib/tint.h"
#include "psxsdk/libgte.h"

void func_801A2A80(EffectEntity *entity);

void func_801A256C(EffectEntity *entity);

void func_801A26C4(EffectEntity *entity);

void func_801A17B0(EffectEntity *entity);

void func_801A19B0(EffectEntity *entity);

void func_801A19FC(EffectEntity *entity);

typedef struct {
    /** 0x000 */ u8 *unk0[32];
    /** 0x080 */ u8 *unk80[32];
    /** 0x100 */ u8 *unk100;
    /** 0x104 */ union {
        /** 0x00 */ u8 *ptr[4];
        struct {
            /** 0x00 */ u8 *unk104;
            /** 0x04 */ s32 *unk108;
            /** 0x08 */ u8 *unk10C;
            /** 0x0C */ u8 *unk110;
        } parts;
    } unk104;
    /** 0x114 */ u8 *unk114[4];
    /** 0x124 */ union {
        /** 0x00 */ u8 *ptr[8];
        struct {
            /** 0x00 */ u8 *unk124;
            /** 0x04 */ EffectPoseModel *unk128;
            /** 0x08 */ EffectPoseModel *unk12C;
            /** 0x0C */ EffectPoseModel *unk130;
            /** 0x10 */ EffectPoseModel *unk134;
            /** 0x14 */ EffectPoseModel *unk138;
            /** 0x18 */ EffectPoseModel *unk13C;
            /** 0x1C */ EffectPoseModel *unk140;
        } parts;
    } unk124;
    /** 0x144 */ union {
        /** 0x00 */ u8 *ptr[8];
        /** 0x00 */ s32 *words[8];
    } unk144;
    /** 0x164 */ s16 unk164;
    /** 0x166 */ s16 unk166;
    /** 0x168 */ s16 unk168;
    /** 0x16A */ u8 unk16A;
} D_801CDD54_Struct;

extern D_801CDD54_Struct *D_801CDD54;

extern D_801CDD54_Struct D_801CDBE8;

/**
 * The 0x548-byte task that func_8019C868 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[301];
} func_8019C868_task;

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
} func_8019F834_arg0;

// The task keeps a tint script pointer at 0x34 and an s16 at 0x38, inside EffectEntity's SVECTORs.
typedef struct {
    /** 0x00 */ u8 pad0[0x34];
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ u8 pad3A[0x40 - 0x3A];
} func_801A2A88_task;

extern func_800B2A84_List D_801CEC38;

extern func_800B2A84_List D_801CEAC8;

extern u8 D_801CE9F8[];

extern u8 D_801CEAD8[];

extern u8 D_801CDE38[];

extern u8 D_801CE1D8[];

extern u8 D_801D4438[];

extern u8 D_801D03A8[];

extern u8 D_801D3AB8[];

extern u8 D_801CDF28[];

extern u8 D_801D41A8[];

extern u8 D_801CDD68[];

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x8 - 0x6];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801CDD58_Struct;

extern D_801CDD58_Struct *D_801CDD58;

extern D_801CDD58_Struct D_801CD758[];

extern u8 D_801A4930[];

extern EffectTintStep D_801CDBA4[];

extern EffectTintStep D_801CDBB8[];

extern s32 D_801CDBCC;

extern EffectEntityUnk110 D_801CDB84[];

extern func_800B2A84_List D_801D4428;

extern BattleSpriteAnim D_801A47EC;

extern BattleSpriteAnim D_801A41B0;

extern BattleSpriteAnim D_801A3E48;

extern BattleSpriteAnim D_801A42F4;

extern BattleSpriteAnim D_801A45A0;

extern BattleSpriteAnim D_801A4664;

extern BattleSpriteAnim D_801A4728;

extern func_800B2A84_List D_801D63E8;

void func_8019BA58(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

extern SVECTOR D_801CEC48[];

extern u8 *D_801CDBD8;

extern func_800B2A84_List D_801CDF18;

extern func_800B2A84_List D_801CDDC8;

extern func_800B2A84_List D_801D3AA8;

extern func_800B2A84_List D_801D4198;

extern func_800B2A84_List D_801CE1A8;

extern u8 *D_801CE9E0;

extern u8 *D_801CE9E8;

extern u8 *D_801CE9E4;

extern u8 *D_801CE9EC;

extern u8 D_801A3930[];

extern s32 D_801CE9DC;

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[2];
} D_801CD8F8_unk0;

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
} func_8019EFE0_arg0;

typedef struct {
    /** 0x00 */ D_801CD8F8_unk0 unk0[4];
    /** 0x50 */ u16 *unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ SVECTOR unk6C;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0x86 - 0x84];
    /** 0x86 */ s16 unk86;
    /** 0x88 */ u8 pad88[0x8C - 0x88];
    /** 0x8C */ s16 unk8C;
    /** 0x8E */ s16 unk8E;
    /** 0x90 */ u8 pad90[0xA4 - 0x90];
    /** 0xA4 */ SVECTOR unkA4;
    /** 0xAC */ func_8019EFE0_arg0 *unkAC;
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
    /** 0xE2 */ s16 unkE2;
    /** 0xE4 */ u8 padE4[0xE6 - 0xE4];
    /** 0xE6 */ s16 unkE6;
    /** 0xE8 */ s16 unkE8;
    /** 0xEA */ u8 padEA[0xEC - 0xEA];
} D_801CD8F8_Struct;

extern D_801CD8F8_Struct *D_801CD8F8;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_8019BA58_arg2;

s32 func_801A29B0(EffectEntity *entity);

void func_8019FF28(EffectEntity *arg0);

s32 func_8019E248(EffectEntity *entity);

void func_8019DDF8(void);

s32 func_8019CDF0(EffectEntity *entity);

s32 func_8019CFD4(EffectEntity *entity);

void func_8019C868(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5);

s32 func_8019D16C(EffectEntity *entity);

s32 func_8019D6C4(EffectEntity *entity);

s32 func_8019D820(EffectEntity *entity);

s32 func_8019D98C(EffectEntity *entity);

s32 func_8019DAF8(EffectEntity *entity);

s32 func_8019F794(EffectEntity *entity);

s32 func_801A0828(EffectEntity *entity);

s32 func_801A0BC8(EffectEntity *entity);

s32 func_801A1494(EffectEntity *entity);

s32 func_801A1710(EffectEntity *entity);

s32 func_801A1C48(EffectEntity *entity);

s32 func_801A1D74(EffectEntity *entity);

s32 func_801A1ED8(EffectEntity *entity);

s32 func_801A2088(EffectEntity *entity);

#endif /* EFFECT_EFFECT_099_B8C4_H */
