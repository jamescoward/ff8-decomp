s32 func_801A32F8(func_801A32F8_arg0 *arg0) {
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 radius;
    s32 height;

    if (arg0->unk38->unkC < 40) {
        if (arg0->unk38->unkC >= 10) {
            arg0->unk24 -= 4;
            arg0->unk14 += 16;
        }
        arg0->unk10 += 0x100;
        if (arg0->unk10 > ONE) {
            arg0->unk10 = ONE;
        }
        arg0->unk1C += arg0->unk24;
        height = arg0->unk1C >> 6;
        radius = (arg0->unkE << 5) / (height * height + 0x200);
        arg0->unk12 += arg0->unk14;
        arg0->unk22 = rcos(arg0->unk12);
        arg0->unk1A = arg0->unk16 + ((arg0->unk22 * radius) >> 9);
        arg0->unk26 = rsin(arg0->unk12);
        arg0->unk1E = arg0->unk18 + ((arg0->unk26 * radius) >> 9);
    } else {
        if (arg0->unk30++ > 16) {
            arg0->unk10 -= 0x200;
            if (arg0->unk10 <= 0) {
                return 2;
            }
        }
        arg0->unk24 += 16;
        arg0->unk1C += arg0->unk24;
        if (arg0->unk1C >= 0) {
            arg0->unk24 = -arg0->unk24;
        }
        arg0->unk1A += arg0->unk22 >> 6;
        arg0->unk1E += arg0->unk26 >> 6;
    }
    arg0->unk2A[0] += arg0->unk32 << 3;
    arg0->unk2A[1] += arg0->unk33 << 3;
    arg0->unk2A[2] += arg0->unk34 << 3;
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A3AD8;
    RotMatrix((SVECTOR *)arg0->unk2A, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk10;
    ScaleMatrix(&m, &scale);
    m.t[0] = arg0->unk1A;
    m.t[1] = arg0->unk1C;
    m.t[2] = arg0->unk1E;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = 0;
    D_801DC8B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DC8B8);
    func_800B36B8(sizeof(BattleEffectPrim));
    return 0;
}
