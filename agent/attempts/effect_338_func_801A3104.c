void *func_801A3104(BattleEffectSlot *arg0, SVECTOR *arg1, void *arg2, s32 arg3) {
    struct EffectAttachment *attach;
    func_801A3104_work *work;

    work = func_800B3698(sizeof(func_801A3104_work));
    attach = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk04 = (func_800BB368_out *)arg1;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk18 = 320;
    work->unk20.unk1A = 216;
    *(u32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk1C.word = arg0->unk028.word;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk10 = arg3;
    arg2 = (void *)func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, (s32)arg2);
    func_800BC420(attach);
    func_800B36B8(sizeof(func_801A3104_work));
    return arg2;
}
