s32 func_801A3058(func_801A3058_arg0 *arg0) {
    func_801A21E4_arg2 req;
    func_801A3058_scratch *spad;
    func_801A3058_arg0_Unk10 *shard;
    u32 time;
    u32 ratio;
    s32 radius;
    s32 i;

    time = arg0->unkC;
    if (time < 18) {
        time = (time << 12) / 18;
        radius = (s32)((ONE - time) * arg0->unkE) / ONE;
        time /= 2;
        for (i = 0; i < 2; i++) {
            req.unk0.vx = arg0->unk110.vx + radius * rsin(time) / ONE;
            req.unk0.vz = arg0->unk110.vz + radius * rcos(time) / ONE;
            time += 0x800;
            req.unk0.vy = arg0->unk110.vy;
            req.unk18 = 0;
            req.unk1C = (SVECTOR *)D_801A4BCC->unk3CC[0];
            req.unk8.vx = req.unk8.vy = req.unk8.vz = arg0->unkE;
            effectPoseWalk(arg0->unk254[i], func_801A21E4, (EffectDrawRequest *)&req);
        }
    }
    time = arg0->unkC;
    if (time < 40) {
        req.unk0 = arg0->unk110;
        req.unk18 = -arg0->unkE / 8;
        req.unk1C = (SVECTOR *)D_801A4BCC->unk3CC[0];
        req.unk8.vx = req.unk8.vy = req.unk8.vz = arg0->unkE;
        effectPoseWalk(arg0->unk118, func_801A21E4, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 16;
    if (time < 20) {
        spad = func_800B3698(sizeof(func_801A3058_scratch));
        spad->unk20.stream = D_801A4768;
        *(u32 *)&spad->unk20.color = 0;
        spad->unk20.depth = time < 6 ? ONE - (time << 12) / 5 : ((arg0->unkC - 21) << 12) / 15;
        spad->unk20.flags = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED | EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        spad->unk20.unk018 = -arg0->unkE / 8;
        for (i = 0; i < 16; i++) {
            shard = &arg0->unk10[i];
            RotMatrix(&shard->unk0, &spad->unk0);
            spad->unk78.vx = spad->unk78.vy = spad->unk78.vz = arg0->unkE;
            ScaleMatrix(&spad->unk0, &spad->unk78);
            spad->unk0.t[0] = arg0->unk110.vx;
            spad->unk0.t[1] = arg0->unk110.vy;
            spad->unk0.t[2] = arg0->unk110.vz;
            CompMatrix(&D_800F02C8, &spad->unk0, &spad->unk0);
            SetRotMatrix(&spad->unk0);
            SetTransMatrix(&spad->unk0);
            D_801A4BC8 = func_801A1C88(&spad->unk20, D_800FA5E8->ot, 2, D_801A4BC8);
            shard->unk0.vx += shard->unk8.vx;
            shard->unk0.vy += shard->unk8.vy;
            shard->unk0.vz += shard->unk8.vz;
        }
        func_800B36B8(sizeof(func_801A3058_scratch));
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801A4A20, 0, 128);
    }
    if (arg0->unkC == 32) {
        func_800BFE1C(D_801A4B8C->anims->parts);
    }
    arg0->unkC++;
    return arg0->unkC >= 40 ? 2 : 0;
}
