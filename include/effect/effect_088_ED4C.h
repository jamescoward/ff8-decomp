#ifndef EFFECT_EFFECT_088_ED4C_H
#define EFFECT_EFFECT_088_ED4C_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"

void func_801B5680(EffectEntity *entity);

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
    /** 0x4C */ u8 pad4C[0x14];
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

void func_801B5688(EffectEntity *entity);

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

s32 func_801B5C8C(EffectEntity *entity);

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

typedef struct {
    /** 0x00 */ D_801E05F0_unk0 unk0[4];
    /** 0x50 */ u8 pad50[0x54 - 0x50];
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ u8 pad64[0xCE - 0x64];
    /** 0xCE */ s16 unkCE;
    /** 0xD0 */ u8 padD0[0xD8 - 0xD0];
    /** 0xD8 */ s16 unkD8;
    /** 0xDA */ s16 unkDA;
    /** 0xDC */ s16 unkDC;
    /** 0xDE */ s16 unkDE;
    /** 0xE0 */ s16 unkE0;
    /** 0xE2 */ u8 padE2[0xE6 - 0xE2];
    /** 0xE6 */ s16 unkE6;
    /** 0xE8 */ u8 padE8[0xEC - 0xE8];
} D_801E05F0_Struct;

extern D_801E05F0_Struct *D_801E05F0;

#endif /* EFFECT_EFFECT_088_ED4C_H */
