// Effect 203 has the same C in src/, as func_80197AB8.
void func_80198708(void) {
    func_80197424_view *view = (func_80197424_view *)D_801B4960;
    func_80197424_vertex *verts[3];
    func_80197EE4_record *record;
    POLY_GT3 *poly;
    u32 *ot;
    s32 xy[3];
    u16 uv[3];
    u32 colours[3];
    u32 *table;
    s32 count;
    s32 clip;
    s32 depth;
    u16 clut;
    s32 i;

    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_80197424_vertex, view->unk7C, record->unk12[i]);
        }
        if (verts[0]->unk4.half.unk2 & verts[1]->unk4.half.unk2 & verts[2]->unk4.half.unk2) {
            continue;
        }
        for (i = 0; i < 3; i++) {
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly->x0 = xy[0];
        *(s32 *)&poly->x1 = xy[1];
        *(s32 *)&poly->x2 = xy[2];
        gte_ldsxy3(xy[0], xy[1], xy[2]);
        gte_nclip();
        gte_stopz(&clip);
        if (clip < 0) {
            continue;
        }
        depth = ((u16)verts[0]->unk4.half.unk0 + (u16)verts[1]->unk4.half.unk0 + (u16)verts[2]->unk4.half.unk0) / 3;
        ot = &table[(depth & 0x3FFC) >> 2];
        setlen(poly, 9);
        poly->tpage = view->unk50 | record->unk1A;
        clut = record->unk18 + view->unk54;
        uv[0] = record->unkC[0];
        poly->clut = clut;
        *(u16 *)&poly->u0 = uv[0];
        for (i = 1; i < 3; i++) {
            uv[i] = record->unkC[i];
        }
        *(u16 *)&poly->u1 = uv[1];
        *(u16 *)&poly->u2 = uv[2];
        for (i = 0; i < 3; i++) {
            colours[i] = record->unk0[i];
        }
        *(u32 *)&poly->r0 = colours[0] | 0x34000000;
        *(u32 *)&poly->r1 = colours[1];
        *(u32 *)&poly->r2 = colours[2];
        addPrim(ot, poly);
        poly = (POLY_GT3 *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
