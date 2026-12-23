func_801A3E40_arg0 *func_801A3DC8(s16 arg0, SVECTOR *arg1) {
    func_801A3E40_arg0 *point = D_801D76F8->unk5B0;
    func_801A3E40_arg0 *result;
    s32 i = 96;

next:
    if (point->unk0.pad == -1) {
        point->unk0 = *arg1;
        result = point;
        result->unk0.pad = arg0;
        result->unk18 = 0x80;
        result->unk1A = 0;
        result->unk1C = NULL;
        return result;
    } else {
        point++;
        if (--i != 0) {
            goto next;
        }
        return NULL;
    }
}
