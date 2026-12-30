#ifndef EFFECT_EFFECT_095_C708_H
#define EFFECT_EFFECT_095_C708_H

#include "common.h"
#include "effect.h"
#include "effect/lib/pose.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "effect/lib/tint.h"
#include "battle.h"

void func_801A2A5C(EffectEntity *entity);
void func_801A3D5C(EffectEntity *entity);
void func_801A6E9C(EffectEntity *entity);
void func_801A7C08(EffectEntity *entity);
void func_801A8050(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801A1788_arg1;

typedef struct {
    /** 0x000 */ u8 *unk0[32];
    /** 0x080 */ u8 *unk80[32];
    /** 0x100 */ u8 *unk100;
    /** 0x104 */ union {
        /** 0x00 */ u8 *ptr[4];
        struct {
            /** 0x00 */ u8 *unk104;
            /** 0x04 */ u8 *unk108;
            /** 0x08 */ s32 *unk10C;
            /** 0x0C */ u8 *unk110;
        } parts;
    } unk104;
    /** 0x114 */ union {
        /** 0x00 */ u8 *ptr[4];
        /** 0x00 */ func_801A1788_arg1 *model;
    } unk114;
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
            /** 0x1C */ u8 *unk140;
        } parts;
    } unk124;
    /** 0x144 */ union {
        /** 0x00 */ u8 *ptr[8];
        /** 0x00 */ BattleSpriteAnim *anims[8];
    } unk144;
    /** 0x164 */ s16 unk164;
    /** 0x166 */ s16 unk166;
    /** 0x168 */ s16 unk168;
    /** 0x16A */ u8 unk16A;
} D_801C38AC_Struct;

extern D_801C38AC_Struct *D_801C38AC;

extern D_801C38AC_Struct D_801C3740;

extern s32 D_801C3720;

extern func_800B2A84_List D_801C5D30;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x8 - 0x6];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801C38B0_Struct;

extern D_801C38B0_Struct *D_801C38B0;

extern D_801C38B0_Struct D_801C3108[];

extern EffectPoseModel D_801D4F64;

extern u8 D_801A9EE0[];

extern SVECTOR D_801C4010;

extern VECTOR D_801C4020;

extern s32 D_801C3724;

extern BattleSpriteAnim D_801A9B30;

extern BattleSpriteAnim D_801A96B4;

extern BattleSpriteAnim D_801A9860;

extern BattleSpriteAnim D_801A99B8;

extern BattleSpriteAnim D_801A9C5C;

extern BattleSpriteAnim D_801A9D54;

extern u8 D_801D3CD0[];

extern SVECTOR D_801C4030;

#define D_801C328C_END 0x7FFF

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
} D_801C328C_Struct;

extern D_801C328C_Struct D_801C328C[];

extern func_800B2A84_List D_801D0A00;

// func_8019C80C reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_8019C80C_arg2;

extern SVECTOR D_801C5D40[];

extern u8 *D_801C3730;

extern func_800B2A84_List D_801C3A70;

extern func_800B2A84_List D_801C3920;

extern func_800B2A84_List D_801D33B0;

extern func_800B2A84_List D_801CF130;

extern func_800B2A84_List D_801D08B0;

extern func_800B2A84_List D_801C3D00;

extern u8 *D_801C5AD8;

extern u8 *D_801C5AE0;

extern u8 *D_801C5ADC;

extern u8 *D_801C5AE4;

extern s32 D_801C5AD4;

extern u8 D_801C5BD0[];

extern u8 D_801C3990[];

extern u8 D_801C4050[];

extern u8 D_801D0A10[];

extern u8 D_801C90F0[];

extern u8 D_801CF140[];

extern u8 D_801C3A80[];

extern u8 D_801D08C0[];

extern u8 D_801C38C0[];

extern u8 D_801C5AF0[];

extern func_800B2A84_List D_801C5BC0;

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[2];
} D_801C3288_unk0;

typedef struct {
    /** 0x00 */ D_801C3288_unk0 unk0[4];
    /** 0x50 */ u16 *unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ SVECTOR unk6C;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0xA4 - 0x84];
    /** 0xA4 */ SVECTOR unkA4;
    /** 0xAC */ struct func_801A0178_arg0 *unkAC;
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
} D_801C3288_Struct;

extern D_801C3288_Struct *D_801C3288;

s32 func_801A7F8C(EffectEntity *entity);

void func_801A1E7C(EffectEntity *entity);

s32 func_8019F3E0(EffectEntity *entity);

void func_8019EF8C(void);

// unk30 to unk38 are three words here, where EffectEntity has two SVECTORs that other scripts use.
typedef union {
    EffectEntity entity;
    struct {
        /** 0x00 */ u8 pad0[0x30];
        /** 0x30 */ s32 unk30;
        /** 0x34 */ s32 unk34;
        /** 0x38 */ s32 unk38;
        /** 0x3C */ u8 pad3C[0x48 - 0x3C];
        /** 0x48 */ s16 unk48;
        /** 0x4A */ u8 pad4A[0x60 - 0x4A];
        /** 0x60 */ u16 unk60;
    } parts;
} func_801A4A14_arg0;

// The task keeps vector arrays at 0x6C and 0xAC, where EffectEntity has separate fields.
typedef union {
    EffectEntity entity;
    struct {
        /** 0x00 */ u8 pad0[0x6C];
        /** 0x6C */ SVECTOR unk6C[4];
        /** 0x8C */ u8 pad8C[0xAC - 0x8C];
        /** 0xAC */ SVECTOR unkAC[4];
        /** 0xCC */ s16 unkCC[4];
        /** 0xD4 */ s16 unkD4[4];
    } parts;
} func_801A3080_arg0;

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
} func_801A1788_arg0;

void func_801A1788(func_801A1788_arg0 *arg0, func_801A1788_arg1 *arg1, u16 arg2);

EffectEntity *func_8019D7E8(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                            s16 arg3, s16 arg4, s16 arg5);

s32 func_8019DC14(EffectEntity *entity);
s32 func_8019DDC8(EffectEntity *entity);
s32 func_8019E04C(EffectEntity *entity);
s32 func_801A7618(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad0[0x24];
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ union {
        EffectTintStep step;
        u32 word;
    } unk30;
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_801A0C50_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x24];
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ union {
        EffectTintStep step;
        u32 word;
    } unk30;
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_801A08C8_arg0;

s32 func_8019E250(EffectEntity *entity);

s32 func_8019E414(EffectEntity *entity);

s32 func_8019E654(EffectEntity *entity);

s32 func_8019E8B8(EffectEntity *entity);

s32 func_8019EAE8(EffectEntity *arg0);

s32 func_8019EC8C(EffectEntity *entity);

s32 func_801A10FC(EffectEntity *entity);

s32 func_801A276C(EffectEntity *entity);

s32 func_801A2EF8(EffectEntity *entity);

s32 func_801A34C4(EffectEntity *entity);

s32 func_801A3A14(EffectEntity *entity);

s32 func_801A4658(EffectEntity *entity);

s32 func_801A4968(EffectEntity *entity);

s32 func_801A4F30(EffectEntity *entity);

s32 func_801A5410(EffectEntity *entity);

s32 func_801A67B0(EffectEntity *arg0);

s32 func_801A6EA4(EffectEntity *entity);

s32 func_801A7024(EffectEntity *entity);

#endif /* EFFECT_EFFECT_095_C708_H */
