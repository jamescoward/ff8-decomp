// Complete C for func_801A40F0 in effect_229 (and the ten copies of it), kept out of src/ because equiv.py can't
// agree: where D_801DA39C->unk45 is set, or D_801DA3B4->unk8C.vx is negative, and flag 1 of the block's unk10 is
// clear, the original reads $s6 + 0x8C with $s6 still the caller's, and stores the result times 16 at
// D_801DA398 + 0x90. This C reads unk98->unk8C.vx there. 47 of 57 trials agree, and the five of the others that
// equiv.py shows all start from that read. A person has to decide whether the difference can be accepted.

#define FUNC_801A40F0_POINTS_COUNT 9

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[0xE];
    /** 0x20 */ SVECTOR unk20[1][FUNC_801A40F0_POINTS_COUNT];
} func_801A40F0_block;

// D_801DA3B4_Struct_UnkB8 needs one more member: func_801A40F0_block *blockPtr;

#define FUNC_801A40F0_FLAG_1 0x1
#define FUNC_801A40F0_UNK4A_FLAG_1 0x1
#define FUNC_801A40F0_VALUE_2000000 0x2000000
#define FUNC_801A40F0_CODE_G4 0x38000000
#define FUNC_801A40F0_MODE 0xE1000000

// func_801A40F0 lays the middle of D_801DA398_Struct out differently.
typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ s32 unk60;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ SVECTOR *unk68;
    /** 0x6C */ SVECTOR *unk6C;
    /** 0x70 */ func_800BB368_out *unk70;
    /** 0x74 */ func_800BB368_out *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ u32 *unk84;
    /** 0x88 */ s32 unk88;
    /** 0x8C */ u8 pad8C[0x4];
    /** 0x90 */ s32 unk90;
    /** 0x94 */ s32 unk94;
    /** 0x98 */ D_801DA3B4_Struct *unk98;
    /** 0x9C */ D_801DA3B4_Struct *unk9C;
} func_801A40F0_view;

// A draw mode packet and a gouraud quad in one.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ u32 unk24;
    /** 0x28 */ s32 unk28;
} func_801A40F0_prim;

void func_801A40F0(void) {
    func_801A40F0_block *block;
    func_801A40F0_prim *prim;
    D_801DA3B4_Struct *source;
    D_801DA3B4_Struct *entry;
    SVECTOR *first;
    SVECTOR *second;
    func_800BB368_out *point;
    func_800BB368_out *near;
    func_800BB368_out *far;
    u16 *args;
    u32 *colours;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 angle;
    s32 turned;
    s32 value;
    s32 total;
    s32 step;
    s32 i;

    block = D_801DA3B4->unkB8[1].blockPtr;
    if (block == NULL) {
        args = (u16 *)D_801DA3B4->unkB8[0].ptr;
        total = args[4];
        block = func_801A1604(total * sizeof(block->unk20[0]) + 0x20);
        D_801DA3B4->unkB8[1].blockPtr = block;
        block->unk2 = total;
        block->unk0 = 1;
        block->unk4 = 1;
        block->unk8 = args[7];
        block->unkA = args[5];
        block->unkC = args[6];
        block->unkE = 0;
        block->unk10 = args[8];
        block->unk6 = args[0];
        ((func_801A40F0_view *)D_801DA398)->unk98 = func_801A11DC(args[0]);
        x = D_801DA3B4->unk94.vx;
        y = D_801DA3B4->unk94.vy;
        z = D_801DA3B4->unk94.vz;
        first = block->unk20[0];
        second = block->unk20[1];
        first[0].vx = x;
        first[0].vy = y;
        first[0].vz = z;
        if (block->unk10 & FUNC_801A40F0_FLAG_1) {
            angle = func_801A2194(x, z, x + (D_801DA3B4->unk68.words[3] >> 16), z + (D_801DA3B4->unk68.words[5] >> 16)) & 0xFFF;
            second[0].pad = angle;
            first[0].pad = angle;
            angle = func_801A2194(y, z, y + (D_801DA3B4->unk68.words[4] >> 16), z + (D_801DA3B4->unk68.words[5] >> 16));
        } else {
            angle = func_801A2194(x, z, x + (s16)args[1], z + (s16)args[3]) & 0xFFF;
            second[0].pad = angle;
            first[0].pad = angle;
            angle = func_801A2194(y, z, y + (s16)args[2], z + (s16)args[3]);
        }
        second[1].pad = angle & 0xFFF;
        first[1].pad = angle & 0xFFF;
        value = rsin(angle);
        ((SVECTOR *)&D_801DA398->unkD0)->vy = value;
        angle = first[0].pad;
        value = rcos(angle);
        ((SVECTOR *)&D_801DA398->unkD0)->vz = value;
        value = rsin(angle);
        ((SVECTOR *)&D_801DA398->unkD0)->vx = value;
        turned = func_801A26E8(&D_801DA4C4.sv[0], (SVECTOR *)&D_801DA398->unkD0, &D_801DA398->unkA0.mtx);
        SetRotMatrix(&D_801DA398->unkA0.mtx);
        // Without the casts gcc hands the macro the halves without their sign.
        gte_ldtr((s32)first[0].vx, (s32)first[0].vy, (s32)first[0].vz);
        func_801A5248(D_801DA3B4->unk8C.vz, 0, first, turned);
        value = 0;
        if (!(block->unk10 & FUNC_801A40F0_FLAG_1)) {
            value = D_801DA3B4->unk8C.vx;
        }
        func_801A5248(D_801DA3B4->unk8C.vz, value, second, turned);
        ((func_801A40F0_view *)D_801DA398)->unk68 = first;
        ((func_801A40F0_view *)D_801DA398)->unk6C = second;
        ((func_801A40F0_view *)D_801DA398)->unk80 = block->unk0;
        ((func_801A40F0_view *)D_801DA398)->unk78 = block->unk4;
        entry = func_801A11DC(block->unk8);
        ((func_801A40F0_view *)D_801DA398)->unk9C = entry;
    } else {
        source = func_801A11DC(block->unk6);
        ((func_801A40F0_view *)D_801DA398)->unk98 = source;
        entry = func_801A11DC(block->unk8);
        ((func_801A40F0_view *)D_801DA398)->unk9C = entry;
        if (D_801DA39C->unk45 == 0) {
            value = D_801DA3B4->unk8C.vx;
            if (value < 0) {
                if (value != -2) {
                    block->unkE++;
                    if (block->unkE >= block->unk2) {
                        return;
                    }
                }
                ((func_801A40F0_view *)D_801DA398)->unk6C = D_801DA3B4->unkB8[1].blockPtr->unk20[(u32)block->unk0 % block->unk2];
            } else {
                value = block->unk4 + 1;
                total = block->unk2;
                block->unk0++;
                if (value < total) {
                    block->unk4 = value;
                }
                block = D_801DA3B4->unkB8[1].blockPtr;
                value = block->unk0;
                ((func_801A40F0_view *)D_801DA398)->unk80 = value;
                total = block->unk2;
                second = block->unk20[value % total];
                ((func_801A40F0_view *)D_801DA398)->unk6C = second;
                first = block->unk20[(value - 1) % total];
                ((func_801A40F0_view *)D_801DA398)->unk68 = first;
                ((func_801A40F0_view *)D_801DA398)->unk78 = block->unk4;
                source = ((func_801A40F0_view *)D_801DA398)->unk98;
                if (block->unk10 & FUNC_801A40F0_FLAG_1) {
                    value = func_801A51B4(&D_801DA3B4->unk94, first, second);
                    ((func_801A40F0_view *)D_801DA398)->unk94 = value;
                } else {
                    func_801A4FE4(&source->unk94, first, second);
                }
                turned = func_801A26E8(&D_801DA4C4.sv[0], (SVECTOR *)&D_801DA398->unkD0.words[4], &D_801DA398->unkA0.mtx);
                SetRotMatrix(&D_801DA398->unkA0.mtx);
                // Without the casts gcc hands the macro the halves without their sign.
                gte_ldtr((s32)first[0].vx, (s32)first[0].vy, (s32)first[0].vz);
                if (block->unk10 & FUNC_801A40F0_FLAG_1) {
                    func_801A5248(D_801DA3B4->unk8C.vz, ((func_801A40F0_view *)D_801DA398)->unk94, second, turned);
                    dx = D_801DA3B4->unk94.vx - second[0].vx;
                    dy = D_801DA3B4->unk94.vy - second[0].vy;
                    dz = D_801DA3B4->unk94.vz - second[0].vz;
                    for (i = 0; i < FUNC_801A40F0_POINTS_COUNT; i++) {
                        second[i].vx += dx;
                        second[i].vy += dy;
                        second[i].vz += dz;
                    }
                } else {
                    func_801A5248(D_801DA3B4->unk8C.vz, D_801DA3B4->unk8C.vx, second, turned);
                    x = second[0].vx;
                    D_801DA3B4->unk94.vx = x;
                    D_801DA3B4->unk50[3].word = x << 16;
                    y = second[0].vy;
                    D_801DA3B4->unk94.vy = y;
                    D_801DA3B4->unk50[4].word = y << 16;
                    z = second[0].vz;
                    D_801DA3B4->unk94.vz = z;
                    D_801DA3B4->unk50[5].word = z << 16;
                    dx = source->unk94.vx - x;
                    dy = source->unk94.vy - y;
                    dz = source->unk94.vz - z;
                    value = SquareRoot0(dx * dx + dy * dy + dz * dz);
                    if (source->unk8C.vy >= value) {
                        D_801DA3B4->unk4A |= FUNC_801A40F0_UNK4A_FLAG_1;
                    } else {
                        D_801DA3B4->unk4A &= 0xFFFF & ~FUNC_801A40F0_UNK4A_FLAG_1;
                    }
                }
            }
        }
    }
    block = D_801DA3B4->unkB8[1].blockPtr;
    if (block->unk10 & FUNC_801A40F0_FLAG_1) {
        value = D_801DA3B4->unk8C.vy;
    } else {
        value = ((func_801A40F0_view *)D_801DA398)->unk98->unk8C.vx;
    }
    ((func_801A40F0_view *)D_801DA398)->unk90 = value << 4;
    entry = ((func_801A40F0_view *)D_801DA398)->unk9C;
    colours = (u32 *)(D_801DA3A0->unk74.word + 0x100);
    ((func_801A40F0_view *)D_801DA398)->unk84 = colours;
    D_801DA398->unkF0.vec.vx = block->unkA;
    D_801DA398->unkF0.vec.vy = block->unkC;
    D_801DA398->unkF0.vec.vz = block->unk2;
    func_801A5404(entry->unk94.vx | (entry->unk94.vy << 8) | (entry->unk94.vz << 16) | FUNC_801A40F0_VALUE_2000000,
                  entry->unk8C.vx | (entry->unk8C.vy << 8) | (entry->unk8C.vz << 16) | FUNC_801A40F0_VALUE_2000000,
                  (CVECTOR *)colours);
    func_801A3184();
    prim = (func_801A40F0_prim *)D_801DA3A0->unk7C;
    first = D_801DA3B4->unkB8[1].blockPtr->unk20[(u32)block->unk0 % block->unk2];
    ((func_801A40F0_view *)D_801DA398)->unk6C = first;
    point = (func_800BB368_out *)D_801DA3A0->unk74.word;
    for (i = 0; i < FUNC_801A40F0_POINTS_COUNT; i++) {
        point[i].unk4 = RotTransPers(&first[i], &point[i].unk0, &D_801DA398->unkF0.vec.pad, &D_801DA398->unkF0.vec.pad);
    }
    ((func_801A40F0_view *)D_801DA398)->unk7C = 0;
    ((func_801A40F0_view *)D_801DA398)->unk60 = (D_801DA3B4->unkCC & D_801DA3B4_STRUCT_UNKCC_FLAG_2000000) | FUNC_801A40F0_CODE_G4;
    ((func_801A40F0_view *)D_801DA398)->unk64 = D_801DA3B4->unk8C.pad | FUNC_801A40F0_MODE;
    value = block->unk4;
    ((func_801A40F0_view *)D_801DA398)->unk88 = value;
    colours = ((func_801A40F0_view *)D_801DA398)->unk84;
    if (block->unkE != 0) {
        colours += block->unkE * 2;
        ((func_801A40F0_view *)D_801DA398)->unk88 = value - block->unkE;
    }
    while (1) {
        step = ((func_801A40F0_view *)D_801DA398)->unk7C + 1;
        ((func_801A40F0_view *)D_801DA398)->unk7C = step;
        if (((func_801A40F0_view *)D_801DA398)->unk88 < step) {
            break;
        }
        first = D_801DA3B4->unkB8[1].blockPtr->unk20[(block->unk0 - step) % block->unk2];
        ((func_801A40F0_view *)D_801DA398)->unk68 = first;
        point = (func_800BB368_out *)D_801DA3A0->unk74.word;
        if (step & 1) {
            ((func_801A40F0_view *)D_801DA398)->unk74 = point;
            ((func_801A40F0_view *)D_801DA398)->unk70 = point + 16;
            point += 16;
        } else {
            ((func_801A40F0_view *)D_801DA398)->unk70 = point;
            ((func_801A40F0_view *)D_801DA398)->unk74 = point + 16;
        }
        for (i = 0; i < FUNC_801A40F0_POINTS_COUNT; i++) {
            gte_func_801A459C(&first[i]);
            gte_rtps();
            gte_stsxy(&point[i].unk0);
            // The original stores the depth as a halfword, for which the SDK has no macro.
            gte_stsz(&value);
            *(s16 *)&point[i].unk4 = value;
        }
        far = ((func_801A40F0_view *)D_801DA398)->unk70;
        near = ((func_801A40F0_view *)D_801DA398)->unk74;
        setlen(prim, 10);
        prim->unk8 = 0;
        prim->unk4 = ((func_801A40F0_view *)D_801DA398)->unk64;
        prim->unkC = ((func_801A40F0_view *)D_801DA398)->unk60;
        prim->unk1C = 0;
        prim->unk14 = colours[1];
        prim->unk24 = colours[3];
        prim->unk10 = near[1].unk0;
        prim->unk18 = near[3].unk0;
        prim->unk20 = far[1].unk0;
        prim->unk28 = far[3].unk0;
        func_801A4F80(*(u16 *)&near[1].unk4 + *(u16 *)&near[3].unk4 + *(u16 *)&far[1].unk4 + *(u16 *)&far[3].unk4, (u32 *)prim);
        prim++;
        setlen(prim, 10);
        prim->unk8 = 0;
        prim->unk4 = ((func_801A40F0_view *)D_801DA398)->unk64;
        prim->unkC = ((func_801A40F0_view *)D_801DA398)->unk60;
        prim->unk1C = 0;
        prim->unk14 = colours[1];
        prim->unk24 = colours[3];
        prim->unk10 = near[2].unk0;
        prim->unk18 = near[4].unk0;
        prim->unk20 = far[2].unk0;
        prim->unk28 = far[4].unk0;
        func_801A4F80(*(u16 *)&near[2].unk4 + *(u16 *)&near[4].unk4 + *(u16 *)&far[2].unk4 + *(u16 *)&far[4].unk4, (u32 *)prim);
        prim++;
        setlen(prim, 10);
        prim->unk8 = 0;
        prim->unk4 = ((func_801A40F0_view *)D_801DA398)->unk64;
        prim->unkC = colours[1];
        prim->unk14 = colours[0];
        prim->unk1C = colours[3];
        prim->unk24 = colours[2];
        prim->unk10 = near[3].unk0;
        prim->unk18 = near[0].unk0;
        prim->unk20 = far[3].unk0;
        prim->unk28 = far[0].unk0;
        func_801A4F80(*(u16 *)&near[3].unk4 + *(u16 *)&near[0].unk4 + *(u16 *)&far[3].unk4 + *(u16 *)&far[0].unk4, (u32 *)prim);
        prim++;
        setlen(prim, 10);
        prim->unk8 = 0;
        prim->unk4 = ((func_801A40F0_view *)D_801DA398)->unk64;
        prim->unkC = colours[1];
        prim->unk14 = colours[0];
        prim->unk1C = colours[3];
        prim->unk24 = colours[2];
        prim->unk10 = near[4].unk0;
        prim->unk18 = near[0].unk0;
        prim->unk20 = far[4].unk0;
        prim->unk28 = far[0].unk0;
        func_801A4F80(*(u16 *)&near[4].unk4 + *(u16 *)&near[0].unk4 + *(u16 *)&far[4].unk4 + *(u16 *)&far[0].unk4, (u32 *)prim);
        prim++;
        setlen(prim, 10);
        prim->unk8 = 0;
        prim->unk4 = ((func_801A40F0_view *)D_801DA398)->unk64;
        prim->unkC = ((func_801A40F0_view *)D_801DA398)->unk60;
        prim->unk1C = 0;
        prim->unk14 = colours[1];
        prim->unk24 = colours[3];
        prim->unk10 = near[5].unk0;
        prim->unk18 = near[7].unk0;
        prim->unk20 = far[5].unk0;
        prim->unk28 = far[7].unk0;
        func_801A4F80(*(u16 *)&near[5].unk4 + *(u16 *)&near[7].unk4 + *(u16 *)&far[5].unk4 + *(u16 *)&far[7].unk4, (u32 *)prim);
        prim++;
        setlen(prim, 10);
        prim->unk8 = 0;
        prim->unk4 = ((func_801A40F0_view *)D_801DA398)->unk64;
        prim->unkC = ((func_801A40F0_view *)D_801DA398)->unk60;
        prim->unk1C = 0;
        prim->unk14 = colours[1];
        prim->unk24 = colours[3];
        prim->unk10 = near[6].unk0;
        prim->unk18 = near[8].unk0;
        prim->unk20 = far[6].unk0;
        prim->unk28 = far[8].unk0;
        func_801A4F80(*(u16 *)&near[6].unk4 + *(u16 *)&near[8].unk4 + *(u16 *)&far[6].unk4 + *(u16 *)&far[8].unk4, (u32 *)prim);
        prim++;
        setlen(prim, 10);
        prim->unk8 = 0;
        prim->unk4 = ((func_801A40F0_view *)D_801DA398)->unk64;
        prim->unkC = colours[1];
        prim->unk14 = colours[0];
        prim->unk1C = colours[3];
        prim->unk24 = colours[2];
        prim->unk10 = near[7].unk0;
        prim->unk18 = near[0].unk0;
        prim->unk20 = far[7].unk0;
        prim->unk28 = far[0].unk0;
        func_801A4F80(*(u16 *)&near[7].unk4 + *(u16 *)&near[0].unk4 + *(u16 *)&far[7].unk4 + *(u16 *)&far[0].unk4, (u32 *)prim);
        prim++;
        setlen(prim, 10);
        prim->unk8 = 0;
        prim->unk4 = ((func_801A40F0_view *)D_801DA398)->unk64;
        prim->unkC = colours[1];
        prim->unk14 = colours[0];
        prim->unk1C = colours[3];
        prim->unk24 = colours[2];
        prim->unk10 = near[8].unk0;
        prim->unk18 = near[0].unk0;
        prim->unk20 = far[8].unk0;
        prim->unk28 = far[0].unk0;
        func_801A4F80(*(u16 *)&near[8].unk4 + *(u16 *)&near[0].unk4 + *(u16 *)&far[8].unk4 + *(u16 *)&far[0].unk4, (u32 *)prim);
        prim++;
        colours += 2;
    }
    D_801DA3A0->unk7C = (s32)prim;
}
