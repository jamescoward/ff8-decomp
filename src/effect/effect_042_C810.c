/**
 * @file effect_042_C810.c
 * @brief Shoot
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/rot.h"
#include "effect/effect_042_C810.h"

void func_801AC810(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX rz;
    MATRIX ry;
    MATRIX rx;
    MATRIX zy;

    effectMatrixSetRotZ(arg0->vz, &rz);
    effectMatrixSetRotY(arg0->vy, &ry);
    MulMatrix0(&rz, &ry, &zy);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&zy, &rx, arg1);
}

void func_801AC8A0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_C810", func_801AC9A4);
