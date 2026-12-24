/**
 * The same number of instructions as the asm, with registers differing: the original copies the argument to $a1 and
 * then to $a3, which holds value throughout, and this C goes from $a0 to $a2. It belongs in effect_264.c, with the
 * prototype changed to take an s32. 57 other overlays have the same function.
 */
void func_801A17B8(s32 arg0) {
    s32 value;
    s32 index;

    D_801DBD38->unkCC = (D_801DBD38->unkCC & 0x2FFFFFF) | 0x2C000000;
    value = arg0;
    if (!(value & 0x8000)) {
        s32 *table;

        value = (s32)func_801A1768(value);
        table = D_801DBD1C->unkF0.fields.unkC.wordPtr;
        D_801DBD38->unkD0 = (D_801DBD38_Struct_UnkD0 *)value;
        D_801DBD38->unkD4 = (D_801DBD38_Struct_UnkD0 *)value;
        D_801DBD38->unkE4 = table;
        value = ((D_801DBD38_Struct_UnkD0 *)value)->unk0;
        table = D_801DBD1C->unkF0.fields.unkC.wordPtr;
        D_801DBD38->unkDC = D_801DBD38->unkCA = D_801DBD38->unkCA & 0x7FFF;
        table = (s32 *)(value + (s32)table);
        D_801DBD38->unkD8 = table;
    } else {
        s32 *table;

        index = value & 0xFF;
        value = (s32)func_801A1768((value & 0x7F00) >> 8);
        table = D_801DBD1C->unkF0.fields.unkC.wordPtr;
        D_801DBD38->unkD0 = (D_801DBD38_Struct_UnkD0 *)value;
        D_801DBD38->unkD4 = (D_801DBD38_Struct_UnkD0 *)value;
        D_801DBD38->unkE4 = table;
        value = ((D_801DBD38_Struct_UnkD0 *)value)[index].unk0;
        table = D_801DBD1C->unkF0.fields.unkC.wordPtr;
        D_801DBD38->unkDC = D_801DBD38->unkCA = D_801DBD38->unkCA | 0x8000;
        table = (s32 *)(value + (s32)table);
        D_801DBD38->unkD8 = table;
    }
    value = 5;
    func_801A1188(value);
}
