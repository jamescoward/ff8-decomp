// effect_243, two instructions out of order. It also needs, in effect_243.h: s32 unk168[3] at 0x168 of
// D_801CCF6C_Struct, D_801CCF74_STRUCT_UNK8_FLAG_2000 (0x2000), D_801CCF6C_UNK168_COUNT (3) and
// D_801CC9F8 as a pointer to a struct with s32 offsets at 0x20 and 0x24; and D_800E3D80, D_800E3D88,
// D_800F02B8, D_800F02EA and D_800FA500 moved from bc_object10.c into bc_object10.h.
typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s16 unk4;
} func_801A7B94_vec;

D_801CCF78_Struct *func_801A11DC(s32 arg0);

static void func_801A7B94(void) {
    // One local for all of these: the original keeps them in the same register.
    union {
        D_801CC9F8_Struct *file;
        s32 i;
        func_801A7B94_vec *vec;
    } u;
    D_801CCF78_Struct *temp;
    D_801CCF78_Struct *temp2;
    s16 *script;
    s32 xy;
    s32 xy2;
    s16 z;
    s16 z2;
    func_801A7B94_vec *src0;
    func_801A7B94_vec *src1;
    s32 value;

    switch (D_801CCF60->unk4A >> 12) {
    case 8:
        func_800BD594();
        break;
    case 1:
        u.file = D_801CC9F8;
        func_800C3BE0((u8 *)u.file + u.file->unk20);
        break;
    case 2:
        u.file = D_801CC9F8;
        value = ((u8 *)D_801CCF7C)[2];
        D_801CCF6C->unk168[value] = startVibration((u8 *)u.file + u.file->unk24, ((u8 *)D_801CCF7C)[3] + 1, 0x80);
        break;
    case 3:
        for (u.i = 0; u.i < D_801CCF6C_UNK168_COUNT; u.i++) {
            value = D_801CCF6C->unk168[u.i];
            if (value != 0) {
                stopVibration(value);
            }
        }
        break;
    case 4:
        D_800E3D80 = D_800E3D70;
        D_800E3D88 = D_800E3D78;
        D_800F02EA = D_800FA500;
        D_800F02B8 = D_800F02A0;
        break;
    case 5:
    case 6:
        func_800B7D20(1);
        break;
    case 7:
        func_800B7D20(0);
        break;
    default:
        if (!((u16)D_801CCF74->unk8 & D_801CCF74_STRUCT_UNK8_FLAG_2000)) {
            temp = D_801CCF78;
            src0 = (func_801A7B94_vec *)&temp->unk94;
            xy = src0->unk0;
            u.vec = (func_801A7B94_vec *)&D_800E3D70;
            z = src0->unk4;
            u.vec->unk0 = xy;
            *((s16 *)u.vec + 2) = z;
            D_800FA500 = temp->unk8C;
            D_800F02A0 = temp->unk8E;
            script = D_801CCF7C + 1;
            temp2 = func_801A11DC(*script);
            src1 = (func_801A7B94_vec *)&temp2->unk94;
            u.vec = (func_801A7B94_vec *)&D_800E3D78;
            u.vec->unk0 = src1->unk0;
            *((s16 *)u.vec + 2) = src1->unk4;
        }
        break;
    }
    D_801CCF7C += 2;
}
