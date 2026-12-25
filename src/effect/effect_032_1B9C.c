/**
 * @file effect_032_1B9C.c
 * @brief Protect
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_032_1B9C.h"

void func_801A1B9C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_1B9C", func_801A1CA0);
