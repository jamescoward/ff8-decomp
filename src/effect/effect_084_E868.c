/**
 * @file effect_084_E868.c
 * @brief Angel Wing
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/rot.h"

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

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_E868", func_801AE8F8);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_E868", func_801AE9FC);
