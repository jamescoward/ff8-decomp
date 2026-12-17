/**
 * @file effect_277_20E0.c
 * @brief Funguar Laser
 */
#include "common.h"
#include "effect.h"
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

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_20E0", func_801A2170);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_20E0", func_801A2274);
