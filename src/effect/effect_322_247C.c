/**
 * @file effect_322_247C.c
 * @brief Zan
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/rot.h"

void func_801A247C(SVECTOR *arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322_247C", func_801A250C);

INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322_247C", func_801A2610);
