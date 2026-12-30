#ifndef EFFECT_EFFECT_047_C808_H
#define EFFECT_EFFECT_047_C808_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "effect/lib/pose.h"
#include "psxsdk/libgte.h"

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
} D_801D955C_Struct;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x8 - 0x6];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801D9560_Struct;

extern D_801D955C_Struct *D_801D955C;

extern D_801D9560_Struct *D_801D9560;

extern D_801D9560_Struct D_801D936C[];

extern D_801D955C_Struct D_801D93F0;

extern EffectPoseModel D_801DE630;

extern EffectPoseModel D_801E1468;

extern EffectPoseModel D_801E42A0;

extern u8 D_801DCCA0[];

void func_801AE044(s32 arg0);

void func_801AF4C0(EffectEntity *entity);

extern func_800B2A84_List D_801D9F00;

extern u8 D_801B0144[];

extern s32 D_801D93D4;

// func_801AC90C reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801AC90C_arg2;

extern SVECTOR D_801D9F10[];

extern u8 *D_801D93E0;

extern func_800B2A84_List D_801DCC70;

extern s16 D_801D93BC;

extern s16 D_801D93BE;

void func_801AF4C8(EffectEntity *entity);

extern func_800B2A84_List D_801D9720;

extern func_800B2A84_List D_801D95D0;

extern func_800B2A84_List D_801DC4C0;

extern func_800B2A84_List D_801D99B0;

extern u8 *D_801D9CA8;

extern u8 *D_801D9CB0;

extern u8 *D_801D9CAC;

extern u8 *D_801D9CB4;

extern s32 D_801D9CA4;

s32 func_801AFA14(EffectEntity *entity);

extern u8 D_801AFD90[];

#endif /* EFFECT_EFFECT_047_C808_H */
