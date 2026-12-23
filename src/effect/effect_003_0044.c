/**
 * @file effect_003_0044.c
 * @brief Thunder
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "battle.h"

static void func_801A0044(s16 arg0, MATRIX *arg1);
static POLY_F4 *func_801A00B8(u32 *arg0, POLY_F4 *arg1);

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

static POLY_F4 *func_801A00B8(u32 *arg0, POLY_F4 *arg1) {
    arg1->x1 = arg1->x3 = 320;
    arg1->x2 = arg1->x0 = 0;
    arg1->y0 = arg1->y1 = 0;
    arg1->y2 = arg1->y3 = 216;
    *(u32 *)&arg1->r0 = *arg0; // r, g, b and code in one store
    setlen(arg1, 5);
    setcode(arg1, 0x2A); // semi-transparent POLY_F4
    addPrim(&D_800FA5E8->frontOT[3], arg1);
    return arg1 + 1;
}

INCLUDE_ASM("asm/ovl/effect_003/nonmatchings/effect_003_0044", func_801A0140);

INCLUDE_ASM("asm/ovl/effect_003/nonmatchings/effect_003_0044", func_801A05D0);

INCLUDE_ASM("asm/ovl/effect_003/nonmatchings/effect_003_0044", func_801A07E0);
