/**
 * @file effect_322_341C.c
 * @brief Zan
 */
#include "common.h"
#include "effect/effect_322_341C.h"
#include "effect/lib/fill.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"

extern s32 D_801A5F44[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ MATRIX unk10;
} func_801A3728_arg0;

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801A791C_data;

extern D_801A791C_data D_801A791C;

extern D_801A791C_data *D_801A7914;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4460_arg0;

extern func_801A4460_arg0 D_801A78F4;

extern func_800B2A84_List D_801A78E4;

extern BattleEffectSlot *D_801A7890;

extern EffectAnimSet *D_801A788C;

extern u8 D_801A7608[];

s32 func_801A4460(func_801A4460_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322_341C", func_801A341C);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322_341C", func_801A34CC);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322_341C", func_801A36B8);

s32 func_801A3728(func_801A3728_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim;
    s32 level;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    CompMatrix(&D_800F02C8, &arg0->unk10, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->depth = rsin((arg0->unkC << 10) / 8);
    if (arg0->unkE < ONE) {
        prim->depth = ONE - ((arg0->unkE * (ONE - prim->depth)) >> 12);
    }
    prim->unk08.cv.r = prim->unk08.cv.g = 0;
    level = (ONE - prim->depth) >> 4;
    if (level >= 0x100) {
        level = 0xFF;
    }
    prim->flags = 0xF0;
    prim->dispatch = D_801A5F44;
    prim->unk08.cv.b = level;
    prim->depth = prim->depth;
    D_801A7908 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801A7908);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unkC++;
    return arg0->unkC >= 8 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322_341C", func_801A3860);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322_341C", func_801A4460);

func_800B2A84_List *func_801A46CC(EffectAnimSet *arg0) {
    func_801A4460_arg0 *task;

    func_800BB084(&D_801A791C);
    D_801A7914 = &D_801A791C;
    D_801A788C = arg0;
    D_801A7890 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A78E4, &D_801A78F4, sizeof(D_801A78F4), 1);
    task = func_800B2A84(&D_801A78E4, func_801A4460);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A7608);
    return &D_801A78E4;
}
