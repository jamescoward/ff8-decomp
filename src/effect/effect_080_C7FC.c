/**
 * @file effect_080_C7FC.c
 * @brief Ultimecia Junctioning to Griever
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_080_C7FC.h"

void func_801AC7FC(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_C7FC", func_801AC900);
