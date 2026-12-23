/**
 * @file effect_120_20E0.c
 * @brief Petrify Stare
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

INCLUDE_ASM("asm/ovl/effect_120/nonmatchings/effect_120_20E0", func_801A20E0);

void func_801A2170(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_120/nonmatchings/effect_120_20E0", func_801A2274);
