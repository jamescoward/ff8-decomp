/**
 * @file effect_012.c
 * @brief Blade Shot
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_012_0860.h"

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A2228(arg0);
}

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012", func_801A03AC);

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012", func_801A06D0);

INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012", func_801A078C);
