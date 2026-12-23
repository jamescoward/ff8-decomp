#include "common.h"
#include "effect/lib/func_801A0370.h"

void func_801A247C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_247C", func_801A2580);
