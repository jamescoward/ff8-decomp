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

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A0320);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A03CC);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A0508);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A0644);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A0764);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A0FF0);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A1258);
