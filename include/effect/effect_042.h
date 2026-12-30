#ifndef EFFECT_EFFECT_042_H
#define EFFECT_EFFECT_042_H

#include "common.h"
#include "battle/bc_object9.h"
#include "effect.h"
#include "effect/lib/pose.h"
#include "psxsdk/libgte.h"

extern func_800B2A84_List D_801DD030;

s32 func_801ADD60(EffectEntity *entity);

// func_801AC9A4 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801AC9A4_arg2;

extern SVECTOR D_801DD040[];

extern func_800B2A84_List D_801E9B90;

extern u8 D_801AE5A8[];

extern EffectPoseModel D_801AEF64;

extern EffectPoseModel D_801B07F4;

extern u8 D_801B1BA0[];

extern u8 *D_801DC5B0;

extern s32 D_801DCDD4;

extern u8 *D_801DCDD8;

extern u8 *D_801DCDDC;

extern u8 *D_801DCDE0;

extern u8 *D_801DCDE4;

s32 func_801AE290(EffectEntity *entity);

#endif /* EFFECT_EFFECT_042_H */
