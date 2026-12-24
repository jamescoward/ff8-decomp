/**
 * The same instructions as the asm, but matrix sits in $s1 and local in $s2, where the original has them the other
 * way round. It needs "extern MATRIX D_801DBE88;" in effect_264.h, and belongs in effect_264.c. 57 other overlays
 * have the same function.
 */
void func_801B18E4(void) {
    D_801DBEC8_Struct *matrix = D_801DC908;
    MATRIX *base = &D_801DBE88;
    MATRIX *local = &D_801DBD1C->unk20.mtx;
    s16 *cell;

    matrix += D_801DBD3C[1];
    RotMatrix(&D_801DBD38->unk8C, local);
    MulMatrix0(base, local, &matrix->mtx);
    SetRotMatrix(base);
    SetTransMatrix(base);
    matrix = (D_801DBEC8_Struct *)matrix->mtx.t;
    RotTrans(&D_801DBD38->unk94, (VECTOR *)matrix, &D_801DBD1C->unkF0.fields.unk0.word);
    cell = (s16 *)matrix - 1;
    *cell = 0;
    D_801DBD3C += 2;
}
