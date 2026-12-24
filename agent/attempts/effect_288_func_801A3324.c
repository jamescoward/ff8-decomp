s32 func_801A3324(func_801A3324_arg0 *arg0) {
    func_801A2274_arg2 req;
    SVECTOR head;
    SVECTOR pos;
    SVECTOR base;
    SVECTOR dir;
    func_801A30F4_arg0 *rock;
    func_801A3270_arg0 *smoke;
    u32 time;
    s32 angle;
    s32 radius;
    s32 turn;
    s32 dist;
    u32 phase;
    s32 dip;
    s32 i;

    func_800C6DEC(arg0->unk14, &pos);
    req.unk20.vy = req.unk20.vz = req.unk20.vx = ((arg0->unk14->unk026 >> 1) + 0x800) >> 2;
    req.unk20.pad = 1;
    time = arg0->unkC - 4;
    if (time < 26) {
        if (time < 4) {
            for (i = 2; i != 0; i--) { // the match needs the count to go down
                rock = func_800B2A84(&D_801A8068, func_801A30F4);
                if (rock != NULL) {
                    rock->unkC = 0;
                    rock->unkE = (rand() & 0x7FF) + 0x800;
                    angle = rand();
                    radius = ((rand() + 0x10000) * req.unk20.vx) >> 16;
                    rock->unk10.vx = pos.vx + ((rsin(angle) * radius) >> 12);
                    rock->unk10.vz = pos.vz + ((rcos(angle) * radius) >> 12);
                    rock->unk10.vy = 0;
                    rock->unk10.pad = -((rand() + 0x8000) * req.unk20.vx) >> 18;
                    rock->unk18.vx = rand();
                    rock->unk18.vy = rand();
                    rock->unk18.vz = rand();
                    rock->unk20 = rand() - 128;
                    rock->unk21 = rand() - 128;
                    rock->unk22 = rand() - 128;
                }
            }
        }
        effectMatrixSetRotY(-arg0->unk14->facing, &req.unk0);
        func_800B3960(arg0->unk14, FUNC_800B3960_UNK_F1, 0, &base);
        req.unk0.t[0] = base.vx;
        req.unk0.t[2] = base.vz;
        req.unk0.t[1] = arg0->unk14->unk024;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk30 = 0;
        req.unk34 = D_801A80D4->unk2340;
        effectPoseWalk(arg0->unk18, func_801A2274, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 8;
    // The match needs flags read together with the halfword after it.
    if (time < 66 && (*(s32 *)&arg0->unk14->flags & (BATTLE_SLOT_FLAG_UNK02 | BATTLE_SLOT_FLAG_UNK04)) == BATTLE_SLOT_FLAG_UNK02) {
        effectMatrixSetRotY(-arg0->unk14->facing, &req.unk0);
        func_800B3960(arg0->unk14, FUNC_800B3960_UNK_F0, 0, &head);
        req.unk0.t[0] = head.vx;
        req.unk0.t[1] = head.vy;
        req.unk0.t[2] = head.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        ApplyMatrixSV(&req.unk0, &D_801A80B4, &dir);
        req.unk34 = D_801A80D4->unk2340;
        req.unk30 = (dir.vz * (arg0->unk14->unk026 + 0x800)) >> 15;
        effectPoseWalk(arg0->unk114, func_801A2274, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801A7F78, 0, 128);
    }
    time = arg0->unkC;
    if (time < 16 && (time & 1) == 0) {
        smoke = func_800B2A84(&D_801A8058, func_801A3270);
        if (smoke != NULL) {
            turn = rand();
            dist = ((rand() + 0x10000) * req.unk20.vx) >> 16;
            smoke->unkC.vx = pos.vx + ((rsin(turn) * dist) >> 12);
            smoke->unkC.vz = pos.vz + ((rcos(turn) * dist) >> 12);
            smoke->unkC.vy = -((rand() + 0x8000) * req.unk20.vx) >> 15;
            smoke->unkC.pad = 0;
        }
    }
    time = arg0->unkC - 23;
    if (time < 40) {
        arg0->unk14->flags |= BATTLE_SLOT_FLAG_UNK1000;
        phase = time * 0x2000 / 40;
        if (arg0->unk10 != 0) {
            arg0->unk14->pos.vy = arg0->unkE + (((rcos(phase) - ONE) * req.unk20.vx) >> 14);
        } else {
            dip = ONE - rcos(phase >> 2);
            dip = ONE - rcos(dip >> 2);
            arg0->unk14->pos.vy = arg0->unkE + (((rcos(phase) - ONE) * req.unk20.vx) >> 12) - ((dip * req.unk20.vx) >> 10);
        }
    } else if (time == 40) {
        arg0->unk14->flags &= ~BATTLE_SLOT_FLAG_UNK1000;
        arg0->unk14->pos.vy = arg0->unkE;
        func_801A3024(arg0->unk14);
        if (arg0->unk10 == 0) {
            arg0->unk14->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
    if (arg0->unkC >= 74) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}
