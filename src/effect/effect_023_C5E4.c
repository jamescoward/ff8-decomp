/**
 * @file effect_023_C5E4.c
 * @brief Psycho Blast
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_023_C5E4.h"

void func_801AC5E4(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_C5E4", func_801AC6E8);
