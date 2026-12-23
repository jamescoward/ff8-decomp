/**
 * @file effect_273_024C.c
 * @brief Mad Rush
 */
#include "common.h"
#include "effect/effect_273_024C.h"
#include "effect/lib/func_801A0370.h"

void func_801A024C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_273/nonmatchings/effect_273_024C", func_801A0350);
