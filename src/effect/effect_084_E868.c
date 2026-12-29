/**
 * @file effect_084_E868.c
 * @brief Angel Wing
 */
#include "common.h"
#include "effect/effect_084_E868.h"
#include "effect.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"

void func_801AE868(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX ry;
    MATRIX rx;
    MATRIX rz;
    MATRIX yx;

    effectMatrixSetRotY(arg0->vy, &ry);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&ry, &rx, &yx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&yx, &rz, arg1);
}

void func_801AE8F8(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_E868", func_801AE9FC);
