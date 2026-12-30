#ifndef EFFECT_EFFECT_098_A928_H
#define EFFECT_EFFECT_098_A928_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"

void func_801A00A0(EffectEntity *entity);
void func_8019DBB4(void);

typedef struct {
    /** 0x000 */ u8 pad0[0x100];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801CA558_Struct;

extern D_801CA558_Struct *D_801CA558;

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[2];
} D_801CA1F8_unk0;

typedef struct {
    /** 0x000 */ D_801CA1F8_unk0 unk0[4];
    /** 0x050 */ u8 pad50[0xEC - 0x50];
} D_801CA1F8_Struct;

extern D_801CA1F8_Struct *D_801CA1F8;

extern func_800B2A84_List D_801CB1AC;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801CA55C_Struct;

extern D_801CA55C_Struct *D_801CA55C;

extern u8 D_801A12B0[];

extern s32 D_801CA3D0;

extern func_800B2A84_List D_801CF03C;

// func_8019AABC reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_8019AABC_arg2;

extern SVECTOR D_801CB1BC[];

extern func_800B2A84_List D_801D11DC;

void func_801A00A8(EffectEntity *entity);

extern u8 *D_801CA3DC;

extern func_800B2A84_List D_801CA71C;

extern func_800B2A84_List D_801CA5CC;

extern func_800B2A84_List D_801CEEEC;

extern u8 *D_801CAF54;

extern u8 *D_801CAF5C;

extern u8 *D_801CAF58;

extern u8 *D_801CAF60;

extern s32 D_801CAF50;

s32 func_801A063C(EffectEntity *entity);

#endif /* EFFECT_EFFECT_098_A928_H */
