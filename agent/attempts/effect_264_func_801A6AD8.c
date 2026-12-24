/**
 * The same instructions as the asm, but the first block has $a1 and $a2 swapped between D_801DBD1C and count. It
 * needs func_801A6A24_entry filled in up to 0x4A (pairs of u16 and s16 from 0x34, unk8 and unk2E u16, unk32 u8), and
 * at 0x84 and 0x8C of D_801DBD1C_Struct pointers to func_801A6AD8_counter (u16 at 0x1C) and func_801A6AD8_record
 * (0x1C bytes: three s32, six u16, two u8). It belongs in effect_264.c; 8 other overlays have the same function.
 */
void func_801A6AD8(s32 *arg0) {
    func_801A6A24_entry *entry = (func_801A6A24_entry *)D_801DBD1C->unk90.words.unk0;
    func_801A6AD8_record *record;
    s32 count;
    s32 index;
    s32 angle;
    s32 distance;

    count = D_801DBD1C->unk84.counterPtr->unk1C++;
    index = count % entry->unk2E;
    record = GET_OFFSET(func_801A6AD8_record, D_801DBD1C->unk8C, index * sizeof(func_801A6AD8_record));
    record->unk18 = 1;
    record->unk19 = entry->unk32;
    record->unk0 = arg0[1];
    record->unk4 = arg0[2];
    record->unk8 = arg0[3];
    record->unkC = entry->unk34 + func_801A1674(entry->unk36);
    record->unkE = entry->unk38 + func_801A1674(entry->unk3A);
    record->unk10 = entry->unk3C + func_801A1674(entry->unk3E);
    record->unk12 = entry->unk40 + func_801A1674(entry->unk42);
    record->unk14 = entry->unk44 + func_801A1674(entry->unk46);
    record->unk16 = entry->unk48 + func_801A1674(entry->unk4A);
    if (entry->unk8 == 6) {
        angle = func_801A2194(0, 0, record->unk0 >> 8, record->unk8 >> 8);
        distance = D_801DBD1C->unkF0.fields.unkC.word;
        record->unk8 = angle << 4;
        record->unk0 = distance << 8;
    }
}
