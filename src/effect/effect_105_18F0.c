/**
 * @file effect_105_18F0.c
 * @brief Thundaga
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_105_18F0.h"

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A18F0);

static void func_801A1C84(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = ONE;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = -sin;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = sin;
    arg1->m[2][2] = cos;
}

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A1CF8);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A20D8);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2294);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2698);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A29EC);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2ACC);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2BAC);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2CB4);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2E5C);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2F54);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A30F8);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A32A4);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A33B8);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A346C);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A34FC);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A3B94);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A3BF4);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A3F94);
