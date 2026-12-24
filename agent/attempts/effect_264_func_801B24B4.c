/**
 * The structure is right. What differs: the original loads the shifted fields with lh, where this C gives lhu, and it
 * reaches 0x50 of D_801DBD1C_Struct through matrix, which frees one saved register. func_801B24B4_record is a MATRIX
 * at 0x00, a MATRIX at 0x20 and s32 unk40[4]; D_801DC748 is an array of them, and 0x50 of D_801DBD1C_Struct is an
 * SVECTOR. It belongs in effect_264.c.
 */
void func_801B24B4(void) {
    func_801B24B4_record *record = &D_801DC748[D_801DBD3C[1]];
    D_801DBD1C_Struct *work = D_801DBD1C;
    MATRIX *matrix = &work->unk20.mtx;
    SVECTOR *angles;
    D_801DBD38_Struct *entry;

    if (D_801DBD3C[2] != -1) {
        entry = func_801A11DC(D_801DBD3C[2]);
        work->unk20.mtx.m[0][0] = entry->unk94.vx << 4;
        matrix->m[0][1] = entry->unk94.vy << 4;
        matrix->m[0][2] = entry->unk94.vz << 4;
        record->unk20.m[0][0] = entry->unk8C.vx << 4;
        record->unk20.m[1][0] = entry->unk8C.vy << 4;
        record->unk20.m[2][0] = entry->unk8C.vz << 4;
    } else {
        work->unk20.mtx.m[0][0] = matrix->m[0][1] = matrix->m[0][2] = 0;
    }
    if (D_801DBD3C[3] != -1) {
        entry = func_801A11DC(D_801DBD3C[3]);
        matrix->m[1][0] = entry->unk94.vx << 4;
        matrix->m[1][1] = entry->unk94.vy << 4;
        matrix->m[1][2] = entry->unk94.vz << 4;
        record->unk20.m[0][1] = entry->unk8C.vx << 4;
        record->unk20.m[1][1] = entry->unk8C.vy << 4;
        record->unk20.m[2][1] = entry->unk8C.vz << 4;
    } else {
        matrix->m[1][0] = matrix->m[1][1] = matrix->m[1][2] = 0;
    }
    if (D_801DBD3C[4] != -1) {
        entry = func_801A11DC(D_801DBD3C[4]);
        matrix->m[2][0] = entry->unk94.vx << 4;
        matrix->m[2][1] = entry->unk94.vy << 4;
        matrix->m[2][2] = entry->unk94.vz << 4;
        record->unk20.m[0][2] = entry->unk8C.vx << 4;
        record->unk20.m[1][2] = entry->unk8C.vy << 4;
        record->unk20.m[2][2] = entry->unk8C.vz << 4;
    } else {
        matrix->m[2][0] = matrix->m[2][1] = matrix->m[2][2] = 0;
    }
    angles = &work->unk50;
    angles->vx = (u8)D_801DBD38->unk94.vx << 4;
    angles->vy = (u8)D_801DBD38->unk94.vy << 4;
    angles->vz = (u8)D_801DBD38->unk94.vz << 4;
    RotMatrix(angles, &record->unk0);
    MulMatrix2(matrix, &record->unk0);
    record->unk40[0] = D_801DBD38->unk8C.vx << 4;
    record->unk40[1] = D_801DBD38->unk8C.vy << 4;
    record->unk40[2] = D_801DBD38->unk8C.vz << 4;
    D_801DBD3C += 5;
}
