#ifndef EFFECT_EFFECT_088_ED4C_H
#define EFFECT_EFFECT_088_ED4C_H

#include "common.h"
#include "effect.h"
#include "effect/lib/pose.h"
#include "effect/effect_088_588C.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "battle/bc_object11.h"
#include "battle.h"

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
} D_801E8B80_Struct;

extern D_801E8B80_Struct D_801E8A14;

extern D_801E8B80_Struct *D_801E8B80;

extern func_800B2A84_List D_801E9D04;

extern func_800B2A84_List D_801E9B94;

extern u8 D_801E9AC4[];

extern u8 D_801E9BA4[];

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x8 - 0x6];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801E8B84_Struct;

extern D_801E8B84_Struct D_801E0570[];

extern D_801E8B84_Struct *D_801E8B84;

extern u8 D_801E8C64[];

extern u8 D_801B7148[];

extern s32 D_801E89F8;

extern BattleSpriteAnim D_801B65A0;

extern BattleSpriteAnim D_801B66E4;

// func_801AEE50 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ u16 unk4E;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ u8 pad5A[0x60 - 0x5A];
} func_801AEE50_arg2;

extern SVECTOR D_801E9D14[];

extern s16 D_801E05F4;

extern s16 D_801E05F6;

extern u8 *D_801E8A04;

extern u8 D_801E9004[];

extern u8 D_801EF284[];

extern u8 D_801EA2B4[];

extern u8 D_801EBEE4[];

extern u8 D_801EEFB4[];

extern u8 D_801E8B94[];

extern u8 D_801E8D54[];

s32 func_801B36E4(EffectEntity *entity);

extern func_800B2A84_List D_801E8D44;

extern func_800B2A84_List D_801E8BF4;

extern func_800B2A84_List D_801EF274;

extern func_800B2A84_List D_801EBED4;

extern func_800B2A84_List D_801EEFA4;

extern func_800B2A84_List D_801EFFE4;

extern func_800B2A84_List D_801E8FD4;

extern u8 *D_801E9AAC;

extern u8 *D_801E9AB4;

extern u8 *D_801E9AB0;

extern u8 *D_801E9AB8;

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[2];
} D_801E05F0_unk0;

typedef struct func_801B16E8_arg0 func_801B16E8_arg0;

typedef struct {
    /** 0x00 */ D_801E05F0_unk0 unk0[4];
    /** 0x50 */ u16 *unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ SVECTOR unk6C;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0xA4 - 0x84];
    /** 0xA4 */ SVECTOR unkA4;
    /** 0xAC */ func_801B16E8_arg0 *unkAC;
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
} D_801E05F0_Struct;

extern D_801E05F0_Struct *D_801E05F0;

EffectEntity *func_801AFC88(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5);

void func_801B2CEC(EffectEntity *entity);

s32 func_801B0950(EffectEntity *entity);

void func_801B052C(void);

s32 func_801B2410(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801B231C_arg1;

s32 func_801B24AC(EffectEntity *entity);

void func_801B29B8(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), func_801B231C_arg1 *arg2, u16 arg3);

void func_801B23DC(EffectEntity *entity, s16 arg1);

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x78 - 0x2A];
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x90 - 0x84];
} func_801B37F4_task;

// unk30 overlaps EffectEntity's fields from unk030 to unk0C4, which hold separate values in other scripts.
// The 0x9C-byte tasks of func_801B36E4 start like the record that func_801A588C draws, and have a battle slot at 0x8C, where
// EffectEntity has a halfword.
typedef struct {
    /** 0x00 */ func_801A588C_arg0 unk0;
    /** 0x54 */ u8 pad54[0x8C - 0x54];
    /** 0x8C */ BattleEffectSlot *unk8C;
    /** 0x90 */ u8 pad90[0x9C - 0x90];
} func_801B35E4_arg0;

/**
 * The 0x474-byte task that func_801AFC88 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x29 - 0x24];
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x50 - 0x2A];
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ u8 pad60[0x74 - 0x60];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[241];
    /** 0x458 */ BattleEffectSlot *unk458;
    /** 0x45C */ u8 pad45C[0x474 - 0x45C];
} func_801AFF5C_arg0;

typedef union {
    EffectEntity entity;
    struct {
        /** 0x000 */ u8 pad0[0x30];
        /** 0x030 */ BattleEffectSlot unk30;
        /** 0x0CC */ EffectMesh unkCC;
        /** 0x0DC */ D_800F05F0_Entry unkDC;
        /** 0x110 */ u8 pad110[0x114 - 0x110];
        /** 0x114 */ VECTOR unk114;
        /** 0x124 */ u8 pad124[0x134 - 0x124];
        /** 0x134 */ s16 unk134;
        /** 0x136 */ u8 pad136[0x13A - 0x136];
        /** 0x13A */ s16 unk13A;
        /** 0x13C */ u8 pad13C[0x13E - 0x13C];
        /** 0x13E */ s16 unk13E;
        /** 0x140 */ u8 pad140[0x160 - 0x140];
    } parts;
} func_801B231C_arg0;

s32 func_801B250C(func_801B231C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

extern s32 D_801E9AA8;

s32 func_801B04D8(void);

s32 func_801B0090(EffectEntity *entity);

s32 func_801B021C(EffectEntity *entity);

void func_801B02CC(s32 arg0);

s32 func_801B1E9C(EffectEntity *entity);

void func_801B2264(func_801B231C_arg0 *arg0, s16 arg1);

s32 func_801B3340(EffectEntity *entity);

s32 func_801B3534(EffectEntity *entity);

s32 func_801B38E0(EffectEntity *entity);

#endif /* EFFECT_EFFECT_088_ED4C_H */
