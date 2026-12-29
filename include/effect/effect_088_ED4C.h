#ifndef EFFECT_EFFECT_088_ED4C_H
#define EFFECT_EFFECT_088_ED4C_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"

void func_801B5680(EffectEntity *entity);

typedef struct {
    /** 0x000 */ u8 pad0[0x100];
    /** 0x100 */ s32 unk100;
    /** 0x104 */ u8 pad104[0x164 - 0x104];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801E8B80_Struct;

extern D_801E8B80_Struct *D_801E8B80;

extern func_800B2A84_List D_801E9D04;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x8 - 0x2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801E8B84_Struct;

extern D_801E8B84_Struct *D_801E8B84;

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

#endif /* EFFECT_EFFECT_088_ED4C_H */
