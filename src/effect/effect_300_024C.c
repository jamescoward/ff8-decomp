/**
 * @file effect_300_024C.c
 * @brief Bad Breath (Quistis)
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

void func_801A024C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_024C", func_801A0350);
