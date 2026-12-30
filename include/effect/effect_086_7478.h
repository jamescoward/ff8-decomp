#ifndef EFFECT_EFFECT_086_7478_H
#define EFFECT_EFFECT_086_7478_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "effect/lib/particle.h"

void func_801AD674(EffectEntity *entity);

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
} D_801E2820_Struct;

extern D_801E2820_Struct *D_801E2820;

extern func_800B2A84_List D_801E2EE4;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801E2824_Struct;

extern D_801E2824_Struct *D_801E2824;

extern D_801E2824_Struct D_801DBD60[];

extern D_801E2820_Struct D_801E26B4;

extern u8 D_801B2938[];

extern s32 D_801E2698;

extern BattleSpriteAnim D_801AE204;

// func_801A757C reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801A757C_arg2;

extern SVECTOR D_801E2EF4[];

extern s16 D_801DBDA4;

extern s16 D_801DBDA6;

void func_801AD67C(EffectEntity *entity);

extern func_800B2A84_List D_801E29E4;

extern func_800B2A84_List D_801E2894;

extern func_800B2A84_List D_801E7854;

extern func_800B2A84_List D_801E5334;

extern func_800B2A84_List D_801E76E4;

extern func_800B2A84_List D_801E9244;

extern func_800B2A84_List D_801E2C74;

extern u8 *D_801E26A0;

extern MATRIX *D_801E269C;

extern u8 *D_801E2C8C;

extern u8 *D_801E2C94;

extern u8 *D_801E2C90;

extern u8 *D_801E2C98;

s32 func_801ADB30(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ EffectPrimColor unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ SVECTOR unk54[2];
    /** 0x64 */ u8 pad64[0x74 - 0x64];
    /** 0x74 */ SVECTOR unk74[2];
} func_801ABCE0_arg0;

#endif /* EFFECT_EFFECT_086_7478_H */
