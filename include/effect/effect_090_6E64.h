#ifndef EFFECT_EFFECT_090_6E64_H
#define EFFECT_EFFECT_090_6E64_H

#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "effect/lib/pose.h"
#include "psxsdk/libgte.h"

void func_8019D1E0(EffectEntity *entity);

void func_80198188(EffectEntity *entity);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
} func_8019AF38_arg1;

void func_8019AF38(BattleEffectSlot *arg0, func_8019AF38_arg1 *arg1);

s32 func_8019B8C8(EffectEntity *entity);

void func_8019C2D8(EffectEntity *entity);

void func_8019C3F8(EffectEntity *entity);

void func_8019C480(EffectEntity *entity);

void func_8019C3A0(EffectEntity *entity);

void func_8019B67C(EffectEntity *entity);

void func_8019B7D8(EffectEntity *entity);

void func_8019B810(EffectEntity *entity);

void func_8019B780(EffectEntity *entity);

typedef struct {
    /** 0x000 */ u8 *unk0[32];
    /** 0x080 */ u8 *unk80[32];
    /** 0x100 */ u8 *unk100;
    /** 0x104 */ u8 *unk104[4];
    /** 0x114 */ u8 *unk114[4];
    /** 0x124 */ u8 *unk124[8];
    /** 0x144 */ u8 *unk144[8];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ s16 unk166;
    /** 0x168 */ s16 unk168;
    /** 0x16A */ u8 unk16A;
} D_801A5E34_Struct;

extern D_801A5E34_Struct *D_801A5E34;

extern D_801A5E34_Struct D_801A5CC8;

extern u8 *D_801A5CC0;

extern func_800B2A84_List D_801A6278;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x8 - 0x6];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801A5E38_Struct;

extern D_801A5E38_Struct *D_801A5E38;

extern D_801A5E38_Struct D_8019E254[];

extern u8 D_801CEDC0[];

extern s32 D_801A5CB4;

extern s32 D_801A5CB0;

// func_80196F68 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x0A];
    /** 0x56 */ s16 unk56;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ u8 pad5A[2];
} func_80196F68_arg2;

extern SVECTOR D_801A6288[];

extern func_800B2A84_List D_801ABA98;

extern s16 D_8019E298;

extern s16 D_8019E29A;

extern func_800B2A84_List D_801A5FF8;

extern func_800B2A84_List D_801A5EA8;

extern func_800B2A84_List D_801AB048;

extern func_800B2A84_List D_801AAEE8;

extern u8 D_801ABBB4[];

extern u8 *D_801A5CBC;

extern MATRIX *D_801A5CB8;

extern u8 *D_801A6020;

extern u8 *D_801A6028;

extern u8 *D_801A6024;

extern u8 *D_801A602C;

extern s32 D_801A601C;

/**
 * The 0x520-byte task that func_80197DD0 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x94 */ s32 unk94[291];
} func_80197DD0_task;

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
        /** 0x124 */ SVECTOR unk124;
        /** 0x12C */ u8 pad12C[0x134 - 0x12C];
        /** 0x134 */ s16 unk134;
        /** 0x136 */ u8 pad136[0x13A - 0x136];
        /** 0x13A */ s16 unk13A;
        /** 0x13C */ s16 unk13C;
        /** 0x13E */ s16 unk13E;
        /** 0x140 */ SVECTOR unk140;
    } parts;
} func_8019A568_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_8019A568_arg1;

extern func_800B2A84_List D_801A6108;

extern u8 D_801A6038[];

extern u8 D_801A6118[];

extern u8 D_801A5F18[];

extern u8 D_801A5E48[];

extern u8 D_801A7E78[];

extern u8 D_801AB058[];

extern u8 D_801AAEF8[];

extern u8 D_801DF1E0[];

extern u8 D_801E7600[];

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[2];
} D_8019E294_unk0;

typedef struct func_80199A80_arg0 func_80199A80_arg0;

typedef struct {
    /** 0x00 */ D_8019E294_unk0 unk0[4];
    /** 0x50 */ u16 *unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ SVECTOR unk6C;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0xA4 - 0x84];
    /** 0xA4 */ SVECTOR unkA4;
    /** 0xAC */ func_80199A80_arg0 *unkAC;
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
} D_8019E294_Struct;

extern D_8019E294_Struct *D_8019E294;

void func_8019C96C(func_8019A568_arg0 *arg0);

void func_80197DD0(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5);

s32 func_80198368(EffectEntity *entity);

void func_801988E0(void);

s32 func_80198CE8(EffectEntity *entity);

void func_8019A568(func_8019A568_arg0 *arg0, func_8019A568_arg1 *arg1, u16 arg2);

void func_8019B0AC(EffectEntity *entity);

s32 func_8019BA84(EffectEntity *entity);

s32 func_8019BF88(EffectEntity *entity);

s32 func_8019CA0C(EffectEntity *entity);

s32 func_8019CC54(EffectEntity *entity);

s32 func_8019CD84(EffectEntity *entity);

s32 func_8019D11C(EffectEntity *entity);

#endif /* EFFECT_EFFECT_090_6E64_H */
