/**
 * @file effect_106_152C.c
 * @brief Reflect
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_106_152C.h"

extern s32 D_801D3634;

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A152C);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A15C8);

static void func_801A1668(s16 arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A16DC);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A1750);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A1908);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A1D14);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A1D94);

static s32 func_801A1DA0(void) {

    D_801D3634 = (D_801D3634 * 128 - D_801D3634 - D_801D3634 - D_801D3634 + 14) & 0x7FFF;
    return D_801D3634;
}

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A1DCC);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A1FC4);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A2074);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A2114);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A2334);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A27B0);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A2A80);
