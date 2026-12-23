/**
 * @file effect_017_024C.c
 * @brief Elvoret Entrance
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

void func_801A024C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_017/nonmatchings/effect_017_024C", func_801A0350);
