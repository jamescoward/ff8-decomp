#ifndef EFFECT_EFFECT_088_H
#define EFFECT_EFFECT_088_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect.h"

s32 func_801A028C(s16 arg0);

s32 func_801A0354(s16 arg0);

s32 func_801A0374(s16 arg0);

void func_801A0394(void);

void func_801A03C8(void);

void func_801A04C4(void);

void func_801A052C(void);

void func_801A0590(void);

void func_801A05F0(void);

void effectMatrixIdentity(MATRIX *m);

void effectMatrixRotX(MATRIX *m, s32 angle);

extern u8 D_801EFFF4[];

extern s32 D_801F0008;

extern s32 D_801F000C;

extern s32 D_801F0010;

void func_801A0954(u32 arg0);

void func_801A0A00(void);

void func_801A02D0(EffectEntity *entity);

extern func_800B2A84_List D_801E9B94;

extern u8 D_801E9AC4[];

extern u8 D_801E9BA4[];

extern u8 D_801E8C64[];

extern u8 D_801E9004[];

extern u8 D_801EF284[];

extern u8 D_801EA2B4[];

extern u8 D_801EBEE4[];

extern u8 D_801E8D54[];

extern u8 D_801EEFB4[];

extern u8 D_801E8B94[];

#endif /* EFFECT_EFFECT_088_H */
