s32 func_801A45CC(func_801A45CC_arg0 *arg0) {
    func_801A2274_arg2 unused; // the original reserves this stack space
    SVECTOR pos;
    D_801B0188_Struct *point;
    u32 time;
    s32 level;
    s32 angle;
    s32 rest;
    s32 speed;
    s32 step;
    s32 rise;
    s32 base;
    s32 blend;
    s32 i;
    s32 j;

    if (arg0->unkC < 8) {
        level = arg0->unkC << 8;
    } else if (arg0->unkC >= 69) {
        level = (76 - arg0->unkC) << 8;
    } else {
        level = 0x800;
    }
    func_800C6DB4(level, 0);
    if (arg0->unkC == 7) {
        func_801A43D4(&D_801B021C, &D_801AC984, arg0->unk14[1]);
        func_800C2AB0(D_801B0184, 4);
    }
    time = arg0->unkC - 8;
    if (time < 48) {
        switch (time) {
        case 7:
            func_801A43D4(&D_801B022C, &D_801AC984, arg0->unk14[1]);
            func_800C2AB0(D_801B0184, 4);
            break;
        case 4:
            func_801A43D4(&D_801B0224, &D_801ADD30, arg0->unk14[1]);
            func_800C2AB0(D_801B0184, 4);
            break;
        case 10:
            func_801A43D4(&D_801B0234, &D_801ADD30, arg0->unk14[1]);
            func_800C2AB0(D_801B0184, 4);
            break;
        case 15:
        case 21:
            func_801A3F30(&D_801B0214);
            func_800C2AB0(D_801B0184, 4);
            break;
        case 18:
        case 24:
            func_801A3F30(&D_801B020C);
            func_800C2AB0(D_801B0184, 4);
            break;
        case 31:
            func_800C2AB0(D_801B0184, 4);
        case 37:
            func_801A4480(&D_801B0204);
            break;
        case 40:
            func_800BFE1C(D_801B017C->anims->parts);
        case 34:
            func_801A4480(&D_801B01FC);
            break;
        }
        if (time - 32 < 11) {
            i = 2;
            do {
                point = func_801A3E00();
                if (point == NULL) {
                    return 0;
                }
                point->unk4.pad = 12;
                func_800B3960(D_801B0184, (rand() * D_801B0184->unk060.mesh->skeleton->count) >> 15, 0, &point->unk4);
                i--;
                *(s32 *)&point->unkC = 0;
                point->unk10 = 0;
                *(s32 *)&point->unk14 = 0;
                point->unk12 = (rand() & 0xFFF) + 0x800;
                point->unk0 = &D_801AAE30;
            } while (i != 0);
        }
        if (time - 24 < 5) {
            blend = rsin(0x400 - ((time - 24) << 8));
            LoadAverageShort12(&D_801B01EC, &D_801B01F4, ONE - blend, blend, &pos);
            arg0->unk24.mtx.t[1] = pos.vy;
            arg0->unk24.mtx.t[2] = pos.vz;
        }
    }
    time = arg0->unkC;
    if (time < 8) {
        angle = (time << 10) / 7;
        rest = 0x400 - angle;
        arg0->unk24.mtx.t[1] = D_801B01F4.vy + -(rsin(rest) * 2000) / ONE;
        arg0->unk24.mtx.t[2] = D_801B01F4.vz + rest * 4000 / 1024;
        angle = ONE - rcos(angle);
        func_801A368C(arg0->unk24.mtx.t[0], arg0->unk24.mtx.t[1], arg0->unk24.mtx.t[2], time << 8, ONE - rcos(angle >> 2), D_801AB164);
    }
    time = arg0->unkC - 56;
    if (time < 4) {
        step = (time << 10) / 3;
        j = 8;
        do {
            point = func_801A3E00();
            if (point == NULL) {
                break;
            }
            angle = rand();
            speed = (rand() & 0x3F) + 0x20;
            point->unkC = rsin(angle) * speed / ONE;
            point->unkE = 0;
            point->unk10 = rcos(angle) * speed / ONE;
            point->unk4.vx = D_801B01EC.vx + point->unkC;
            point->unk4.vy = D_801B01EC.vy;
            point->unk4.vz = D_801B01EC.vz + point->unk10;
            j--;
            point->unk14 = point->unk15 = point->unk16 = 0;
            point->unk4.pad = 12;
            point->unk12 = (rand() & 0xFFF) + 3000;
            point->unk0 = &D_801AAE30;
        } while (j != -1);
        arg0->unk24.mtx.t[1] = D_801B01EC.vy + -(rsin(step) * 2000) / ONE;
        arg0->unk24.mtx.t[2] = D_801B01EC.vz + step * 1000 / 1024;
    }
    time = arg0->unkC - 60;
    if (time < 8) {
        angle = arg0->unkC - 59;
        base = D_801B01EC.vy;
        rise = -(rsin(angle << 7) * 4000) / ONE;
        rise -= 2000;
        arg0->unk24.mtx.t[1] = base + rise;
        base = D_801B01EC.vz;
        rise = (angle << 7) * 4000 / 1024;
        rise += 1000;
        arg0->unk24.mtx.t[2] = base + rise;
    }
    time = arg0->unkC - 56;
    if (time < 12) {
        func_801A368C(arg0->unk24.mtx.t[0], arg0->unk24.mtx.t[1], arg0->unk24.mtx.t[2], time << 8, ONE - rsin(rsin((time << 12) / 48) >> 2), D_801AB164);
    }
    time = arg0->unkC;
    if (time < 68) {
        func_801A30A4(&arg0->unk24);
        D_801B01E0 = func_801A3104(&arg0->unk24, D_801B023C->unk1C90, D_801B01E0, D_801B01E4);
    }
    effectMatrixSetRotY(0, &D_800F1A30);
    D_800F1A30.t[0] = arg0->unk24.mtx.t[0];
    D_800F1A30.t[1] = arg0->unk24.mtx.t[1];
    D_800F1A30.t[2] = arg0->unk24.mtx.t[2];
    func_801A3C28();
    func_801A3E80();
    if (arg0->unkC == 0) {
        func_800C4764(D_801AA9E0, 0, 0x80);
    }
    if (arg0->unkC == 8) {
        func_801A3074(&arg0->unk24, 1);
    } else if (arg0->unkC == 56) {
        func_801A3074(&arg0->unk24, 2);
    } else if (arg0->unkC == 60) {
        func_801A3074(&arg0->unk24, 3);
    }
    if (arg0->unkC == 72) {
        stopVibration(arg0->unk10);
    }
    arg0->unkC++;
    if (arg0->unkC < 76) {
        return 0;
    }
    D_801B01E8 = 0;
    func_801A3304(0x16A, D_801B023C->unk5CD8[0], 0);
    return 2;
}
