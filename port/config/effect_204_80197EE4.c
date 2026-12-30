// Effect 203 has the same C in src/, as func_80196F98.
typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u16 unk12[3];
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_80197EE4_record;

void func_80197EE4(void) {
    func_80197424_view *view;
    func_80197424_vertex *verts[3];
    func_80197EE4_record *record;
    POLY_GT3 *poly;
    u32 *ot;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 clut;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    s32 i;

    func_801988B4(((func_80197424_view *)D_801B4960)->unk84);
    view = (func_80197424_view *)D_801B4960;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    bothSides = view->unk90 & FUNC_80197424_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_80197424_vertex, view->unk7C, record->unk12[i]);
        }
        *(s32 *)&poly->x0 = verts[0]->unk0;
        *(s32 *)&poly->x1 = verts[1]->unk0;
        *(s32 *)&poly->x2 = verts[2]->unk0;
        if (!bothSides) {
            gte_ldsxy3(verts[0]->unk0, verts[1]->unk0, verts[2]->unk0);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word;
        if ((flags >> 16) & FUNC_80197424_CLIP_MASK) {
            continue;
        }
        depth = ((verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF) / 3;
        ot = &view->unk5C[(depth & 0x3FFC) >> 2];
        setlen(poly, 9);
        clut = view->unk54;
        poly->tpage = view->unk50 | record->unk1A;
        uv0 = record->unkC[0];
        poly->clut = record->unk18 + clut;
        *(u16 *)&poly->u0 = uv0;
        uv1 = record->unkC[1];
        uv2 = record->unkC[2];
        *(u16 *)&poly->u1 = uv1;
        *(u16 *)&poly->u2 = uv2;
        colour = record->unk0[0] | 0x34000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        gte_strgb(&poly->r0);
        gte_ldrgb(&record->unk0[1]);
        gte_nccs();
        gte_strgb(&poly->r1);
        gte_ldrgb(&record->unk0[2]);
        gte_nccs();
        gte_strgb(&poly->r2);
        addPrim(ot, poly);
        poly = (POLY_GT3 *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
