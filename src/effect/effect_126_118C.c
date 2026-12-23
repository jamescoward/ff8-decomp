/**
 * @file effect_126_118C.c
 * @brief Electric Discharge
 */
#include "common.h"
#include "effect/effect_126_118C.h"

extern s32 D_801D7460;

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A118C);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A121C);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A128C);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A13E4);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A15F8);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A181C);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A18C4);

static s32 func_801A18D0(void) {

    D_801D7460 = (D_801D7460 * 128 - D_801D7460 - D_801D7460 - D_801D7460 + 14) & 0x7FFF;
    return D_801D7460;
}

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A18FC);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A203C);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A240C);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A2790);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A28D8);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A2BC8);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A2D0C);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A2DF8);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A33B0);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A3434);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A3750);
