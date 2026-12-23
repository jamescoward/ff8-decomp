/**
 * @file effect_102_0044.c
 * @brief Thundara
 */
#include "common.h"
#include "psxsdk/libgpu.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_102_0044.h"

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102_0044", func_801A0044);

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
