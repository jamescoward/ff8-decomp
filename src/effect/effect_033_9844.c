/**
 * @file effect_033_9844.c
 * @brief Shell
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

void func_801A9844(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_9844", func_801A9948);
