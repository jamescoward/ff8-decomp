/**
 * @file effect_045_5784.c
 * @brief Stare
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/rot.h"

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_5784", func_801A5784);

void func_801A58A8(SVECTOR *arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_5784", func_801A5938);

INCLUDE_ASM("asm/ovl/effect_045/nonmatchings/effect_045_5784", func_801A5A3C);
