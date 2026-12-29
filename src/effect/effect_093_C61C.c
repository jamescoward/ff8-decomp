/**
 * @file effect_093_C61C.c
 * @brief Angelo Recover
 */
#include "common.h"
#include "effect/effect_093_C61C.h"
#include "effect/lib/func_801A0370.h"

void func_801AC61C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_093/nonmatchings/effect_093_C61C", func_801AC720);
