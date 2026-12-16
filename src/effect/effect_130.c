/**
 * @file effect_130.c
 * @brief Eerie Sound Wave
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_130_2FF8.h"

static void func_801A0000(s32 arg0) {
    func_801A3894(arg0);
}

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130", func_801A0308);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130", func_801A0648);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130", func_801A09D4);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130", func_801A0DB8);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130", func_801A10DC);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130", func_801A1480);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130", func_801A1840);

INCLUDE_ASM("asm/ovl/effect_130/nonmatchings/effect_130", func_801A1C88);
