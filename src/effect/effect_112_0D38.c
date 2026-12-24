/**
 * @file effect_112_0D38.c
 * @brief Meteor Barret (Zell's Finisher)
 */
#include "common.h"
#include "effect/effect_112_0D38.h"

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A0D38);

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A1130);

static void func_801A1238(s16 arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A12AC);

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A1360);

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A14C4);

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A15AC);

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A1698);

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A16F4);

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A1790);

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A2EEC);

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A3248);
