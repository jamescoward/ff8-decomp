// This C for func_801A0F10 in effect_006 matches, and the same form fits its 57 copies, but only with the
// do { } while (0) around the three calls. gcc counts register uses inside a loop twice, and that is what gives local
// $s1 and result $s2; without the wrapper the two swap and nothing else differs. The original may have had a macro
// there. agent/worker.md doesn't allow adding one, so a person has to decide.

void func_801A0F10(void) {
    MATRIX *base = &D_801A76F0.mtx;
    MATRIX *local = &D_801A7584->unk20.unk0.mtx;
    D_801A7730_Struct *result = D_801A8170;
    VECTOR *vec;

    result += D_801A75A4[1];
    RotMatrix(&D_801A75A0->unk8C, local);
    do {
        MulMatrix0(base, local, &result->mtx);
        SetRotMatrix(base);
        SetTransMatrix(base);
    } while (0);
    vec = (VECTOR *)result->mtx.t;
    RotTrans(&D_801A75A0->unk94, vec, &D_801A7584->unkF0.vec.vx);
    *((s16 *)vec - 1) = 0;
    D_801A75A4 += 2;
}
