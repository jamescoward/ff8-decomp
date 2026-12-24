// Complete C for func_801A3D14 in effect_223, not in src/ yet. The original tests a stack slot (0x30) that it only
// sets when FUNC_801A3D14_FLAG_1 is set, and that test picks the depth buffer the first row uses. With count set to 1
// on that path, equiv.py agrees in 73 of 76 trials; the original's stale slot held 0 in the other three. A person has
// to decide what the C should do there.

// A POLY_GT4 between two texture window commands, all in one packet.
typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ POLY_GT4 unk8;
    /** 0x3C */ u32 unk3C;
    /** 0x40 */ s32 unk40;
} func_801A3D14_prim;

// func_801A3D14 fills most of the scratch block with its own values. D_801BFD78_Struct has pointers of other
// types at 0x30, 0x40, 0x60, 0x68 and 0x90 and a matrix across 0xE0, so its fields can't hold them.
typedef struct {
    /** 0x00 */ u8 pad0[0x20];
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ s32 *unk40;
    /** 0x44 */ u8 pad44[0xC];
    /** 0x50 */ s32 unk50;
    /** 0x54 */ s32 unk54;
    /** 0x58 */ u32 unk58;
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ func_801A3D14_prim *unk60;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ s32 unk68;
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ u8 pad80[0x4];
    /** 0x84 */ s32 unk84;
    /** 0x88 */ s32 unk88;
    /** 0x8C */ s32 unk8C;
    /** 0x90 */ s32 unk90;
    /** 0x94 */ s32 unk94;
    /** 0x98 */ s32 unk98;
    /** 0x9C */ s32 unk9C;
    /** 0xA0 */ union {
        s32 words[3];
        s16 half[6];
    } unkA0;
    /** 0xAC */ u16 unkAC;
    /** 0xAE */ u8 padAE[0x2];
    /** 0xB0 */ s16 unkB0;
    /** 0xB2 */ s16 unkB2;
    /** 0xB4 */ s16 unkB4;
    /** 0xB6 */ s16 unkB6;
    /** 0xB8 */ s16 unkB8;
    /** 0xBA */ s16 unkBA;
    /** 0xBC */ s32 unkBC;
    /** 0xC0 */ SVECTOR unkC0;
    /** 0xC8 */ u8 padC8[0x18];
    /** 0xE0 */ s32 *unkE0;
    /** 0xE4 */ s32 unkE4;
    /** 0xE8 */ u8 padE8[0x8];
    /** 0xF0 */ union {
        s32 word;
        D_801BFD80_Struct_Unk9C *structPtr;
    } unkF0;
    /** 0xF4 */ s32 unkF4;
    /** 0xF8 */ s32 unkF8;
    /** 0xFC */ s32 unkFC;
} func_801A3D14_scratch;

// The match needs one local for both the depth and the ordering table entry it picks.
typedef union {
    s32 word;
    u32 *ptr;
} func_801A3D14_sum;

// The match needs one local for the step, the compared texture coordinate and the packet.
typedef union {
    s32 word;
    func_801A3D14_prim *prim;
} func_801A3D14_value;

#define FUNC_801A3D14_FLAG_10 0x10
#define FUNC_801A3D14_FLAG_1 0x1
#define FUNC_801A3D14_CODE 0x3C000000

void func_801A3D14(void) {
    func_801A3D14_scratch *scratch;
    func_801A3D14_value temp;
    func_801A3D14_prim *next;
    s16 *prevDepths;
    func_801A3D14_prim *cur;
    func_801A3D14_prim *prev;
    s32 radius;
    s32 radiusStep;
    s32 angle;
    s32 angleStep;
    s32 heightStep;
    s32 height;
    s32 texU;
    s16 *depths;
    s32 count;
    s16 *args;
    s16 *fade;
    D_801BFD94_Struct *entry;
    D_801BFD94_Struct *wave;
    D_801BFD80_Struct_Unk9C *texture;
    s32 value;
    func_801A3D14_sum sum;
    s32 xy;
    s32 depth;
    s32 prevDepth;

    scratch = (func_801A3D14_scratch *)D_801BFD78;
    if (D_801BFD94->unkB8[3].word == 0) {
        D_801BFD94->unkB8[3].word = -1;
        if (D_801BFD94->unkB8[1].ptr == NULL) {
            D_801BFD94->unkB8[1].ptr = &D_801BFEA4.sv[0].vx;
        }
    }
    args = D_801BFD94->unkB8[0].ptr;
    fade = D_801BFD94->unkB8[1].ptr;
    func_801A2FF4(args[3]);
    entry = func_801A11DC(args[3]);
    scratch->unkF0.word = args[4];
    if (scratch->unkF0.word == 0) {
        wave = NULL;
    } else {
        wave = func_801A11DC(scratch->unkF0.word);
    }
    scratch->unkE0 = (s32 *)(D_801BFD80->unk74.ptr + 0x400);
    func_801A1BC4(args[5]);
    scratch->unkE4 = scratch->unkF8;
    texture = scratch->unkF0.structPtr;
    value = texture->unk4;
    if (scratch->unkF4 & D_801BFD78_STRUCT_UNKF8_FLAG_80) {
        value *= 2;
    }
    scratch->unk30 = value;
    scratch->unk34 = texture->unk6;
    scratch->unk50 = D_801BFD94->unk8C.pad;
    scratch->unk54 = D_801BFD94->unk94.pad;
    scratch->unk58 = D_801BFD94->unkCC | FUNC_801A3D14_CODE;
    scratch->unk5C = 0;
    scratch->unk60 = (func_801A3D14_prim *)D_801BFD80->unk7C;
    scratch->unk98 = 0;
    scratch->unk9C = 0;
    scratch->unk64 = args[0];
    scratch->unk68 = entry->unk8C.vz << 16;
    scratch->unk6C = 0x10000000 / scratch->unk64;
    scratch->unk70 = args[2];
    scratch->unk74 = D_801BFD94->unk8C.vy;
    scratch->unk7C = D_801BFD94->unk8C.vz << 8;
    value = D_801BFD94->unk94.vx << 8;
    value -= scratch->unk7C;
    scratch->unk78 = value / scratch->unk70;
    scratch->unk20 = D_801BFD94->unk8C.vx << 16;
    scratch->unk24 = (scratch->unk30 << 16) / scratch->unk70;
    scratch->unk28 = 0;
    scratch->unk2C = args[1];
    scratch->unk84 = D_801BFD94->unk94.vy << 8;
    scratch->unk88 = D_801BFD94->unk94.vz << 8;
    scratch->unkAC = args[6];
    scratch->unkB0 = fade[0];
    scratch->unkB2 = fade[1];
    scratch->unkB4 = fade[2];
    scratch->unkB6 = fade[3];
    scratch->unkB8 = 0;
    scratch->unkBA = 256;
    if (wave == NULL) {
        scratch->unkA0.words[0] = 0;
        scratch->unkA0.words[1] = 0;
        scratch->unkA0.words[2] = 0;
    } else {
        scratch->unkA0.half[0] = wave->unk94.vx << 8;
        scratch->unkA0.half[1] = wave->unk94.vy;
        scratch->unkA0.half[2] = wave->unk94.vz;
        scratch->unkA0.half[3] = wave->unk8C.vx;
        scratch->unkA0.half[4] = wave->unk8C.vy;
        scratch->unkA0.half[5] = wave->unk8C.vz;
    }
    scratch->unk90 = entry->unk8C.vx << 16;
    scratch->unk94 = entry->unk8C.vy << 12;
    if (!(scratch->unkAC & FUNC_801A3D14_FLAG_1)) {
        scratch->unk8C = entry->unk94.vz << 16;
        // The original doesn't set count here and tests whatever the stack held.
        count = 1;
    } else {
        temp.word = scratch->unk94;
        value = scratch->unk90;
        sum.word = 0;
        for (count = scratch->unk70; count > 1; count--) {
            value += temp.word;
            sum.word += value;
        }
        scratch->unk8C = (entry->unk94.vz << 16) - sum.word;
    }

    cur = scratch->unk60;
    radius = scratch->unk7C;
    radiusStep = scratch->unk78;
    angle = scratch->unk68;
    angleStep = scratch->unk84;
    height = scratch->unk8C;
    heightStep = scratch->unk90;
    scratch->unk40 = scratch->unkE0;
    texU = scratch->unk20;
    if (count == 0) {
        depths = (s16 *)D_801BFD80->unk74.ptr;
    } else {
        depths = (s16 *)(D_801BFD80->unk74.ptr + 0x200);
    }
    value = angle >> 16;
    scratch->unkC0.vx = (rcos(value) * (radius >> 4)) >> 16;
    scratch->unkC0.vy = (rsin(value) * (radius >> 4)) >> 16;
    if (wave == NULL) {
        scratch->unkC0.vz = height >> 16;
        *scratch->unk40 = height >> 16;
    } else {
        value = (rsin(scratch->unkA0.half[3] * 16) * scratch->unkA0.half[0]) >> 4;
        scratch->unkC0.vz = (value + height) >> 16;
        *scratch->unk40 = (value + height) >> 16;
        scratch->unkA0.half[1] += scratch->unkA0.half[2];
        scratch->unkA0.half[0] += scratch->unkA0.half[1];
        scratch->unkA0.half[4] += scratch->unkA0.half[5];
        scratch->unkA0.half[3] += scratch->unkA0.half[4];
    }
    if (scratch->unkAC & FUNC_801A3D14_FLAG_10) {
        value = scratch->unkC0.vy;
        scratch->unkC0.vy = scratch->unkC0.vz;
        scratch->unkC0.vz = value;
    }
    scratch->unk40++;
    *depths = RotTransPers(&scratch->unkC0, (s32 *)&cur->unk8.x0, &scratch->unkFC, &scratch->unkFC);
    value = texU >> 16;
    value %= scratch->unk30;
    value += scratch->unk98;
    cur->unk8.u0 = cur->unk8.u2 = value;
    cur->unk8.v0 = cur->unk8.v1 = scratch->unk28 + scratch->unk9C;
    func_801A4BAC();
    *(s32 *)&cur->unk8.r0 = *(s32 *)&cur->unk8.r2 = scratch->unkBC;
    next = cur + 1;
    scratch->unk5C++;
    for (count = scratch->unk70; count > 0; count--) {
        radiusStep += scratch->unk74;
        radius += radiusStep;
        angleStep += scratch->unk88;
        angle += angleStep;
        heightStep += scratch->unk94;
        height += heightStep;
        texU += scratch->unk24;
        value = angle >> 16;
        scratch->unkC0.vx = (rcos(value) * (radius >> 4)) >> 16;
        scratch->unkC0.vy = (rsin(value) * (radius >> 4)) >> 16;
        if (wave == NULL) {
            scratch->unkC0.vz = height >> 16;
            *scratch->unk40 = height >> 16;
        } else {
            value = (rsin(scratch->unkA0.half[3] * 16) * scratch->unkA0.half[0]) >> 4;
            scratch->unkC0.vz = (value + height) >> 16;
            *scratch->unk40 = (value + height) >> 16;
            scratch->unkA0.half[1] += scratch->unkA0.half[2];
            scratch->unkA0.half[0] += scratch->unkA0.half[1];
            scratch->unkA0.half[4] += scratch->unkA0.half[5];
            scratch->unkA0.half[3] += scratch->unkA0.half[4];
        }
        if (scratch->unkAC & FUNC_801A3D14_FLAG_10) {
            value = scratch->unkC0.vy;
            scratch->unkC0.vy = scratch->unkC0.vz;
            scratch->unkC0.vz = value;
        }
        scratch->unk40++;
        *depths = RotTransPers(&scratch->unkC0, (s32 *)&next->unk8.x0, &scratch->unkFC, &scratch->unkFC);
        *(s32 *)&cur->unk8.x1 = *(s32 *)&next->unk8.x0;
        func_801A4BAC();
        *(s32 *)&cur->unk8.r1 = *(s32 *)&cur->unk8.r3 = scratch->unkBC;
        *(s32 *)&next->unk8.r0 = *(s32 *)&next->unk8.r2 = scratch->unkBC;
        value = texU >> 16;
        value %= scratch->unk30;
        if (value != 0) {
            value += scratch->unk98;
            temp.word = cur->unk8.u0;
            if (temp.word < value) {
                cur->unk8.u1 = cur->unk8.u3 = value;
                next->unk8.u0 = next->unk8.u2 = value;
            } else {
                next->unk8.u0 = next->unk8.u2 = value;
                cur->unk8.u1 = cur->unk8.u3 = scratch->unk30 + value;
            }
        } else {
            next->unk8.u0 = next->unk8.u2 = scratch->unk98;
            cur->unk8.u1 = cur->unk8.u3 = scratch->unk98 + scratch->unk30;
        }
        next->unk8.v0 = next->unk8.v1 = cur->unk8.v0;
        cur++;
        next++;
        scratch->unk5C++;
    }

    prev = cur;
    for (; scratch->unk64 > 0; scratch->unk64--) {
        radius = scratch->unk7C;
        radiusStep = scratch->unk78;
        prev = cur - scratch->unk70;
        angleStep = scratch->unk84;
        scratch->unk40 = scratch->unkE0;
        scratch->unk28 += scratch->unk2C;
        scratch->unk68 += scratch->unk6C;
        angle = scratch->unk68;
        value = scratch->unk64 & 1;
        if (value == 0) {
            depths = (s16 *)(D_801BFD80->unk74.ptr + 0x200);
            prevDepths = (s16 *)D_801BFD80->unk74.ptr;
        } else {
            prevDepths = (s16 *)(D_801BFD80->unk74.ptr + 0x200);
            depths = (s16 *)D_801BFD80->unk74.ptr;
        }
        value = angle >> 16;
        scratch->unkC0.vx = (rcos(value) * (radius >> 4)) >> 16;
        scratch->unkC0.vy = (rsin(value) * (radius >> 4)) >> 16;
        scratch->unkC0.vz = *scratch->unk40;
        if (scratch->unkAC & FUNC_801A3D14_FLAG_10) {
            value = scratch->unkC0.vy;
            scratch->unkC0.vy = scratch->unkC0.vz;
            scratch->unkC0.vz = value;
        }
        scratch->unk40++;
        *depths = RotTransPers(&scratch->unkC0, (s32 *)&cur->unk8.x0, &scratch->unkFC, &scratch->unkFC);
        *(s32 *)&prev->unk8.x2 = *(s32 *)&cur->unk8.x0;
        *(s32 *)&cur->unk8.r0 = *(s32 *)&cur->unk8.r2 = *(s32 *)&prev->unk8.r0;
        *(s32 *)&cur->unk8.r1 = *(s32 *)&cur->unk8.r3 = *(s32 *)&prev->unk8.r1;
        cur->unk8.u0 = cur->unk8.u2 = prev->unk8.u0;
        cur->unk8.u1 = cur->unk8.u3 = prev->unk8.u1;
        value = scratch->unk28 % scratch->unk34;
        if (value != 0) {
            value += scratch->unk9C;
            prev->unk8.v2 = prev->unk8.v3 = value;
            cur->unk8.v0 = cur->unk8.v1 = value;
            scratch->unk38 = scratch->unk3C = value;
        } else {
            cur->unk8.v0 = cur->unk8.v1 = scratch->unk9C;
            prev->unk8.v2 = prev->unk8.v3 = scratch->unk9C + scratch->unk34;
            scratch->unk38 = scratch->unk9C;
            scratch->unk3C = scratch->unk9C + scratch->unk34;
        }
        next = cur;
        for (count = scratch->unk70; count > 0; count--) {
            setlen(prev, 16);
            prev->unk8.tag = 0;
            prev->unk3C = 0xE2000000;
            prev->unk40 = 0;
            prev->unk8.tpage = scratch->unk50;
            prev->unk8.clut = scratch->unk54;
            prev->unk4 = scratch->unkE4;
            radiusStep += scratch->unk74;
            radius += radiusStep;
            angleStep += scratch->unk88;
            angle += angleStep;
            value = angle >> 16;
            scratch->unkC0.vx = (rcos(value) * (radius >> 4)) >> 16;
            scratch->unkC0.vy = (rsin(value) * (radius >> 4)) >> 16;
            scratch->unkC0.vz = *scratch->unk40;
            next++;
            if (scratch->unkAC & FUNC_801A3D14_FLAG_10) {
                value = scratch->unkC0.vy;
                scratch->unkC0.vy = scratch->unkC0.vz;
                scratch->unkC0.vz = value;
            }
            scratch->unk40++;
            value = RotTransPers(&scratch->unkC0, (s32 *)&next->unk8.x0, &scratch->unkFC, &scratch->unkFC);
            depth = *depths++;
            prevDepth = *prevDepths++;
            *depths = value;
            sum.word = depth + prevDepth;
            sum.word += value + *prevDepths;
            sum.word /= 4;
            xy = *(s32 *)&next->unk8.x0;
            *(s32 *)&prev->unk8.x3 = *(s32 *)&cur->unk8.x1 = xy;
            *(s32 *)&cur->unk8.r0 = *(s32 *)&cur->unk8.r2 = *(s32 *)&prev->unk8.r0;
            *(s32 *)&cur->unk8.r1 = *(s32 *)&cur->unk8.r3 = *(s32 *)&prev->unk8.r1;
            sum.word >>= 2;
            next->unk8.v0 = next->unk8.v1 = scratch->unk38;
            temp.prim = prev;
            temp.prim->unk8.v2 = temp.prim->unk8.v3 = scratch->unk3C;
            prev = temp.prim + 1;
            next->unk8.u0 = next->unk8.u2 = prev->unk8.u0;
            *(s32 *)&prev->unk8.x2 = xy;
            next->unk8.u1 = next->unk8.u3 = prev->unk8.u1;
            cur++;
            if (sum.word > 0) {
                if (sum.word < 4095) {
                    sum.word *= sizeof(u32);
                    sum.word += (s32)D_801BFD7C->unk4C;
                    addPrim(sum.ptr, temp.prim);
                }
            }
        }
    }
    D_801BFD80->unk7C = (s32)prev;
}
