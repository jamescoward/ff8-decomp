// C for func_80191B00 in effect_006 (58 identical copies) that gives the original's instructions apart from one: the
// original also copies the argument from $a1 to $a3 after the first load, and works from $a3. Here gcc puts the
// argument straight into $a3. The union, the locals inside each branch and entry in the second one are all needed for
// the rest. Things that don't bring the copy back: a second local, a do { } while (0), narrower parameter types, and
// using the shared local again after the branches (that keeps the copy, but from $a0).

void func_80191B00(s32 arg0) {
    union {
        s32 word;
        D_801A75A0_Struct_UnkD0 *records;
    } value;
    s32 index;

    value.word = arg0;
    D_801A75A0->unkCC = (D_801A75A0->unkCC & FUNC_80191B00_MASK_2FFFFFF) | FUNC_80191B00_VALUE_2C000000;
    if (!(value.word & FUNC_80191B00_FLAG_8000)) {
        s32 *table;
        s32 *other;

        value.records = func_80191AB0(value.word);
        table = D_801A7584->unkF0.fields.unkC.wordPtr;
        D_801A75A0->unkD0 = value.records;
        D_801A75A0->unkD4 = value.records;
        D_801A75A0->unkE4 = table;
        value.word = value.records->unk0;
        other = D_801A7584->unkF0.fields.unkC.wordPtr;
        D_801A75A0->unkDC = D_801A75A0->unkCA &= ~D_801A75A0_STRUCT_UNKCA_FLAG_8000;
        D_801A75A0->unkD8 = (s32 *)(value.word + (s32)other);
    } else {
        s32 *table;
        s32 *other;
        D_801A75A0_Struct *entry;

        index = value.word & FUNC_80191B00_MASK_FF;
        value.records = func_80191AB0((value.word & FUNC_80191B00_MASK_7F00) >> 8);
        entry = D_801A75A0;
        table = D_801A7584->unkF0.fields.unkC.wordPtr;
        entry->unkD0 = value.records;
        entry->unkD4 = value.records;
        entry->unkE4 = table;
        value.word = value.records[index].unk0;
        other = D_801A7584->unkF0.fields.unkC.wordPtr;
        entry->unkCA |= D_801A75A0_STRUCT_UNKCA_FLAG_8000;
        entry->unkDC = entry->unkCA;
        entry->unkD8 = (s32 *)(value.word + (s32)other);
    }
    func_80191188(5);
}
