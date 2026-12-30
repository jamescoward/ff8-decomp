#ifndef EFFECT_EFFECT_090_6E64_H
#define EFFECT_EFFECT_090_6E64_H

#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "effect/lib/pose.h"
#include "psxsdk/libgte.h"

void func_8019D1E0(EffectEntity *entity);

void func_8019B67C(EffectEntity *entity);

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

void func_8019D1E8(EffectEntity *entity);

extern s16 D_8019E298;

extern s16 D_8019E29A;

extern func_800B2A84_List D_801A5FF8;

extern func_800B2A84_List D_801A5EA8;

extern func_800B2A84_List D_801AB048;

extern func_800B2A84_List D_801AAEE8;

extern u8 *D_801A5CBC;

extern MATRIX *D_801A5CB8;

extern u8 *D_801A6020;

extern u8 *D_801A6028;

extern u8 *D_801A6024;

extern u8 *D_801A602C;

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
        /** 0x124 */ u8 pad124[0x13E - 0x124];
        /** 0x13E */ s16 unk13E;
        /** 0x140 */ u8 pad140[0x148 - 0x140];
    } parts;
} func_8019A568_arg0;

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

s32 func_8019D70C(EffectEntity *entity);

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

typedef struct {
    /** 0x00 */ D_8019E294_unk0 unk0[4];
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
} D_8019E294_Struct;

extern D_8019E294_Struct *D_8019E294;

#endif /* EFFECT_EFFECT_090_6E64_H */
