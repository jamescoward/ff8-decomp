/**
 * @file effect_031_A9C8.c
 * @brief Heartbreak
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_031_A9C8.h"

void func_801AA9C8(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_A9C8", func_801AAACC);
