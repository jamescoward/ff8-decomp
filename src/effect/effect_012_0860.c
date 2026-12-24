/**
 * @file effect_012_0860.c
 * @brief Blade Shot
 */
#include "common.h"
#include "effect/effect_012_0860.h"

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012_0860", func_801A0860);

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012_0860", func_801A08EC);

static void func_801A09A0(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = sin;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = ONE;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = -sin;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = cos;
}

static void func_801A0A14(s16 arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012_0860", func_801A0A88);

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012_0860", func_801A0AE4);

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012_0860", func_801A0B1C);

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012_0860", func_801A0BC0);

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012_0860", func_801A0CE0);

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012_0860", func_801A0EC8);

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012_0860", func_801A1020);

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012_0860", func_801A1184);

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012_0860", func_801A2228);
