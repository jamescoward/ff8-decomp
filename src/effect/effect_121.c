/**
 * @file effect_121.c
 * @brief Blind
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_121_1A28.h"

static void *func_801A0000(EffectAnimSet *arg0) {
    return func_801A1DE8(arg0);
}

INCLUDE_ASM("asm/ovl/effect_121/nonmatchings/effect_121", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_121/nonmatchings/effect_121", func_801A0360);

INCLUDE_ASM("asm/ovl/effect_121/nonmatchings/effect_121", func_801A0708);
