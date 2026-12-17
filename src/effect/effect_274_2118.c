/**
 * @file effect_274_2118.c
 * @brief Duel
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/rot.h"

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_2118", func_801A2118);

void func_801A223C(SVECTOR *arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_2118", func_801A22CC);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_2118", func_801A23D0);
