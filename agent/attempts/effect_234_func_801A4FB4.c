// C for func_801A4FB4 in effect_234, a few instructions from the original. arg2 has to be reused as the pointer into
// the table, and table has to be set after count. What is left is the order at the top of the first loop: the original
// sets up the second argument and loads D_801C665C before it reads arg0[0], and steps arg0 right after that read.

void func_801A4FB4(s16 *arg0, func_800BB368_out *arg1, s16 *arg2, MATRIX *arg3) {
    SVECTOR *vertex = (SVECTOR *)arg1;
    s32 count = *arg0++;
    s16 *table = arg2;
    s32 value;
    s32 index;
    s32 i;

    for (i = count; i > 0; i--) {
        D_801C665C->unkD0.sv.vx = arg0[0];
        D_801C665C->unkD0.sv.vy = arg0[1];
        D_801C665C->unkD0.sv.vz = arg0[2];
        RotTransSV(&D_801C665C->unkD0.sv, vertex, &D_801C665C->unkF0.fields.unkC.word);
        arg0 += 3;
        index = ((u16)vertex->vy >> 2) & 0xFF;
        arg2 = &table[index];
        value = arg2[0];
        vertex->vx += value;
        value = arg2[512];
        vertex->vz += value;
        vertex++;
    }
    SetRotMatrix(&D_801C71C8[0].mtx);
    SetTransMatrix(&D_801C6788.mtx);
    for (; count > 0; count--) {
        arg1->unk4 = RotTransPers((SVECTOR *)arg1, &arg1->unk0, &D_801C665C->unkF0.fields.unkC.word,
                                  &D_801C665C->unkF0.fields.unkC.word) << 2;
        arg1++;
    }
    D_801C665C->unkF0.fields.unkC.word = (s32)arg1;
    D_801C665C->unkF0.fields.unk8 = (s32)arg0;
}
