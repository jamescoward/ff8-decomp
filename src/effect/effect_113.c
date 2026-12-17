/**
 * @file effect_113.c
 * @brief Bad Breath
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_113_1B90.h"

static void func_801A0000(s32 arg0) {
    func_801A277C(arg0);
}

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113", func_801A00F0);

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113", func_801A0624);

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113", func_801A07E4);

INCLUDE_ASM("asm/ovl/effect_113/nonmatchings/effect_113", func_801A09B8);
