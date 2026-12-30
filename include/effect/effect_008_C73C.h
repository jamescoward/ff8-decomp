#ifndef EFFECT_EFFECT_008_C73C_H
#define EFFECT_EFFECT_008_C73C_H

#include "common.h"
#include "effect.h"

#define FUNC_801AC73C_ROWS 17
#define FUNC_801AC73C_COLUMNS 4

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ SVECTOR unk30;
    /** 0x38 */ SVECTOR unk38;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ CVECTOR unk44;
    /** 0x48 */ CVECTOR unk48;
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ u8 pad56[0x58 - 0x56];
} D_801DE638_Struct;

#define D_801DE674_END 0x7F

extern D_801DE638_Struct *D_801DE638;

extern s16 D_801DE668[];

void func_801AC73C(SVECTOR *arg0, s16 arg1);

void func_801ACADC(SVECTOR *arg0, s16 arg1);

s32 func_801AD124(void);

#endif /* EFFECT_EFFECT_008_C73C_H */
