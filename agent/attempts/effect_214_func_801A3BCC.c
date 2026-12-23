/**
 * Unfinished: everything but the two transformed points is the same as the asm. The original loads only a
 * vertex's x and y into the GTE (lwc2 $0 with no lwc2 $1) and stores only x and y of the result, and no SDK macro
 * does either. The z the GTE then uses is left over from the last vertex, so this C is not known to behave the same.
 * It belongs in effect_214_30DC.c; effect_311 has the same function.
 */
void func_801A3BCC(func_801A4CD0_arg0 *arg0, func_801A4CD0_vertex *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    DRAWENV env;
    DRAWENV other;
    RECT window;
    RECT rect;
    SVECTOR pos;
    SVECTOR point;
    func_801A3290_arg0 *work;
    func_801A3290_vertex *out;
    func_801A4CD0_vertex *vert;
    DR_MODE *mode;
    DR_TPAGE *tpage;
    DR_MOVE *move;
    DR_ENV *draw;
    u32 *ot = &D_800FA5E8->unk0000[arg2];
    s32 count;
    s32 wave;

    GetDrawEnv(&env);
    env.ofs[0] = env.ofs[0] == 0 ? 320 : 0;
    mode = D_801CEE84;
    D_801CEE84 = mode + 1;
    window.w = window.h = 0x100;
    window.x = window.y = 0;
    SetDrawMode(mode, env.dfe, env.dtd, env.tpage, &window);
    addPrim(ot, mode);
    vert = arg1;
    out = D_801CEE88->unkE24;
    count = arg0->unk4;
    do {
        wave = D_801AB4F0[(vert->unk4.parts.bit20 * 4 + arg5) & 0xFFF] * arg4 >> 12;
        pos.vx = vert->vx + (wave * vert->unk4.parts.bit0 >> 12);
        pos.vy = vert->vy + (wave * vert->unk4.parts.bit10 >> 12);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 0, 0);
        gte_stsv(&point);
        out->unk0.vx = point.vx;
        out->unk0.vy = point.vy;
        gte_ldv0(vert);
        gte_mvmva(1, 0, 0, 0, 0);
        if (out->unk0.vx < 0) {
            *(u16 *)out->unk8 |= 1;
        } else if (out->unk0.vx >= 320) {
            *(u16 *)out->unk8 |= 2;
        } else {
            *(u16 *)out->unk8 = 0;
        }
        if (out->unk0.vy < 0) {
            *(u16 *)out->unk8 |= 4;
        } else if (out->unk0.vy >= 216) {
            *(u16 *)out->unk8 |= 8;
        }
        gte_stsv(&point);
        out->unk4.vx = point.vx;
        out->unk4.vy = point.vy;
        if (out->unk4.vx < 0) {
            out->unk4.vx = 0;
        } else if (out->unk4.vx >= 320) {
            out->unk4.vx = 319;
        } else if (out->unk4.vy < 0) {
            out->unk4.vy = 0;
        } else if (out->unk4.vy >= 216) {
            out->unk4.vy = 215;
        }
        out++;
        vert++;
    } while (--count != 0);
    work = func_800B3698(sizeof(func_801A3290_arg0));
    work->unk0 = &arg0->unk0;
    work->unk4 = (s32 *)D_801CEE88->unkE24;
    work->unk8 = 0x240;
    work->unkC = 0x100;
    work->unk14 = &D_800FA5E8->unk0000[arg2];
    tpage = D_801CEE84;
    D_801CEE84 = tpage + 1;
    setDrawTPage(tpage, 0, 1, 0x20);
    addPrim(work->unk14, tpage);
    gte_lddp(arg3);
    gte_SetFarColor(0, 0, 0);
    work->unk10 = (s32 *)((u8 *)work->unk0 + *work->unk0 + 16);
    func_801A379C(work);
    func_801A3980(work);
    tpage = D_801CEE84;
    D_801CEE84 = tpage + 1;
    setDrawTPage(tpage, 0, 1, 0x40);
    addPrim(work->unk14, tpage);
    work->unk10 = (s32 *)((u8 *)work->unk0 + *work->unk0 + 16);
    func_801A3290(work);
    func_801A34DC(work);
    func_800B36B8(sizeof(func_801A3290_arg0));
    move = D_801CEE84;
    D_801CEE84 = move + 1;
    rect.x = 0x240;
    rect.y = 0x100;
    rect.w = 320;
    rect.h = 216;
    SetDrawMove(move, &rect, env.ofs[0], env.ofs[1]);
    addPrim(ot, move);
    draw = D_801CEE84;
    D_801CEE84 = draw + 1;
    SetDefDrawEnv(&other, env.ofs[0], env.ofs[1], 320, 216);
    other.tpage = env.tpage;
    other.dtd = 0;
    other.dfe = env.dfe;
    other.isbg = 0;
    other.r0 = other.g0 = other.b0 = 0;
    SetDrawEnv(draw, &other);
    addPrim(ot, draw);
    draw = D_801CEE84;
    D_801CEE84 = draw + 1;
    SetDefDrawEnv(&other, 0x240, 0x100, 320, 216);
    other.tpage = env.tpage;
    other.dtd = env.dtd;
    other.dfe = env.dfe;
    other.isbg = 1;
    other.r0 = other.g0 = other.b0 = 0;
    SetDrawEnv(draw, &other);
    addPrim(&D_800FA5E8->unk4064[0x108], draw);
}
