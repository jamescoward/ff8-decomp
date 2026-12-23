/**
 * @file effect_003_0044.c
 * @brief Thunder
 */
#include "common.h"
#include "psxsdk/libgte.h"

static void func_801A0044(s16 arg0, MATRIX *arg1);

static void func_801A0044(s16 arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_003/nonmatchings/effect_003_0044", func_801A00B8);

INCLUDE_ASM("asm/ovl/effect_003/nonmatchings/effect_003_0044", func_801A0140);

INCLUDE_ASM("asm/ovl/effect_003/nonmatchings/effect_003_0044", func_801A05D0);

INCLUDE_ASM("asm/ovl/effect_003/nonmatchings/effect_003_0044", func_801A07E0);
