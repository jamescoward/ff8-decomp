/**
 * @file effect_275_024C.c
 * @brief Electrocute (Quistis)
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/rot.h"

void func_801A024C(SVECTOR *arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_275/nonmatchings/effect_275_024C", func_801A02DC);

INCLUDE_ASM("asm/ovl/effect_275/nonmatchings/effect_275_024C", func_801A03E0);
