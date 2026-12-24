void func_801A3810(func_801A30DC_arg0 *arg0) {
    s16 minX;
    s16 minY;
    s16 minZ;
    s16 maxX;
    s16 maxY;
    s16 maxZ;
    SVECTOR *dst;
    SVECTOR *src;
    func_801A30DC_arg0_Unk0 *model;
    func_801A30DC_arg0_Unk3C *rots;
    s32 *stream;
    s32 i;

    minX = minY = minZ = 0x7FFF;
    maxX = maxY = maxZ = -0x7FFF;
    dst = D_801A9260;
    arg0->unkC = (s32 *)dst;
    src = (SVECTOR *)arg0->unk0;
    stream = (s32 *)src;
    src++;
    i = stream[1];
    do {
        gte_ldv0(src);
        gte_rt();
        src++;
        gte_stsv(&arg0->unk14[0]);
        if (arg0->unk14[0].vx < minX) {
            minX = arg0->unk14[0].vx;
        }
        if (arg0->unk14[0].vx > maxX) {
            maxX = arg0->unk14[0].vx;
        }
        if (arg0->unk14[0].vy < minY) {
            minY = arg0->unk14[0].vy;
        }
        if (arg0->unk14[0].vy > maxY) {
            maxY = arg0->unk14[0].vy;
        }
        if (arg0->unk14[0].vz < minZ) {
            minZ = arg0->unk14[0].vz;
        }
        if (arg0->unk14[0].vz > maxZ) {
            maxZ = arg0->unk14[0].vz;
        }
        *dst++ = arg0->unk14[0];
        i--;
    } while (i != 0);
    rots = (func_801A30DC_arg0_Unk3C *)dst;
    arg0->unk34.vx = (minX + maxX) / 2;
    arg0->unk34.vy = (minY + maxY) / 2;
    arg0->unk34.vz = (minZ + maxZ) / 2;
    arg0->unk3C = rots;
    for (i = 64; i != 0; i--, rots++) { // the match needs the count to go down
        arg0->unk40.vx = (rand() & 0x1FF) - 256;
        arg0->unk40.vy = (rand() & 0x1FF) - 256;
        arg0->unk40.vz = (rand() & 0x1FF) - 256;
        RotMatrix(&arg0->unk40, &rots->mtx);
        arg0->unk48.vx = arg0->unk48.vy = arg0->unk48.vz = 3969 - (rand() & 0xFF);
        ScaleMatrix(&rots->mtx, &arg0->unk48);
    }
    stream = (s32 *)arg0->unk0;
    stream = GET_OFFSET(s32, stream, *stream);
    arg0->unk10 = &stream[2];
    if (stream[2] != 0) {
        func_801A3174(arg0);
    } else {
        arg0->unk10 = &stream[3];
    }
    if (*arg0->unk10 != 0) {
        func_801A3484(arg0);
    }
}
