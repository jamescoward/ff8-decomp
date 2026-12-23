void func_801A3008(func_801A3008_arg0 *arg0, struct EffectAttachment *arg1) {
    EffectMesh *mesh = arg1->mesh;
    EffectJoint *joints;
    s32 count;
    s32 length;

    arg0->unk4 = (s16 *)((u8 *)mesh->parts + mesh->parts[arg0->unkC + 1]);
    count = *arg0->unk4++;
    joints = mesh->skeleton->joints;
    while (--count != -1) {
        arg0->unk8 = &joints[*arg0->unk4++].mtx;
        length = *arg0->unk4++;
        if (arg0->unkE < length) {
            arg0->unk4 += arg0->unkE * 3;
            return;
        }
        arg0->unkE -= length;
        arg0->unk4 += length * 3;
    }
}
