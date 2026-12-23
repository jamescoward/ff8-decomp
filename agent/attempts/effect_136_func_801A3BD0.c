void *func_801A3BD0(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A3BD0_rec *rec;
    func_801A3BD0_packet *p;
    func_801A3BD0_packet *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    s32 otz;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_801A3BD0_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 8);
        p->unk4 = rec->unk0;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_801A3890_GTE_FLAG_20000 | FUNC_801A3890_GTE_FLAG_40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            if (p->unk8 > FUNC_801A3890_SCREEN_WIDTH) {
                clip = FUNC_801A3890_FLAG_1;
            }
            if (p->unk10 > FUNC_801A3890_SCREEN_WIDTH) {
                clip |= FUNC_801A3890_FLAG_2;
            }
            if (p->unk18 > FUNC_801A3890_SCREEN_WIDTH) {
                clip |= FUNC_801A3890_FLAG_4;
            }
            if (p->unkA > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_10;
            }
            if (p->unk12 > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_20;
            }
            if (p->unk1A > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_40;
            }
            gte_stsxy(&p->unk20);
            gte_avsz4();
            if (p->unk20 > FUNC_801A3890_SCREEN_WIDTH) {
                clip |= FUNC_801A3890_FLAG_8;
            }
            if (p->unk22 > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_80;
            }
            if ((clip & (FUNC_801A3890_FLAG_1 | FUNC_801A3890_FLAG_2 | FUNC_801A3890_FLAG_4 | FUNC_801A3890_FLAG_8)) != (FUNC_801A3890_FLAG_1 | FUNC_801A3890_FLAG_2 | FUNC_801A3890_FLAG_4 | FUNC_801A3890_FLAG_8) &&
                (clip & (FUNC_801A3890_FLAG_10 | FUNC_801A3890_FLAG_20 | FUNC_801A3890_FLAG_40 | FUNC_801A3890_FLAG_80)) != (FUNC_801A3890_FLAG_10 | FUNC_801A3890_FLAG_20 | FUNC_801A3890_FLAG_40 | FUNC_801A3890_FLAG_80)) {
                gte_stotz(&arg0->unk2C);
                p->unkC = rec->unkC;
                p->unk14 = rec->unk10;
                p->unk1C = rec->unk14;
                otz = arg0->unk2C + arg0->depth;
                arg0->unk2C = otz;
                if (otz >= 0) {
                    poly = p;
                    p++;
                    tpage = (DR_TPAGE *)p;
                    p = (func_801A3BD0_packet *)(tpage + 1);
                    ot = &arg1[otz >> arg2];
                    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(ot, tpage);
                    addPrim(ot, poly);
                    tpage = (DR_TPAGE *)p;
                    p = (func_801A3BD0_packet *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
                    addPrim(ot, tpage);
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return p;
}
