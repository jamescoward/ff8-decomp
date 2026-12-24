/**
 * @file effect_184.c
 * @brief Ultra Waves (Quistis)
 */
#include "common.h"
#include "battle/bc_object10.h"

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A0488);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A0878);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A0D88);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1398);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A151C);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A154C);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1580);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1834);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1998);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1BC0);

static void func_801A1DBC(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1DE0);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1F7C);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A2054);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A2518);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A2840);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A2898);
