/**
 * @file effect_109_20E0.c
 * @brief Dispel
 */
#include "common.h"
#include "effect/effect_109_20E0.h"
#include "effect/lib/rot.h"

void func_801A20E0(SVECTOR *arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_109/nonmatchings/effect_109_20E0", func_801A2170);

INCLUDE_ASM("asm/ovl/effect_109/nonmatchings/effect_109_20E0", func_801A2274);
