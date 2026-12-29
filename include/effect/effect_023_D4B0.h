#ifndef EFFECT_EFFECT_023_D4B0_H
#define EFFECT_EFFECT_023_D4B0_H

#include "common.h"
#include "battle.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "effect/lib/pose.h"
#include "effect/lib/tint.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x20 - 0x10];
    /** 0x20 */ s32 unk20[D_800EF2D0_COUNT];
    /** 0x3C */ u8 pad3C[0x40 - 0x3C];
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ u8 pad4E[0x54 - 0x4E];
} D_801AF5F0_Struct;

extern D_801AF5F0_Struct *D_801AF5F0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ SVECTOR unk30;
} D_801D8754_Struct;

extern D_801D8754_Struct *D_801D8754;

extern s16 D_801D8760;
extern s16 D_801D8762;
extern EffectTintStep D_801D8764[];

extern func_800B2A84_List D_801D88D4;
extern func_800B2A84_List D_801D8B64;
extern func_800B2A84_List D_801D8F44;
extern func_800B2A84_List D_801DB5C4;
extern func_800B2A84_List D_801DBA94;

extern u8 *D_801D8E58;
extern u8 *D_801D8E5C;
extern u8 *D_801D8E60;
extern u8 *D_801D8E64;
extern u8 *D_801D8E68;

extern EffectPoseModel D_801DF828;
extern EffectPoseModel D_801E1784;
extern EffectPoseModel D_801E2D18;

void func_801AEDBC(EffectEntity *entity);
s32 func_801AF2C4(EffectEntity *entity);

extern func_800B2A84_List D_801D90B4;

extern u8 D_801AFB34[];

extern BattleSpriteAnim D_801AF6FC;

// func_801AC6E8 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x38 - 0x20];
    /** 0x38 */ CVECTOR unk38;
    /** 0x3C */ u8 pad3C[0x44 - 0x3C];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ s16 unk4E;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ u8 pad5A[0x60 - 0x5A];
} func_801AC6E8_arg2;

extern SVECTOR D_801D90C4[];

void func_801AEDC4(EffectEntity *entity);

#endif /* EFFECT_EFFECT_023_D4B0_H */
