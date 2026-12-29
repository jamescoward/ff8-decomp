/**
 * @file effect_104_3048.c
 * @brief Blizzaga
 */
#include "common.h"
#include "effect/effect_104_3048.h"

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A3048);

static void func_801A30EC(s16 arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A3160);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A320C);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A337C);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A34A0);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A3630);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A36F4);

static void func_801A3A60(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->vx = (rcos(arg1) * arg3) >> 14;
    arg0->vy = (rsin(arg1) * arg3) >> 14;
    arg0->vz = (arg2 >> 2) - arg2;
}

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A3AE4);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A3BC4);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A3EC8);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A3F48);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A42FC);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A45A0);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A55C0);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104_3048", func_801A5A48);
