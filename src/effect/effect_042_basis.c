/**
 * @file effect_042_basis.c
 * @brief Shoot: build the effect's normalised basis matrix.
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_042_basis.h"

void MatrixNormal(MATRIX *m, MATRIX *n); // psxsdk/libgte.h has no prototype for it

void func_801A0B04(MATRIX *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    MATRIX *basis = func_800B3698(sizeof(MATRIX));
    SVECTOR *row1 = (SVECTOR *)basis->m[1];
    SVECTOR *row2 = (SVECTOR *)basis->m[2];

    // A row is 6 bytes long, so this copy also writes the first value of row 2, which is written again next.
    *row1 = *arg1;
    row2->vx = arg2->vx;
    row2->vy = arg2->vy;
    row2->vz = arg2->vz;
    gte_ldopv1SV(row1);
    gte_ldopv2SV(row2);
    gte_op12();
    gte_stsv(basis->m[0]);
    MatrixNormal(basis, basis);
    TransposeMatrix(basis, arg0);
    func_800B36B8(sizeof(MATRIX));
}
