/**
 * @file effect_320_542C.c
 * @brief Dark Flare
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/rot.h"

void func_801A542C(SVECTOR *arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_320/nonmatchings/effect_320_542C", func_801A54BC);

INCLUDE_ASM("asm/ovl/effect_320/nonmatchings/effect_320_542C", func_801A55C0);
