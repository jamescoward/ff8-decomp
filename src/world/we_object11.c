#include "common.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "gamestate.h"
#include "peripherals/gamepad.h"
#include "peripherals/vibration.h"
#include "ui/icon.h"
#include "ui/window.h"
#include "world/we_object11.h"
#include "world/gte_func_800C3674.h"
#include "world/we_object0.h"
#include "world/we_object10.h"
#include "cd.h"
#include "lzs.h"
#include "field/fe_object1.h"
#include "cdrom.h"

// The layout of the SDK's TIM_IMAGE, which libgpu.h doesn't declare.
typedef struct {
    /** 0x00 */ u32 mode;
    /** 0x04 */ RECT *crect;
    /** 0x08 */ u32 *caddr;
    /** 0x0C */ RECT *prect;
    /** 0x10 */ u32 *paddr;
} func_800C2C00_tim;

/** A world model as stored on the disc. unk20 to unk34 are offsets from the model's start. */
typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ union {
        s32 offset;
        u8 *ptr;
        u16 *halves;
    } unk38;
    /** 0x3C */ u32 unk3C;
} func_800C0CA4_arg1;

#define FUNC_800C02D8_MODE_MODEL 0x11
#define FUNC_800C02D8_MODE_WEIGHTS 0x12
#define FUNC_800C02D8_RECORD_TRI 0x25010607
#define FUNC_800C02D8_RECORD_QUAD 0x2D010709
#define FUNC_800C02D8_UNK44_SIZE 0x200
// Packs one 12-bit value: the high byte goes to byte[axis] and the next two bits into byte[3].
#define FUNC_800C02D8_PACK(rec, op, axis, value, src, shift, mask) \
    do { \
        (value) = *(src)++; \
        (rec).byte[3] op ((value) >> (shift)) & (mask); \
        (rec).byte[axis] = (value) >> 2; \
    } while (0)
#define FUNC_800C02D8_GREY 0x80

/** One of the model's 64-byte polygon records. */
typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u8 pad4[4];
    /** 0x08 */ s16 unk8;
    /** 0x0A */ u8 padA[2];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u8 pad14[9];
    /** 0x1D */ u8 unk1D;
    /** 0x1E */ u8 pad1E[0xE];
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ u16 unk30;
    /** 0x32 */ u16 unk32;
    /** 0x34 */ u8 pad34[2];
    /** 0x36 */ s16 unk36;
    /** 0x38 */ u8 pad38[8];
} func_800C02D8_record;

/** A word of D_800E1D58_Struct.unk58, which the weights pass fills a halfword or a byte at a time. */
typedef union {
    /** 0x00 */ u32 word;
    struct {
        /** 0x00 */ u16 lo;
        /** 0x02 */ u16 hi;
    } half;
    /** 0x00 */ u8 byte[4];
} func_800C02D8_weight;

// These are private, but gcc warns about a static prototype while the body is still asm.
u8 *func_800C02D8(void *arg0, s32 arg1, s32 arg2, s32 arg3);
u8 *func_800C0CA4(s32 arg0, func_800C0CA4_arg1 *arg1, u8 *arg2);
u8 *func_800C0D00(s32 arg0, s32 arg1, u8 *arg2);
u8 *func_800C1718(s32 arg0, s32 arg1, u8 *arg2);
void func_800C3278(s32 *arg0, MATRIX *arg1);
void func_800C3674(SVECTOR *arg0, s32 *arg1, u16 *arg2, s32 arg3);
void func_800C3714(POLY_FT3 *arg0, D_800E1D58_Struct_unkC *arg1, s32 *arg2, s32 arg3);
void func_800C3918(POLY_FT4 *arg0, D_800E1D58_Struct_unk10 *arg1, s32 *arg2, s32 arg3);
void func_800C3B74(SVECTOR *arg0, MATRIX *arg1);
void func_800C3CE4(MATRIX *arg0, MATRIX *arg1);

#define POLYGON_CODE_POLY_GT3 0x34
#define FUNC_800C2C00_ENTRY_TYPE_MASK 0xF0000000
#define FUNC_800C2C00_ENTRY_TYPE_D 0xD0000000
#define FUNC_800C2C00_ENTRY_VALUE_MASK 0x0FFFFFFF
#define FUNC_800C2C00_CLUT_STP 0x8000

#ifdef NON_MATCHING
void func_800BF80C(WorldBlock *p, s32 *ot, WorldPrimBank *pools) {
    WorldBlockPolygon *poly = p->polygons;
    WorldBlockPolygon *end = &p->polygons[p->polyCount];
    // The vertices and then the normals follow the polygon list.
    SVECTOR *normals = (SVECTOR *)end + p->vertCount;
    func_800BFBFC_scratch *staged = (func_800BFBFC_scratch *)getScratchAddr(0);
    func_800BFBFC_scratch *v0;
    func_800BFBFC_scratch *v1;
    func_800BFBFC_scratch *v2;
    POLY_GT3 *prim = pools->gt3.base;
    s32 limits[4];
    CVECTOR color;
    s32 winding;
    s32 depth;
    s32 textureFlags;
    s32 tpageClut;
    s32 level;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    u16 clut;
    u16 tpage;
    u16 offset;
    s32 i;

    for (i = 0; i < 4; i++) {
        limits[i] = (u16)D_800C53EC[i] * 2;
    }

    do {
        v0 = &staged[poly->vertices[0]];
        v1 = &staged[poly->vertices[1]];
        v2 = &staged[poly->vertices[2]];

        // Skip the polygon unless some vertex passed each of the two tests.
        if ((v0->half.unk6 | v1->half.unk6 | v2->half.unk6) <= FUNC_800BFBFC_SCRATCH_UNK6_FLAG_100) {
            continue;
        }

        gte_ldsxy3(v0->word.unk0, v1->word.unk0, v2->word.unk0);
        gte_nclip();
        gte_stopz(&winding);

        depth = v1->sv.vz;
        if (v0->sv.vz > depth) {
            depth = v0->sv.vz;
        }
        if (v2->sv.vz > depth) {
            depth = v2->sv.vz;
        }
        depth >>= 2;
        if (winding <= 0 || depth < 0) {
            continue;
        }

        textureFlags = poly->textureFlags;
        gte_ldv3(&normals[poly->normals[0]], &normals[poly->normals[1]], &normals[poly->normals[2]]);

        switch (textureFlags & (POLYGON_TEXTURE_UNK_01 | POLYGON_TEXTURE_UNK_02)) {
        case POLYGON_TEXTURE_UNK_01:
            color.r = 100;
            break;
        case POLYGON_TEXTURE_UNK_02:
            color.r = 90;
            break;
        case (POLYGON_TEXTURE_UNK_01 | POLYGON_TEXTURE_UNK_02):
            color.r = 80;
            break;
        default:
            color.r = 128;
            break;
        }
        color.g = color.r;
        color.b = color.r;
        color.cd = POLYGON_CODE_POLY_GT3;
        if (textureFlags & POLYGON_TEXTURE_UNK_10) {
            color.cd |= 2;
        }
        gte_ldrgb(&color);
        gte_ncct();

        tpageClut = poly->tpageClut;
        uv0 = poly->uv0;
        if (textureFlags & POLYGON_TEXTURE_UNK_20) {
            uv1 = poly->uv1;
            uv2 = poly->uv2;
            clut = D_800D2270[tpageClut].unk2;
            tpage = D_800D2270[tpageClut].unk0;
        } else if (textureFlags & POLYGON_TEXTURE_UNK_40) {
            uv1 = poly->uv1;
            uv2 = poly->uv2;
            if (depth <= limits[3]) {
                level = 3 - (depth < limits[0]) - (depth < limits[1]) - (depth < limits[2]);
                clut = getClut(768 + level * 64, 192 + tpageClut);
                tpage = getTPage(1, 0, 768, 256);
                uv0 |= 0x8000;
                uv1 |= 0x8000;
                uv2 |= 0x8000;
            } else {
                clut = getClut((tpageClut & 0x3F) * 16, 255);
                tpage = getTPage(0, 0, 768, 256);
            }
        } else {
            clut = getClut(tpageClut % 16 * 16, 224 + tpageClut / 16);
            tpage = getTPage(0, 0, tpageClut / 64 * 64, 256);
            offset = (tpageClut & POLYGON_TPAGE_CLUT_UNK_10) << 3 | (tpageClut & POLYGON_TPAGE_CLUT_UNK_20) << 10;
            uv0 = (uv0 & 0xFEFE) >> 1 | offset;
            // The original stores the first vertex before it reads the other two.
            prim->u0 = uv0;
            prim->v0 = uv0 >> 8;
            prim->clut = clut;
            uv1 = (poly->uv1 & 0xFEFE) >> 1 | offset;
            uv2 = (poly->uv2 & 0xFEFE) >> 1 | offset;
        }
        setUV3(prim, uv0, uv0 >> 8, uv1, uv1 >> 8, uv2, uv2 >> 8);
        prim->clut = clut;
        prim->tpage = tpage;
        prim->pad3 = 0;

        addPrim(&ot[depth >> 1], prim);
        gte_strgb3_gt3(prim);
        gte_stsxy3_gt3(prim);
        prim++;
    } while (++poly != end);

    pools->gt3.base = prim;
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BF80C);
#endif
#ifdef NON_MATCHING
void func_800BFBFC(s32 arg0) {
    func_800BFBFC_scratch *p;
    s32 sz[3];
    s32 i;
    s32 j;
    s32 remaining;
    u32 sxy;
    u16 flags;

    p = (func_800BFBFC_scratch *)getScratchAddr(0);
    i = 0;
    do {
        gte_ldv3c(p);
        gte_rtpt();
        if (i != 0) {
            for (j = -3; j < 0; j++) {
                sxy = p[j].word.unk0;
                flags = 0;
                if ((sxy & 0xFFFF) < 320) {
                    flags |= FUNC_800BFBFC_SCRATCH_UNK6_FLAG_1;
                }
                if ((sxy >> 16) < 240) {
                    flags |= FUNC_800BFBFC_SCRATCH_UNK6_FLAG_100;
                }
                p[j].half.unk6 = flags;
            }
        }
        gte_stsxy3(&p[0].word.unk0, &p[1].word.unk0, &p[2].word.unk0);
        gte_stsz3c(sz);
        p[0].word.unk4 = sz[0];
        p[1].word.unk4 = sz[1];
        p[2].word.unk4 = sz[2];
        p += 3;
        remaining = arg0 - i;
        i += 3;
    } while (remaining > 0);
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BFBFC);
#endif
void func_800BFCC0(s32 *arg0, MATRIX *arg1) {
    s32 i;

    for (i = 0; i < 32; i++) {
        D_800DD8F8[i] = D_800DDB00[i];
    }
    func_800C3278(arg0 + 1, arg1);
}
void func_800BFD10(s32 *arg0, MATRIX *arg1, LookupTarget **arg2, s32 arg3) {
    s32 i;
    s32 j;
    s32 offset;
    u16 ft3Index;
    u16 ft4Index;

    ft3Index = 0;
    ft4Index = 0;
    for (i = 0; i < (*arg2)->unk0.ptr->unk24; i++) {
        offset = 0;
        for (j = (*arg2)->unk0.ptr->unk1C[i].unk0; j < (*arg2)->unk0.ptr->unk1C[i].unk0 + (*arg2)->unk0.ptr->unk1C[i].unk2; j++) {
            SetRotMatrix(&(*arg2)->unk4[(*arg2)->unk0.ptr->unk20[j].unk4].unk14);
            SetTransMatrix(&(*arg2)->unk4[(*arg2)->unk0.ptr->unk20[j].unk4].unk14);
            func_800C3674(&(*arg2)->unk0.ptr->unk18[(*arg2)->unk0.ptr->unk20[j].unk0], &D_800DDB80[offset], &D_800E1E58[offset], (*arg2)->unk0.ptr->unk20[j].unk2);
            offset += (*arg2)->unk0.ptr->unk20[j].unk2;
        }
        func_800C3714((POLY_FT3 *)((POLY_G4 *)((*arg2)->unk54 + (*arg2)->unk0.ptr->unk30) + (*arg2)->unk0.ptr->unk34) + ft3Index, &(*arg2)->unk0.ptr->unkC[ft3Index], arg0 + 1, (*arg2)->unk0.ptr->unk1C[i].unk12);
        ft3Index += (*arg2)->unk0.ptr->unk1C[i].unk12;
        func_800C3918((POLY_FT4 *)((POLY_FT3 *)((POLY_G4 *)((*arg2)->unk54 + (*arg2)->unk0.ptr->unk30) + (*arg2)->unk0.ptr->unk34) + (*arg2)->unk0.ptr->unk38) + ft4Index, &(*arg2)->unk0.ptr->unk10[ft4Index], arg0 + 1, (*arg2)->unk0.ptr->unk1C[i].unk16);
        ft4Index += (*arg2)->unk0.ptr->unk1C[i].unk16;
    }
}
void func_800BFFEC(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        D_800E1D58[i] = NULL;
    }
    for (i = 0; i < 32; i++) {
        D_800DDB00[i] = NULL;
    }
    SetFarColor(0, 60, 120);
    SetFogFar(0x800, 0x200);
    SetFogNear(0x200, 0x200);
    SetColorMatrix(&D_800C5DB8);
    SetLightMatrix(&D_800C5DD8);
}
void func_800C0084(s32 arg0, SVECTOR *arg1, s32 arg2) {
    switch (arg2) {
    case 0:
        memcpy(&D_800DDB00[arg0]->unk10, arg1, sizeof(SVECTOR));
        D_800DDB00[arg0]->unk60 &= ~(LOOKUP_TARGET_UNK60_FLAG_8 | LOOKUP_TARGET_UNK60_FLAG_10);
        break;
    case 1:
        D_800DDB00[arg0]->unk10.vx += arg1->vx;
        D_800DDB00[arg0]->unk10.vy += arg1->vy;
        D_800DDB00[arg0]->unk10.vz += arg1->vz;
        D_800DDB00[arg0]->unk60 &= ~(LOOKUP_TARGET_UNK60_FLAG_8 | LOOKUP_TARGET_UNK60_FLAG_10);
        break;
    }
}
void func_800C0154(s32 arg0, SVECTOR *arg1, s32 arg2) {
    switch (arg2) {
    case 0:
        memcpy(&D_800DDB00[arg0]->unk18, arg1, sizeof(SVECTOR));
        D_800DDB00[arg0]->unk60 &= ~(LOOKUP_TARGET_UNK60_FLAG_8 | LOOKUP_TARGET_UNK60_FLAG_10);
        break;
    case 1:
        D_800DDB00[arg0]->unk18 += arg1->vx;
        D_800DDB00[arg0]->unk1A += arg1->vy;
        D_800DDB00[arg0]->unk1C += arg1->vz;
        D_800DDB00[arg0]->unk60 &= ~(LOOKUP_TARGET_UNK60_FLAG_8 | LOOKUP_TARGET_UNK60_FLAG_10);
        break;
    }
}
void func_800C0224(s32 arg0, VECTOR *arg1, s32 arg2) {
    LookupTarget *obj;

    switch (arg2) {
    case 0:
        obj = D_800DDB00[arg0];
        obj->unk20 = *arg1;
        break;
    case 1:
        D_800DDB00[arg0]->unk20.vx += arg1->vx;
        D_800DDB00[arg0]->unk20.vy += arg1->vy;
        D_800DDB00[arg0]->unk20.vz += arg1->vz;
        break;
    }
}
u8 *func_800C02D8(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 unusedBefore[24]; // never used, but the compiled code only matches the original with it
    func_800C02D8_record rec;
    u8 unusedAfter[72]; // never used, but the compiled code only matches the original with it
    func_800C0CA4_arg1 *header;
    func_800C02D8_record *recs;
    D_800E1D58_Struct **obj;
    u16 *src;
    u16 *data;
    u8 *ret;
    u32 packed;
    u16 value;
    u16 second;
    s32 slot;
    s32 sum;
    s32 words;
    s32 halves;
    s32 records;
    s32 prim;
    u16 count;
    u16 points;
    u16 triCount;
    u16 quadCount;
    s32 i;
    s32 j;
    s32 k;

    if (arg1 == FUNC_800C02D8_MODE_WEIGHTS) {
        slot = arg3;
        src = arg0;
        words = 0;
        halves = 0;
        for (i = 0; i < D_800E1D58[slot]->unk52; i++) {
            count = *src++;
            points = *src++;
            D_800E1D58[slot]->unk54[halves++] = count;
            D_800E1D58[slot]->unk54[halves++] = points + 1;
            for (j = 0; j < count; j++) {
                ((func_800C02D8_weight *)D_800E1D58[slot]->unk58)[words].half.lo = *src++;
                second = *src++;
                ((func_800C02D8_weight *)D_800E1D58[slot]->unk58)[words++].half.hi = -*src++;
                ((func_800C02D8_weight *)D_800E1D58[slot]->unk58)[words++].half.lo = second;
                for (k = 0; k < points; k++) {
                    FUNC_800C02D8_PACK(((func_800C02D8_weight *)D_800E1D58[slot]->unk58)[words], =, 0, value, src, 10, 0x3);
                    FUNC_800C02D8_PACK(((func_800C02D8_weight *)D_800E1D58[slot]->unk58)[words], |=, 1, value, src, 8, 0xC);
                    FUNC_800C02D8_PACK(((func_800C02D8_weight *)D_800E1D58[slot]->unk58)[words], |=, 2, value, src, 6, 0x30);
                    words++;
                }
            }
        }
        return (u8 *)&D_800E1D58[slot]->unk58[words];
    }
    if (arg1 == FUNC_800C02D8_MODE_MODEL) { // the original leaves the return value unset for any other mode
        header = arg0;
        slot = arg3;
        D_800E1D58[slot]->unk24 = header->unk10;
        D_800E1D58[slot]->unk28 = header->unk14;
        D_800E1D58[slot]->unk2C = header->unk0;
        D_800E1D58[slot]->unk30 = header->unk18;
        D_800E1D58[slot]->unk34 = header->unk1A;
        D_800E1D58[slot]->unk38 = header->unk1C;
        D_800E1D58[slot]->unk3C = header->unk1E;
        D_800C5DB0 = header->unk4;
        D_800C5DB4 = header->unk8;
        records = header->unkC;
        // The match needs the pointers below re-read through obj, not through D_800E1D58[slot].
        obj = &D_800E1D58[slot];
        (*obj)->unk0 = (LookupTargetUnk4 *)(*obj + 1);
        (*obj)->unk4 = (D_800E1D58_Struct_unk4 *)(&(*obj)->unk0[header->unk0] + 1);
        (*obj)->unk8 = (D_800E1D58_Struct_unk8 *)&(*obj)->unk4[(*obj)->unk30];
        (*obj)->unkC = (D_800E1D58_Struct_unkC *)&(*obj)->unk8[(*obj)->unk34];
        (*obj)->unk10 = (D_800E1D58_Struct_unk10 *)&(*obj)->unkC[(*obj)->unk38];
        (*obj)->unk14 = (SVECTOR *)&(*obj)->unk10[(*obj)->unk3C];
        (*obj)->unk18 = &(*obj)->unk14[header->unk8];
        (*obj)->unk1C = (D_800E1D58_Struct_unk1C *)&(*obj)->unk18[header->unk4];
        (*obj)->unk20 = (D_800E1D58_Struct_unk20 *)&(*obj)->unk1C[header->unk10];
        FastMemCpy((u8 *)&(*obj)->unk0[1], (u8 *)header + header->unk20, (*obj)->unk2C * sizeof(LookupTargetUnk4));
        FastMemCpy((u8 *)(*obj)->unk18, (u8 *)header + header->unk24, D_800C5DB0 * sizeof(SVECTOR));
        FastMemCpy((u8 *)(*obj)->unk14, (u8 *)header + header->unk28, header->unk8);
        FastMemCpy((u8 *)(*obj)->unk1C, (u8 *)header + header->unk30, (*obj)->unk24 * sizeof(D_800E1D58_Struct_unk1C));
        FastMemCpy((u8 *)(*obj)->unk20, (u8 *)header + header->unk34, (*obj)->unk28 * sizeof(D_800E1D58_Struct_unk20));
        packed = header->unk3C;
        (*obj)->unk5C = packed;
        (*obj)->unk5D = packed >> 8;
        (*obj)->unk5E = packed >> 16;
        data = header->unk38.halves;
        (*obj)->unk52 = *data++;
        (*obj)->unk54 = (u16 *)&(*obj)->unk20[header->unk14];
        (*obj)->unk58 = (u32 *)&(*obj)->unk54[(*obj)->unk52 * 2];
        func_800C02D8(data, FUNC_800C02D8_MODE_WEIGHTS, 0, slot);
        sum = 0;
        halves = 0;
        for (j = 0; j < D_800E1D58[slot]->unk52; j++) {
            sum += D_800E1D58[slot]->unk54[j * 2];
            halves += D_800E1D58[slot]->unk54[j * 2] * D_800E1D58[slot]->unk54[j * 2 + 1];
        }
        ret = (u8 *)&D_800E1D58[slot]->unk58[halves + sum];
        // Always true, but the original compares the address anyway.
        if (D_800DD980[1] != NULL) {
            D_800E1D58[slot]->unk44 = ret;
            ret += FUNC_800C02D8_UNK44_SIZE;
        }
        triCount = 0;
        quadCount = 0;
        recs = (func_800C02D8_record *)((u8 *)arg0 + header->unk2C);
        for (j = 0; j < records; j++) {
            rec = *recs++;
            switch (rec.unk0) {
            case FUNC_800C02D8_RECORD_TRI:
                prim = triCount;
                D_800E1D58[slot]->unkC[prim].unk0 = rec.unkC;
                D_800E1D58[slot]->unkC[prim].unk2 = rec.unkE;
                D_800E1D58[slot]->unkC[prim].unk4 = rec.unk10;
                D_800E1D58[slot]->unkC[prim].unk6 = rec.unk2C + D_800E1BD0[rec.unk36];
                D_800E1D58[slot]->unkC[prim].unk8 = rec.unk2E + D_800E1BD0[rec.unk36];
                D_800E1D58[slot]->unkC[prim].unkA = rec.unk30 + D_800E1BD0[rec.unk36];
                D_800E1D58[slot]->unkC[prim].unkC = D_800DD980[arg2][rec.unk36];
                D_800E1D58[slot]->unkC[prim].unkE = D_800E1BD8[arg2][rec.unk36];
                D_800E1D58[slot]->unkC[prim].unk10.r = FUNC_800C02D8_GREY;
                D_800E1D58[slot]->unkC[prim].unk10.g = FUNC_800C02D8_GREY;
                D_800E1D58[slot]->unkC[prim].unk10.b = FUNC_800C02D8_GREY;
                D_800E1D58[slot]->unkC[prim].unk10.cd = rec.unk1D;
                triCount++;
                D_800E1D58[slot]->unkC[prim].unk14 = rec.unk8;
                break;
            case FUNC_800C02D8_RECORD_QUAD:
                prim = quadCount;
                D_800E1D58[slot]->unk10[prim].unk0 = rec.unkC;
                D_800E1D58[slot]->unk10[prim].unk2 = rec.unkE;
                D_800E1D58[slot]->unk10[prim].unk4 = rec.unk10;
                D_800E1D58[slot]->unk10[prim].unk6 = rec.unk12;
                D_800E1D58[slot]->unk10[prim].unk8 = rec.unk2C + D_800E1BD0[rec.unk36];
                D_800E1D58[slot]->unk10[prim].unkA = rec.unk2E + D_800E1BD0[rec.unk36];
                D_800E1D58[slot]->unk10[prim].unkC = rec.unk30 + D_800E1BD0[rec.unk36];
                D_800E1D58[slot]->unk10[prim].unkE = rec.unk32 + D_800E1BD0[rec.unk36];
                D_800E1D58[slot]->unk10[prim].unk10 = D_800DD980[arg2][rec.unk36];
                D_800E1D58[slot]->unk10[prim].unk12 = D_800E1BD8[arg2][rec.unk36];
                D_800E1D58[slot]->unk10[prim].unk14.r = FUNC_800C02D8_GREY;
                D_800E1D58[slot]->unk10[prim].unk14.g = FUNC_800C02D8_GREY;
                D_800E1D58[slot]->unk10[prim].unk14.b = FUNC_800C02D8_GREY;
                D_800E1D58[slot]->unk10[prim].unk14.cd = rec.unk1D;
                quadCount++;
                D_800E1D58[slot]->unk10[prim].unk18 = rec.unk8;
            }
        }
    }
    /**
     * ret is unset when arg1 is neither mode, as in the original (docs/port-requests.md R14). Its
     * only caller, func_800C0CA4, passes FUNC_800C02D8_MODE_MODEL, which calls it again only with
     * FUNC_800C02D8_MODE_WEIGHTS.
     */
    return ret;
}
u8 *func_800C0CA4(s32 arg0, func_800C0CA4_arg1 *arg1, u8 *arg2) {
    D_800E1D58_Struct *obj;

    if (D_800E1D58[arg0] != NULL) {
        return NULL;
    }
    obj = (D_800E1D58_Struct *)arg2;
    D_800E1D58[arg0] = obj;
    obj->unk44 = NULL;
    return func_800C02D8(arg1, 0x11, arg0, arg0);
}
u8 *func_800C0D00(s32 arg0, s32 arg1, u8 *arg2) {
    s32 i;
    s32 j;
    s32 misalign;
    u16 *primCursor;
    POLY_G3 *g3;
    POLY_G4 *g4;
    POLY_FT3 *ft3;
    POLY_FT4 *ft4;
    LookupTarget *obj;

    if (D_800DDB00[arg0] != NULL) {
        return NULL;
    }
    obj = (LookupTarget *)arg2;
    D_800DDB00[arg0] = obj;
    obj->unk0.ptr = D_800E1D58[arg1];
    D_800DDB00[arg0]->unk60 = 0;
    D_800DDB00[arg0]->unk72 = 0;
    D_800DDB00[arg0]->unk61 = 0xFF;
    D_800DDB00[arg0]->unk62 = 0;
    D_800DDB00[arg0]->unk70 = 0;
    D_800DDB00[arg0]->unk71 = 0;
    D_800DDB00[arg0]->unk78 = -1;
    D_800DDB00[arg0]->unk7C = 0xFFFF;
    D_800DDB00[arg0]->unk4 = (LookupTargetUnk4 *)(D_800DDB00[arg0] + 1);
    FastMemCpy((u8 *)D_800DDB00[arg0]->unk4, (u8 *)D_800DDB00[arg0]->unk0.ptr->unk0, D_800DDB00[arg0]->unk0.ptr->unk2C * sizeof(LookupTargetUnk4) + sizeof(LookupTargetUnk4));
    D_800DDB00[arg0]->unk64 = D_800E1D58[arg1]->unk52;
    D_800DDB00[arg0]->unk68 = D_800E1D58[arg1]->unk54;
    D_800DDB00[arg0]->unk8 = D_800E1D58[arg1]->unk58;
    D_800DDB00[arg0]->unk4->unkC.vx = 0;
    D_800DDB00[arg0]->unk4->unkC.vy = 0;
    D_800DDB00[arg0]->unk4->unkC.vz = 0x400;
    D_800DDB00[arg0]->unk4->unk4 = 0;
    D_800DDB00[arg0]->unk4->unk6 = 0;
    D_800DDB00[arg0]->unk4->unk8 = 0;
    primCursor = (u16 *)&D_800DDB00[arg0]->unk4[D_800DDB00[arg0]->unk0.ptr->unk2C + 2];
    D_800DDB00[arg0]->unk80 = primCursor;
    for (j = 0; j < D_800E1D58[arg1]->unk30 + D_800E1D58[arg1]->unk34 + D_800E1D58[arg1]->unk38 + D_800E1D58[arg1]->unk3C; j++) {
        D_800DDB00[arg0]->unk80[0] = 0;
    }
    primCursor += D_800E1D58[arg1]->unk30 + D_800E1D58[arg1]->unk34 + D_800E1D58[arg1]->unk38 + D_800E1D58[arg1]->unk3C;
    // The alignment test reads the address as an integer, which relies on 32-bit pointers.
    misalign = (u32)primCursor & 3;
    if (misalign != 0) {
        primCursor = (u16 *)((u8 *)primCursor + (4 - misalign));
    }
    D_800DDB00[arg0]->unk0C = D_800DDB00[arg0]->unk68[0] << 4;
    D_800DDB00[arg0]->unkE = D_800DDB00[arg0]->unk68[1];
    D_800DDB00[arg0]->unk6C = D_800DDB00[arg0]->unk8;
    ft4 = (POLY_FT4 *)primCursor;
    D_800DDB00[arg0]->unk54 = (POLY_G3 *)ft4;
    for (i = 0; i < 2; i++) {
        D_800DDB00[arg0]->unk58[i] = (POLY_G3 *)ft4;
        g3 = (POLY_G3 *)ft4;
        for (j = 0; j < D_800E1D58[arg1]->unk30; j++) {
            func_8004D684(g3);
            g3->r0 = D_800E1D58[arg1]->unk4[j].unkC.r;
            g3->g0 = D_800E1D58[arg1]->unk4[j].unkC.g;
            g3->b0 = D_800E1D58[arg1]->unk4[j].unkC.b;
            g3->r1 = D_800E1D58[arg1]->unk4[j].unk10.r;
            g3->g1 = D_800E1D58[arg1]->unk4[j].unk10.g;
            g3->b1 = D_800E1D58[arg1]->unk4[j].unk10.b;
            g3->r2 = D_800E1D58[arg1]->unk4[j].unk14.r;
            g3->g2 = D_800E1D58[arg1]->unk4[j].unk14.g;
            g3->b2 = D_800E1D58[arg1]->unk4[j].unk14.b;
            g3++;
        }
        g4 = (POLY_G4 *)g3;
        for (j = 0; j < D_800E1D58[arg1]->unk34; j++) {
            func_8004D6C4(g4);
            g4->r0 = D_800E1D58[arg1]->unk8[j].unk10.r;
            g4->g0 = D_800E1D58[arg1]->unk8[j].unk10.g;
            g4->b0 = D_800E1D58[arg1]->unk8[j].unk10.b;
            g4->r1 = D_800E1D58[arg1]->unk8[j].unk14.r;
            g4->g1 = D_800E1D58[arg1]->unk8[j].unk14.g;
            g4->b1 = D_800E1D58[arg1]->unk8[j].unk14.b;
            g4->r2 = D_800E1D58[arg1]->unk8[j].unk18.r;
            g4->g2 = D_800E1D58[arg1]->unk8[j].unk18.g;
            g4->b2 = D_800E1D58[arg1]->unk8[j].unk18.b;
            g4->r3 = D_800E1D58[arg1]->unk8[j].unk1C.r;
            g4->g3 = D_800E1D58[arg1]->unk8[j].unk1C.g;
            g4->b3 = D_800E1D58[arg1]->unk8[j].unk1C.b;
            g4++;
        }
        ft3 = (POLY_FT3 *)g4;
        for (j = 0; j < D_800E1D58[arg1]->unk38; j++) {
            func_8004D664(ft3);
            ft3->r0 = D_800E1D58[arg1]->unkC[j].unk10.r;
            ft3->g0 = D_800E1D58[arg1]->unkC[j].unk10.g;
            ft3->b0 = D_800E1D58[arg1]->unkC[j].unk10.b;
            ft3->pad1 = D_800E1D58[arg1]->unkC[j].unk10.cd;
            ft3->tpage = D_800E1D58[arg1]->unkC[j].unkE;
            ft3->clut = D_800E1D58[arg1]->unkC[j].unkC;
            *(u16 *)&ft3->u0 = D_800E1D58[arg1]->unkC[j].unk6;
            *(u16 *)&ft3->u1 = D_800E1D58[arg1]->unkC[j].unk8;
            *(u16 *)&ft3->u2 = D_800E1D58[arg1]->unkC[j].unkA;
            ft3++;
        }
        ft4 = (POLY_FT4 *)ft3;
        for (j = 0; j < D_800E1D58[arg1]->unk3C; j++) {
            func_8004D6A4(ft4);
            ft4->r0 = D_800E1D58[arg1]->unk10[j].unk14.r;
            ft4->g0 = D_800E1D58[arg1]->unk10[j].unk14.g;
            ft4->b0 = D_800E1D58[arg1]->unk10[j].unk14.b;
            ft4->pad1 = D_800E1D58[arg1]->unk10[j].unk14.cd;
            ft4->tpage = D_800E1D58[arg1]->unk10[j].unk12;
            ft4->clut = D_800E1D58[arg1]->unk10[j].unk10;
            *(u16 *)&ft4->u0 = D_800E1D58[arg1]->unk10[j].unk8;
            *(u16 *)&ft4->u1 = D_800E1D58[arg1]->unk10[j].unkA;
            *(u16 *)&ft4->u2 = D_800E1D58[arg1]->unk10[j].unkC;
            *(u16 *)&ft4->u3 = D_800E1D58[arg1]->unk10[j].unkE;
            ft4++;
        }
    }
    D_800DDB00[arg0]->unk10.vx = 0;
    D_800DDB00[arg0]->unk10.vy = 400;
    D_800DDB00[arg0]->unk10.vz = 0;
    D_800DDB00[arg0]->unk18 = 0;
    D_800DDB00[arg0]->unk1A = 0;
    D_800DDB00[arg0]->unk1C = 0;
    D_800DDB00[arg0]->unk20.vx = 0x1000;
    D_800DDB00[arg0]->unk20.vy = 0x1000;
    D_800DDB00[arg0]->unk20.vz = 0x1000;
    D_800DDB00[arg0]->unk50 = 0;
    D_800DDB00[arg0]->field52 = 0;
    return (u8 *)ft4;
}
u8 *func_800C1718(s32 arg0, s32 arg1, u8 *arg2) {
    LookupTarget *obj;

    if (D_800DDB00[arg0] != NULL) {
        return NULL;
    }
    obj = (LookupTarget *)arg2;
    D_800DDB00[arg0] = obj;
    obj->unk0.word = arg1;
    D_800DDB00[arg0]->unk60 = 0;
    D_800DDB00[arg0]->unk10.vx = 0;
    D_800DDB00[arg0]->unk10.vy = 400;
    D_800DDB00[arg0]->unk10.vz = 0;
    D_800DDB00[arg0]->unk18 = 0;
    D_800DDB00[arg0]->unk1A = 0;
    D_800DDB00[arg0]->unk1C = 0;
    D_800DDB00[arg0]->unk20.vx = 0x1000;
    D_800DDB00[arg0]->unk20.vy = 0x1000;
    D_800DDB00[arg0]->unk20.vz = 0x1000;
    D_800DDB00[arg0]->unk50 = 0;
    D_800DDB00[arg0]->field52 = 0;
    D_800DDB00[arg0]->unk60 = 0;
    return arg2 + sizeof(LookupTarget);
}
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C17E4);
u8 *func_800C22B0(s32 arg0, u32 arg1) {
    LookupTarget *obj;
    u8 *ret;

    switch (arg1) {
    case 0x1C:
        obj = D_800DDB00[arg0];
        ret = (u8 *)&obj->unk4[obj->unk70 + 1].unkC;
        break;
    case 0x1D:
        obj = D_800DDB00[arg0];
        ret = (u8 *)&obj->unk4[obj->unk71 + 1].unkC;
        break;
    case 0x1E:
        obj = D_800DDB00[arg0];
        ret = (u8 *)obj->unk4[obj->unk71 + 1].unk14.t;
        break;
    case 0x1F:
        ret = (u8 *)&D_800DDB00[arg0]->unk30;
        break;
    }
    return ret;
}
// arg3 is never read, but callers pass it, so the original took four arguments.
void func_800C239C(s32 arg0, s32 arg1, void *arg2, s32 arg3) {
    s32 i;
    s32 j;
    POLY_G3 *g3;
    POLY_G4 *g4;
    POLY_FT3 *ft3;
    POLY_FT4 *ft4;
    CVECTOR color;

    if (D_800DDB00[arg0]->unk0.word == -1) {
        return;
    }
    switch (arg1) {
    // Cases 19 and 28 do the same thing, but merging them breaks the match.
    case 19:
        D_800DDB00[arg0]->unk60 |= LOOKUP_TARGET_UNK60_FLAG_2;
        D_800DDB00[arg0]->unk4[D_800DDB00[arg0]->unk70 + 1].unkC = *(SVECTOR *)arg2;
        break;
    case 28:
        D_800DDB00[arg0]->unk60 |= LOOKUP_TARGET_UNK60_FLAG_2;
        D_800DDB00[arg0]->unk4[D_800DDB00[arg0]->unk70 + 1].unkC = *(SVECTOR *)arg2;
        break;
    case 20:
    case 29:
        D_800DDB00[arg0]->unk60 |= LOOKUP_TARGET_UNK60_FLAG_4;
        D_800DDB00[arg0]->unk4[D_800DDB00[arg0]->unk71 + 1].unkC = *(SVECTOR *)arg2;
        break;
    case 25:
        D_800DDB00[arg0]->unk60 |= LOOKUP_TARGET_UNK60_FLAG_2;
        D_800DDB00[arg0]->unk4[D_800DDB00[arg0]->unk70 + 1].unkC.vx += ((SVECTOR *)arg2)->vx;
        D_800DDB00[arg0]->unk4[D_800DDB00[arg0]->unk70 + 1].unkC.vy += ((SVECTOR *)arg2)->vy;
        D_800DDB00[arg0]->unk4[D_800DDB00[arg0]->unk70 + 1].unkC.vz += ((SVECTOR *)arg2)->vz;
        break;
    case 26:
        D_800DDB00[arg0]->unk60 |= LOOKUP_TARGET_UNK60_FLAG_4;
        D_800DDB00[arg0]->unk4[D_800DDB00[arg0]->unk71 + 1].unkC.vx = ((SVECTOR *)arg2)->vx;
        D_800DDB00[arg0]->unk4[D_800DDB00[arg0]->unk71 + 1].unkC.vy = ((SVECTOR *)arg2)->vy;
        D_800DDB00[arg0]->unk4[D_800DDB00[arg0]->unk71 + 1].unkC.vz = ((SVECTOR *)arg2)->vz;
        break;
    case 21:
        D_800DDB00[arg0]->unk60 &= ~LOOKUP_TARGET_UNK60_FLAG_2;
        break;
    case 22:
        D_800DDB00[arg0]->unk60 &= ~LOOKUP_TARGET_UNK60_FLAG_4;
        break;
    case 15:
        // The number arrives in the pointer argument, which relies on 32-bit pointers.
        for (i = 0; i < 2; i++) {
            g3 = D_800DDB00[arg0]->unk58[i];
            for (j = 0; j < D_800DDB00[arg0]->unk0.ptr->unk30; j++) {
                SetSemiTrans(g3, (s32)arg2);
                g3++;
            }
            g4 = (POLY_G4 *)g3;
            for (j = 0; j < D_800DDB00[arg0]->unk0.ptr->unk34; j++) {
                SetSemiTrans(g4, (s32)arg2);
                g4++;
            }
            ft3 = (POLY_FT3 *)g4;
            for (j = 0; j < D_800DDB00[arg0]->unk0.ptr->unk38; j++) {
                SetSemiTrans(ft3, (s32)arg2);
                ft3++;
            }
            ft4 = (POLY_FT4 *)ft3;
            for (j = 0; j < D_800DDB00[arg0]->unk0.ptr->unk3C; j++) {
                SetSemiTrans(ft4, (s32)arg2);
                ft4++;
            }
        }
        break;
    case 16:
        color.r = ((CVECTOR *)arg2)->r;
        color.g = ((CVECTOR *)arg2)->g;
        color.b = ((CVECTOR *)arg2)->b;
        for (i = 0; i < 2; i++) {
            g3 = D_800DDB00[arg0]->unk58[i];
            for (j = 0; j < D_800DDB00[arg0]->unk0.ptr->unk30; j++) {
                g3->r0 = color.r;
                g3->g0 = color.g;
                g3->b0 = color.b;
                g3->r1 = color.r;
                g3->g1 = color.g;
                g3->b1 = color.b;
                g3->r2 = color.r;
                g3->g2 = color.g;
                g3->b2 = color.b;
                g3++;
            }
            g4 = (POLY_G4 *)g3;
            for (j = 0; j < D_800DDB00[arg0]->unk0.ptr->unk34; j++) {
                g4->r0 = color.r;
                g4->g0 = color.g;
                g4->b0 = color.b;
                g4->r1 = color.r;
                g4->g1 = color.g;
                g4->b1 = color.b;
                g4->r2 = color.r;
                g4->g2 = color.g;
                g4->b2 = color.b;
                g4++;
            }
            ft3 = (POLY_FT3 *)g4;
            for (j = 0; j < D_800DDB00[arg0]->unk0.ptr->unk38; j++) {
                ft3->r0 = color.r;
                ft3->g0 = color.g;
                ft3->b0 = color.b;
                ft3++;
            }
            ft4 = (POLY_FT4 *)ft3;
            for (j = 0; j < D_800DDB00[arg0]->unk0.ptr->unk3C; j++) {
                ft4->r0 = color.r;
                ft4->g0 = color.g;
                ft4->b0 = color.b;
                ft4++;
            }
        }
        break;
    }
}
// arg3 is never read, but callers pass it, so the original took four arguments.
void func_800C2B04(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    LookupTarget *obj;
    s32 i;
    s32 j;
    s32 sum;
    s32 prodSum;

    obj = D_800DDB00[arg0];
    if (obj->unk0.word == -1 || arg1 != FUNC_800C2B04_ARG1_D) {
        return;
    }
    // A second counter that steps by 2 is needed for the match, plain i * 2 indexing doesn't match.
    j = 2;
    prodSum = 0;
    sum = 0;
    for (i = 0; i < arg2; j += 2, i++) {
        sum += obj->unk68[j - 2];
        prodSum += obj->unk68[j - 2] * obj->unk68[j - 1];
    }
    // Each store re-reads D_800DDB00[arg0]; writing through obj doesn't match.
    D_800DDB00[arg0]->unk0C = D_800DDB00[arg0]->unk68[j - 2] << 4;
    D_800DDB00[arg0]->unkE = D_800DDB00[arg0]->unk68[j - 1];
    D_800DDB00[arg0]->unk8 = &D_800DDB00[arg0]->unk6C[prodSum + sum];
    D_800DDB00[arg0]->unk50 = 0;
}
u8 *func_800C2C00(s8 *arg0, u8 *arg1, s32 *arg2, D_800D2130_Struct *arg3, D_800D2290_Struct *arg4, U64 *arg5, s32 arg6,
                  U64 *arg7) {
    s32 slot;
    func_800C2C00_tim tim;
    func_800C0CA4_arg1 *obj;
    RECT rect;
    s32 i;
    s32 j;
    s32 k;
    s32 size;
    s8 *kind;
    s32 *entry;
    s32 *subEntry;
    s32 *sub;
    u16 *clut;
    u32 pos;
    u16 tpageIndex;
    u16 clutIndex;
    u8 *pool;

    pool = arg1;
    tpageIndex = 0;
    clutIndex = 0;
    for (i = 0; i < D_800E1B90_COUNT; i++) {
        D_800E1B90[i] = D_800E1B90_NONE;
    }
    cdReadAsyncSync(arg5->a, arg5->b, arg2, NULL);
    size = arg2[0];
    sub = (s32 *)((u8 *)arg2 + size);
    kind = arg0;
    for (slot = 0; slot < D_800DD668; slot++, kind++) {
        entry = (s32 *)((u8 *)arg2 + size);
        entry -= 2;
        for (i = 0; i < *kind; i++) {
            while (*entry > 0) {
                entry--;
            }
            entry -= 2;
        }
        if (D_800E1B90[*kind] != D_800E1B90_NONE) {
            continue;
        }
        D_800E1B90[*kind] = slot;
        if ((*entry & FUNC_800C2C00_ENTRY_TYPE_MASK) == FUNC_800C2C00_ENTRY_TYPE_D) {
            cdReadAsyncSync(arg7[*entry & FUNC_800C2C00_ENTRY_VALUE_MASK].a, arg7[*entry & FUNC_800C2C00_ENTRY_VALUE_MASK].b, sub, NULL);
            subEntry = (s32 *)((u8 *)sub + sub[0]);
            subEntry -= 2;
            for (j = 0; *subEntry > 0; subEntry--, j++) {
                D_800DD980[*kind][j] = 0;
                if (*subEntry > 0) { // The match needs this second test.
                    OpenTIM((u32 *)((u8 *)sub + (*subEntry & FUNC_800C2C00_ENTRY_VALUE_MASK)));
                    ReadTIM(&tim);
                    pos = arg4[tpageIndex].word;
                    D_800E1BD8[*kind][j] = LoadTPage(tim.paddr, tim.mode & 7, 0, pos & 0xFFFF, pos >> 16,
                                                     tim.prect->w << (2 - (tim.mode & 3)), tim.prect->h);
                    clut = (u16 *)tim.caddr;
                    for (k = 0; k < tim.crect->w; k++, clut++) {
                        if (*clut != 0) {
                            *clut |= FUNC_800C2C00_CLUT_STP;
                        }
                    }
                    D_800DD980[*kind][j] = LoadClut(tim.caddr, arg3[clutIndex].word & 0xFFFF, arg3[clutIndex].word >> 16);
                    clutIndex++;
                    D_800E1BD0[j] = ((arg4[tpageIndex].word & 0x3F) << (2 - (tim.mode & 3))) | ((arg4[tpageIndex].word >> 8) & 0xFF00);
                    tpageIndex++;
                    while (DrawSync(1) != 0) {
                    }
                }
            }
            subEntry--;
            ((func_800C0CA4_arg1 *)((u8 *)sub + *subEntry))->unk38.ptr = (u8 *)arg2 + entry[-1];
            pool = func_800C0CA4(*kind, (func_800C0CA4_arg1 *)((u8 *)sub + *subEntry), pool);
        } else {
            for (j = 0; *entry > 0; entry--, j++) {
                D_800DD980[*kind][j] = 0;
                if (*entry > 0) { // The match needs this second test.
                    OpenTIM((u32 *)((u8 *)arg2 + (*entry & FUNC_800C2C00_ENTRY_VALUE_MASK)));
                    ReadTIM(&tim);
                    pos = arg4[tpageIndex].word;
                    D_800E1BD8[*kind][j] = LoadTPage(tim.paddr, tim.mode & 7, 0, pos & 0xFFFF, pos >> 16,
                                                     tim.prect->w << (2 - (tim.mode & 3)), tim.prect->h);
                    clut = (u16 *)tim.caddr;
                    for (k = 0; k < tim.crect->w; k++, clut++) {
                        if (*clut != 0) {
                            *clut |= FUNC_800C2C00_CLUT_STP;
                        }
                    }
                    D_800DD980[*kind][j] = GetClut(arg3[clutIndex].word & 0xFFFF, arg3[clutIndex].word >> 16);
                    rect.x = arg3[clutIndex].half.unk0;
                    rect.y = arg3[clutIndex].half.unk2;
                    clutIndex++;
                    rect.h = tim.crect->h;
                    rect.w = tim.crect->w;
                    LoadImage(&rect, tim.caddr);
                    D_800E1BD0[j] = ((arg4[tpageIndex].word & 0x3F) << (2 - (tim.mode & 3))) | ((arg4[tpageIndex].word >> 8) & 0xFF00);
                    tpageIndex++;
                    while (DrawSync(1) != 0) {
                    }
                }
            }
            entry--;
            obj = (func_800C0CA4_arg1 *)((u8 *)arg2 + *entry);
            // The match needs the address added as an integer, which relies on 32-bit pointers.
            obj->unk38.offset = obj->unk38.offset + (s32)arg2 + *entry;
            pool = func_800C0CA4(*kind, (func_800C0CA4_arg1 *)((u8 *)arg2 + *entry), pool);
        }
    }
    kind = arg0;
    for (i = 0; i < D_800DD668; i++, kind++) {
        if (*kind < 0) {
            pool = func_800C1718(i, *kind, pool);
        } else {
            pool = func_800C0D00(i, *kind, pool);
        }
    }
    return pool;
}
#ifdef NON_MATCHING
void func_800C3278(s32 *arg0, MATRIX *arg1) {
    LookupTarget *obj;
    LookupTargetUnk4 *bones;
    LookupTargetUnk4 *bone;
    LookupTargetUnk4 *parent;
    POLY_G3 *prims;
    u8 *data;
    s32 x;
    s32 y;
    s32 z;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < 32; i++) {
        obj = D_800DD8F8[i];
        if (obj == NULL || obj->unk0.word == -1 || (obj->unk60 & LOOKUP_TARGET_UNK60_FLAG_1)) {
            continue;
        }
        prims = obj->unk58[0];
        if (prims == obj->unk54) {
            prims = obj->unk58[1];
        }
        obj->unk54 = prims;

        bone = obj->unk4;
        data = (u8 *)obj->unk8 + (obj->field52 >> 4) * (obj->unkE * 4 + 4);
        x = ((s16 *)data)[0];
        y = ((s16 *)data)[1];
        z = ((s16 *)data)[2] + obj->unk62;
        bone->unk4 = x;
        bone->unk6 = y;
        bone->unk8 = z;
        data += 8;
        bone++;
        for (j = 0; j < obj->unkE; j++) {
            if (!(j == obj->unk70 && (obj->unk60 & LOOKUP_TARGET_UNK60_FLAG_2)) && !(j == obj->unk71 && (obj->unk60 & LOOKUP_TARGET_UNK60_FLAG_4))) {
                // Three angles of 12 bits in 4 bytes. The last byte holds the top two bits of each.
                x = (data[0] << 2) | ((data[3] & 0x3) << 10);
                y = (data[1] << 2) | ((data[3] & 0xC) << 8);
                z = (data[2] << 2) | ((data[3] & 0x30) << 6);
                bone->unkC.vx = x;
                bone->unkC.vy = y;
                bone->unkC.vz = z;
            }
            data += 4;
            bone++;
        }

        gte_SetRotMatrix(arg1);
        gte_SetTransMatrix(arg1);
        gte_ldv0(&obj->unk10);
        gte_rtps();
        gte_stlvnl(obj->unk30.t);
        func_800C3B74((SVECTOR *)&obj->unk18, &obj->unk30);
        func_800C3CE4(arg1, &obj->unk30);

        gte_SetRotMatrix(&obj->unk30);
        gte_SetTransMatrix(&obj->unk30);
        bones = obj->unk4;
        gte_ldv0(&bones[0].unk4);
        gte_rt();
        gte_stlvnl(bones[0].unk14.t);
        bones[0].unk4 = 0;
        bones[0].unk6 = 0;
        bones[0].unk8 = 0;
        bones[0].unkA = 0;
        func_800C3B74(&bones[0].unkC, &bones[0].unk14);
        func_800C3CE4(&obj->unk30, &bones[0].unk14);

        // The original checks both counts below only after the first pass.
        j = 1;
        do {
            bone = &bones[j];
            parent = &bones[bone->unk0];
            gte_SetRotMatrix(&parent->unk14);
            gte_SetTransMatrix(&parent->unk14);
            gte_ldv0(&parent->unk4);
            gte_rtps();
            gte_stlvnl(bone->unk14.t);
            func_800C3B74(&bone->unkC, &bone->unk14);
            func_800C3CE4(&parent->unk14, &bone->unk14);
            j++;
        } while (j != obj->unkE);

        count = obj->unk0.ptr->unk24;
        D_800E3E5E = obj->unk61;
        j = 0;
        do {
            func_800BFD10(arg0, arg1, &D_800DD8F8[i], j);
            j++;
        } while (j != count);
    }
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3278);
#endif
#ifdef NON_MATCHING
void func_800C3674(SVECTOR *arg0, s32 *arg1, u16 *arg2, s32 arg3) {
    s32 depths[3];
    s32 i;

    for (i = 0; i < arg3; i += 3) {
        gte_ldv3c(&arg0[i]);
        gte_rtpt();
        gte_stsxy3c(&arg1[i]);
        gte_stsz3c(depths);
        arg2[i] = depths[0];
        arg2[i + 1] = depths[1];
        arg2[i + 2] = depths[2];
    }
    // The original starts on the next vertex before it checks the count.
    gte_func_800C3674(*(s32 *)&arg0[i]);
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3674);
#endif
#ifdef NON_MATCHING
void func_800C3714(POLY_FT3 *arg0, D_800E1D58_Struct_unkC *arg1, s32 *arg2, s32 arg3) {
    D_800E1D58_Struct_unkC poly;
    D_800E1D58_Struct_unkC next;
    s32 winding;
    s32 depth;
    s32 diff;
    s32 i;

    // The original loads each polygon's points before it checks the count, so it also reads the one after the last.
    next = arg1[0];
    gte_ldsxy3(D_800DDB80[next.unk0], D_800DDB80[next.unk2], D_800DDB80[next.unk4]);
    for (i = 0; i < arg3; i++, arg0++) {
        poly = next;
        next = arg1[i + 1];
        gte_nclip();
        gte_stopz(&winding);
        if (winding <= 0) {
            gte_ldsxy3(D_800DDB80[next.unk0], D_800DDB80[next.unk2], D_800DDB80[next.unk4]);
            continue;
        }
        gte_ldsz3(D_800E1E58[poly.unk0], D_800E1E58[poly.unk2], D_800E1E58[poly.unk4]);
        gte_avsz3();
        gte_stotz(&depth);
        gte_ldsxy3(D_800DDB80[next.unk0], D_800DDB80[next.unk2], D_800DDB80[next.unk4]);
        *(s32 *)&arg0->x0 = D_800DDB80[poly.unk0];
        *(s32 *)&arg0->x1 = D_800DDB80[poly.unk2];
        *(s32 *)&arg0->x2 = D_800DDB80[poly.unk4];
        diff = (s16)arg0->pad1 - 0x7F;
        if (diff > 0) {
            depth -= (diff * (D_800E3E5E & 0xF)) >> 4;
        } else if (diff < 0) {
            depth -= (diff * (D_800E3E5E >> 4)) >> 4;
        }
        depth >>= 1;
        if (depth > 0 && depth < 0xFFA) {
            addPrim(&arg2[depth], arg0);
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3714);
#endif
#ifdef NON_MATCHING
void func_800C3918(POLY_FT4 *arg0, D_800E1D58_Struct_unk10 *arg1, s32 *arg2, s32 arg3) {
    D_800E1D58_Struct_unk10 poly;
    D_800E1D58_Struct_unk10 next;
    s32 winding0;
    s32 winding1;
    s32 depth;
    s32 diff;
    s32 i;

    // As in func_800C3714, the points are loaded one polygon ahead.
    next = arg1[0];
    gte_ldsxy3(D_800DDB80[next.unk0], D_800DDB80[next.unk2], D_800DDB80[next.unk4]);
    for (i = 0; i < arg3; i++, arg0++) {
        poly = next;
        next = arg1[i + 1];
        gte_nclip();
        gte_stopz(&winding0);
        gte_ldsxy3(D_800DDB80[poly.unk2], D_800DDB80[poly.unk6], D_800DDB80[poly.unk4]);
        gte_nclip();
        gte_stopz(&winding1);
        if (winding0 < 0 && winding1 < 0) {
            gte_ldsxy3(D_800DDB80[next.unk0], D_800DDB80[next.unk2], D_800DDB80[next.unk4]);
            continue;
        }
        *(s32 *)&arg0->x0 = D_800DDB80[poly.unk0];
        *(s32 *)&arg0->x1 = D_800DDB80[poly.unk2];
        *(s32 *)&arg0->x2 = D_800DDB80[poly.unk4];
        *(s32 *)&arg0->x3 = D_800DDB80[poly.unk6];
        gte_ldsz4(D_800E1E58[poly.unk0], D_800E1E58[poly.unk2], D_800E1E58[poly.unk4], D_800E1E58[poly.unk6]);
        gte_avsz4();
        gte_stotz(&depth);
        gte_ldsxy3(D_800DDB80[next.unk0], D_800DDB80[next.unk2], D_800DDB80[next.unk4]);
        diff = (s16)arg0->pad1 - 0x7F;
        if (diff > 0) {
            depth -= (diff * (D_800E3E5E & 0xF)) >> 4;
        } else if (diff < 0) {
            depth -= (diff * (D_800E3E5E >> 4)) >> 4;
        }
        depth >>= 1;
        if (depth > 0 && depth < 0xFFA) {
            addPrim(&arg2[depth], arg0);
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3918);
#endif
#ifdef NON_MATCHING
void func_800C3B74(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX *rotation;
    MATRIX *product;
    s32 sine;
    s32 cosine;

    rotation = (MATRIX *)getScratchAddr(0);
    product = (MATRIX *)getScratchAddr(5);

    sine = D_800C5DF8[arg0->vx & 0xFFF];
    cosine = D_800C65F8[arg0->vx & 0xFFF];
    rotation->m[0][0] = 0x1000;
    rotation->m[0][1] = 0;
    rotation->m[0][2] = 0;
    rotation->m[1][0] = 0;
    rotation->m[1][1] = cosine;
    rotation->m[1][2] = -sine;
    rotation->m[2][0] = 0;
    rotation->m[2][1] = sine;
    rotation->m[2][2] = cosine;

    sine = D_800C5DF8[arg0->vy & 0xFFF];
    cosine = D_800C65F8[arg0->vy & 0xFFF];
    product->m[0][0] = cosine;
    product->m[0][1] = 0;
    product->m[0][2] = sine;
    product->m[1][0] = 0;
    product->m[1][1] = 0x1000;
    product->m[1][2] = 0;
    product->m[2][0] = -sine;
    product->m[2][1] = 0;
    product->m[2][2] = cosine;
    func_800C3CE4(rotation, product);

    sine = D_800C5DF8[arg0->vz & 0xFFF];
    cosine = D_800C65F8[arg0->vz & 0xFFF];
    rotation->m[0][0] = cosine;
    rotation->m[0][1] = -sine;
    rotation->m[0][2] = 0;
    rotation->m[1][0] = sine;
    rotation->m[1][1] = cosine;
    rotation->m[1][2] = 0;
    rotation->m[2][0] = 0;
    rotation->m[2][1] = 0;
    rotation->m[2][2] = 0x1000;
    func_800C3CE4(product, rotation);

    // The 3x3 part and the two bytes of padding after it. The translation stays as it is.
    memcpy(arg1, rotation, 0x14);
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3B74);
#endif
#ifdef NON_MATCHING
void func_800C3CE4(MATRIX *arg0, MATRIX *arg1) {
    gte_MulMatrix0(arg0, arg1, arg1);
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3CE4);
#endif
static inline void RunFieldPauseScreen(void (*callback)(void)) {
    DRAWENV pauseDrawEnv;
    DRAWENV fieldDrawEnv;
    RECT pauseWindow;
    RECT vibrationSettingBoxDivider;
    u32 ot[0x202];
    s32 tick;
    s32 vibrationMask;
    s32 controllerSupportsVibration;
    u16 newlyPressedButtons;
    s32 clut;
    void *prim;
    s32 x, y;
    s32 vibrationStateIcon;
    s32 neutralColor;
    s32 vibrationEnabledMask;

    neutralColor = 0x64808080;
    tick = 0;
    RequestActuatorSetup(0);
    DrawSync(0);
    VSync(0);

    SetDefDrawEnv(&pauseDrawEnv, g_activeDispEnv->disp.x, g_activeDispEnv->disp.y, g_activeDispEnv->disp.w, g_activeDispEnv->disp.h);
    pauseDrawEnv.isbg = 0; // keep the frozen field frame visible behind the pause window
    GetDrawEnv(&fieldDrawEnv);
    PutDrawEnv(&pauseDrawEnv);

    pauseWindow.x = (g_activeDispEnv->disp.w - 128) / 2 - 1;
    pauseWindow.y = (g_activeDispEnv->disp.h - 22) / 2 - 1;
    pauseWindow.w = 128;
    pauseWindow.h = 22;

    vibrationSettingBoxDivider.y = pauseWindow.y;
    vibrationSettingBoxDivider.x = pauseWindow.x + 95;
    vibrationSettingBoxDivider.w = 8;
    vibrationSettingBoxDivider.h = 22;

    IsVibrationEnabled(0);
    SetVibrationIntensity(0, 0, 0);
    SetPlayTimePaused(1);

    vibrationEnabledMask = GAMEPAD_VIBRATION_ENABLED_MASK;
    while (1) {
        DrawSync(0);
        ClearOTag(ot, 2);
        prim = &ot[2];
        RecordGamePadInput();
        newlyPressedButtons = GetNewlyPressedButtons(0, 0);
        if (newlyPressedButtons & PADstart) {
            // Unpause
            break;
        }

        controllerSupportsVibration = 1;
        if (!IsFirstGamePadConnected() || !GetActuatorCountForGamePad(0)) {
            SetVibrationEnabled(0, GAMEPAD_VIBRATION_DISABLED_MASK);
            controllerSupportsVibration = 0;
        }
        vibrationMask = IsVibrationEnabled(0);
        // Toggle vibration ON/OFF when any of below buttons were pressed
        if ((newlyPressedButtons & (PADLup | PADLright | PADLdown | PADLleft | PADRright | PADRdown)) && controllerSupportsVibration) {
            if (vibrationMask == vibrationEnabledMask) {
                vibrationMask = GAMEPAD_VIBRATION_DISABLED_MASK;
            } else {
                vibrationMask = GAMEPAD_VIBRATION_ENABLED_MASK;
            }
            SetVibrationEnabled(0, vibrationMask);
        }
        if (GetActuatorCountForGamePad(0)) {
            clut = 0;
        } else {
            clut = 0x140;
        }

        x = pauseWindow.x + 6;
        y = pauseWindow.y + 8;
        prim = drawIconClut(ot, prim, ICON_VIBRATION, x, y, neutralColor, clut);
        vibrationStateIcon = ICON_OFF;
        if (vibrationMask == vibrationEnabledMask) {
            vibrationStateIcon = ICON_ON;
        }

        x = pauseWindow.x + 101;
        prim = drawIconClut(ot, prim, vibrationStateIcon, x, y, neutralColor, clut);
        // blink pause, 16 frames on then 16 frames off
        if (!((tick >> 4) & 1)) {
            prim = drawIcon(ot, prim, ICON_PAUSE, pauseWindow.x, pauseWindow.y, neutralColor);
        }
        prim = func_8002B3A0(ot, prim, &vibrationSettingBoxDivider, neutralColor, WINDOW_FRAME_LEFT);
        prim = func_8002B898(ot, prim, &pauseWindow, neutralColor);
        func_8002B8BC(ot, prim, &pauseWindow, neutralColor, 8);

        VSync(0);
        DrawOTag(ot);
        tick++;
        if (callback != NULL) {
            callback();
        }
    }

    if (IsVibrationEnabled(0) == GAMEPAD_VIBRATION_ENABLED_MASK && !isVibrating()) {
        startVibration(g_unpauseVibrationPattern, 1, 1);
    }
    PutDrawEnv(&fieldDrawEnv);
    SetPlayTimePaused(0);
    DrawSync(0);
    VSync(0);
}

void func_800C3DB0(void (*callback)(void)) {
    RunFieldPauseScreen(callback);
}
