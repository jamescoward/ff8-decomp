#ifndef EFFECT_EFFECT_045_6820_H
#define EFFECT_EFFECT_045_6820_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "effect/lib/pose.h"
#include "psxsdk/libgte.h"

void func_801A744C(EffectEntity *entity);

extern func_800B2A84_List D_801D13C0;

// func_801A5A3C reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801A5A3C_arg2;

extern EffectPoseModel D_801D2120;

extern EffectPoseModel D_801D3D94;

extern SVECTOR D_801D13D0[];

extern func_800B2A84_List D_801D0EC0;

extern MATRIX D_801D0D40;

extern func_800B2A84_List D_801D1870;

extern func_800B2A84_List D_801D20F0;

extern func_800B2A84_List D_801D1150;

extern u8 *D_801D0D6C;

extern MATRIX *D_801D0D68;

extern u8 *D_801D1170;

extern u8 *D_801D1178;

extern u8 *D_801D1174;

extern u8 *D_801D117C;

extern s32 D_801D116C;

s32 func_801A78C4(EffectEntity *entity);

extern u8 D_801A7B84[];

void func_801A7454(EffectEntity *entity);

#endif /* EFFECT_EFFECT_045_6820_H */
