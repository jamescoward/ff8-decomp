#ifndef EFFECT_EFFECT_009_789C_H
#define EFFECT_EFFECT_009_789C_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"

void func_801A9828(EffectEntity *entity);
void func_801A9954(void);
void func_801A9A38(EffectEntity *entity);
void func_801A9C80(EffectEntity *entity);

extern func_800B2A84_List D_801D3F64;

extern u8 D_801AA6C0[];

// func_801A6AD8 reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801A6AD8_arg2;

extern SVECTOR D_801D3F74[];

extern func_800B2A84_List D_801D6FC4;

extern func_800B2A84_List D_801D3A64;

extern func_800B2A84_List D_801D3CF4;

extern s32 D_801D3D10;

extern u8 *D_801D3D14;

extern u8 *D_801D3D18;

extern u8 *D_801D3D1C;

extern u8 *D_801D3D20;

extern func_800B2A84_List D_801D50A4;

extern func_800B2A84_List D_801D62B4;

extern func_800B2A84_List D_801D6404;

s32 func_801A9F1C(EffectEntity *entity);

void func_801A9A40(EffectEntity *entity);

extern u8 D_801AA23C[];

#endif /* EFFECT_EFFECT_009_789C_H */
