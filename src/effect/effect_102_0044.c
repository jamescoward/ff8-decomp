/**
 * @file effect_102_0044.c
 * @brief Thundara
 */
#include "common.h"
#include "psxsdk/libgpu.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_102_0044.h"

static void func_801A0044(s16 arg0, MATRIX *arg1, s16 arg2);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
} func_801A0320_arg0;

static void func_801A0044(s16 arg0, MATRIX *arg1, s16 arg2) {
    s32 sin;
    s32 cos;

    sin = (rsin(arg0) * arg2) >> 12;
    cos = (rcos(arg0) * arg2) >> 12;
    arg1->m[0][0] = arg2;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = -sin;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = sin;
    arg1->m[2][2] = cos;
}

static POLY_F4 *func_801A00E4(u32 *arg0, POLY_F4 *arg1) {
    arg1->x1 = arg1->x3 = 320;
    arg1->x2 = arg1->x0 = 0;
    arg1->y0 = arg1->y1 = 0;
    arg1->y2 = arg1->y3 = 216;
    *(u32 *)&arg1->r0 = *arg0;
    setlen(arg1, 5);
    setcode(arg1, 0x2A);
    addPrim(&D_800FA5E8->frontOT[3], arg1);
    return arg1 + 1;
}

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A016C);

static s32 func_801A0320(func_801A0320_arg0 *arg0) {
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, 0xC00, -0x300);
    prim->anim = &D_801C9F84;
    prim->frame = arg0->unkC & 7;
    prim->flags = 0;
    D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return arg0->unkC > 7 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A03CC);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A0508);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A0644);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A0764);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A0FF0);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A1258);
