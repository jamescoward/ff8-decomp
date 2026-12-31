#ifndef EFFECT_EFFECT_085_D2D0_H
#define EFFECT_EFFECT_085_D2D0_H

#include "common.h"
#include "effect/lib/pose.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ u8 pad3C[0x4C - 0x3C];
    /** 0x4C */ BattleSpriteAnim *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ u8 pad52[0x54 - 0x52];
    /** 0x54 */ SVECTOR unk54[4];
    /** 0x74 */ SVECTOR unk74[4];
    /** 0x94 */ SVECTOR unk94[4];
    /** 0xB4 */ SVECTOR unkB4[4];
    /** 0xD4 */ s16 unkD4[4];
    /** 0xDC */ s16 unkDC;
    /** 0xDE */ s16 unkDE;
    /** 0xE0 */ s16 unkE0;
    /** 0xE2 */ u8 padE2[0xE4 - 0xE2];
} func_801B20F8_task;

extern BattleSpriteAnim D_801B4074;

extern BattleSpriteAnim D_801B40D4;

extern BattleSpriteAnim D_801B4134;

void func_801B1F58(func_801B20F8_task *arg0);

void func_801B171C(func_801B20F8_task *arg0);

void func_801B1864(EffectEntity *entity);

void func_801B1DFC(func_801B20F8_task *arg0);

void func_801B1E30(func_801B20F8_task *arg0);

void func_801B1F88(EffectEntity *entity);

void func_801B1FFC(EffectEntity *entity);

void func_801B2068(func_801B20F8_task *arg0);

void func_801B31CC(EffectEntity *entity);
void func_801B2D64(EffectEntity *entity);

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
} D_801E2CBC_Struct;

extern D_801E2CBC_Struct D_801E2B50;

extern D_801E2CBC_Struct *D_801E2CBC;

extern func_800B2A84_List D_801E3BA0;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x8 - 0x6];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801E2CC0_Struct;

extern D_801E2CC0_Struct D_801E290C[];

extern D_801E2CC0_Struct *D_801E2CC0;

extern u8 D_801B96E4[];

extern s32 D_801E2B34;

extern SVECTOR D_801E3BB0[];

extern u8 *D_801E2B40;

extern func_800B2A84_List D_801E2E80;

extern func_800B2A84_List D_801E2D30;

extern func_800B2A84_List D_801E4340;

extern func_800B2A84_List D_801E78C0;

extern func_800B2A84_List D_801E8A00;

extern func_800B2A84_List D_801E3110;

extern u8 *D_801E3948;

extern u8 *D_801E3950;

extern u8 *D_801E394C;

extern u8 *D_801E3954;

extern s32 D_801E3944;

extern u8 D_801B3CD0[];

extern u8 D_801B3E60[];

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[2];
} D_801E295C_unk0;

typedef struct func_801B0160_arg0 func_801B0160_arg0;

typedef struct {
    /** 0x00 */ D_801E295C_unk0 unk0[4];
    /** 0x50 */ u16 *unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ SVECTOR unk6C;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0xA4 - 0x84];
    /** 0xA4 */ SVECTOR unkA4;
    /** 0xAC */ func_801B0160_arg0 *unkAC;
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
} D_801E295C_Struct;

extern D_801E295C_Struct *D_801E295C;

s32 func_801B30F0(EffectEntity *entity);

void func_801B0CDC(EffectEntity *entity);

s32 func_801AF3C8(EffectEntity *entity);

void func_801AEFB0(void);

s32 func_801AE940(EffectEntity *entity);

s32 func_801AECA4(EffectEntity *entity);

s32 func_801B1294(EffectEntity *entity);

s32 func_801B148C(EffectEntity *entity);

s32 func_801B166C(EffectEntity *entity);

s32 func_801B1D5C(EffectEntity *entity);

s32 func_801B248C(EffectEntity *entity);

s32 func_801B2730(EffectEntity *entity);

s32 func_801B2A14(EffectEntity *entity);

/**
 * The 0x2DC-byte task that func_801AE3B0 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to 0x2C4 it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ u8 pad28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A[0x50 - 0x2A];
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ SVECTOR unk68;
    /** 0x70 */ u8 pad70[0x74 - 0x70];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x8A - 0x84];
    /** 0x8A */ s16 unk8A;
    /** 0x8C */ u8 pad8C[0x94 - 0x8C];
    /** 0x94 */ s32 unk94[140];
    /** 0x2C4 */ s16 unk2C4;
    /** 0x2C6 */ s16 unk2C6;
    /** 0x2C8 */ u8 pad2C8[0x2CC - 0x2C8];
    /** 0x2CC */ s16 unk2CC;
    /** 0x2CE */ s16 unk2CE;
    /** 0x2D0 */ s16 unk2D0;
    /** 0x2D2 */ u8 pad2D2[0x2D4 - 0x2D2];
    /** 0x2D4 */ s16 unk2D4;
    /** 0x2D6 */ s16 unk2D6;
    /** 0x2D8 */ s16 unk2D8;
    /** 0x2DA */ s16 unk2DA;
} func_801AE684_arg0;

func_801AE684_arg0 *func_801AE3B0(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5);

s32 func_801B1EAC(func_801B20F8_task *arg0);

extern EffectPoseModel D_801EC814;

extern EffectPoseModel D_801EFD5C;

#endif /* EFFECT_EFFECT_085_D2D0_H */
