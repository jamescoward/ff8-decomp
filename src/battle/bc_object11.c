#include "common.h"
#include "psxsdk/inline_c.h"
#include "battle.h"
#include "effect.h"
#include "character.h"
#include "gamestate.h"
#include "item.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object9.h"
#include "battle/bc_object21.h"
#include "cpu.h"
#include "snd_init.h"


extern u8 D_800F16BA;
extern u8 D_800F1687;
extern s16 D_800F167E;
extern u8 D_800F1681;
extern u8 D_800F1682;
extern u8 D_800F1683;

extern u8 D_800F02EC;
extern u16 D_800F02E8;
extern s32 D_800F1668;
extern u8 D_800E3F14[];
extern u8 D_800E3F18[];

s32 func_800C42FC(void);
func_800B2A84_List *func_801B0000(D_800F1698_Struct *arg0);
func_800B2A84_List *func_80190000(D_800F1698_Struct *arg0);

#define BATTLE_SLOT_FLAG_UNK800 0x800
#define BATTLE_SLOT_FLAG_UNK1000 0x1000
#define BATTLE_SLOT_FLAG_UNK2000 0x2000
#define BATTLE_SLOT_FLAG_UNK4000 0x4000
#define BATTLE_SLOT_COUNT 7
#define FUNC_800BD658_UNK_F0 0xF0
#define FUNC_800BECB0_UNK2C_FLAG_UNK80 0x80
#define FUNC_800BECB0_UNK8_FLAG_UNK800000 (1 << 23)
#define FUNC_800BECB0_UNK_1A 0x1A
#define FUNC_800BECB0_UNK_40 0x40
#define FUNC_800BECB0_UNK_FF 0xFF
#define FUNC_800BC420_UNK_100 0x100
#define FUNC_800BC420_COUNT 80
#define FUNC_800BC060_POINT_COUNT 10
#define FUNC_800BC060_PRIM_COUNT 8
#define FUNC_800BC060_ANGLE 512
// A POLY_G3 is 6 words long after its tag, and the tag's link starts out empty.
#define FUNC_800BC060_POLY_G3_TAG 0x06000000
#define FUNC_800BC060_GTE_FLAG_20000 0x20000
#define FUNC_800BC060_GTE_FLAG_40000 0x40000
#define FUNC_800BDE28_UNK_900 900
#define FUNC_800BD804_UNK_2 2
#define FUNC_800BD804_UNK_6 6
#define FUNC_800BD804_UNK_B 0xB
#define FUNC_800BD804_UNK_E 0xE
#define FUNC_800BD804_UNK_10 0x10
#define FUNC_800BD804_UNK_1B 0x1B
#define FUNC_800BD804_UNK_FE 0xFE
#define FUNC_800BD804_UNK_800 800
#define FUNC_800BD804_UNK_FFFB 0xFFFB
#define FUNC_800BD804_UNK_FFFE 0xFFFE
#define FUNC_800BE104_UNK_FE 0xFE

typedef struct {
    /** 0x0 */ u8 *unk0;
    /** 0x4 */ s32 unk4;
} func_800BC88C_arg0;

static s16 func_800BC818(func_800BC88C_arg0 *arg0, s16 arg1);

// BattleEffectSlot's unk084 is a byte pointer, and func_800BE104 reads a pointer through it.
typedef struct {
    /** 0x00 */ u8 pad0[0x2C];
    /** 0x2C */ u16 *unk2C;
} func_800BE104_unk84;

// EffectSkeleton's count is a byte, and func_800BC420 also reads it with the byte after it as one halfword.
typedef struct {
    /** 0x00 */ union {
        /** 0x00 */ u16 hw;
        /** 0x00 */ u8 b;
    } unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 pad4[4];
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ EffectJoint entries[0];
} func_800BC420_skeleton;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ VECTOR unk40;
    /** 0x50 */ SVECTOR unk50;
} func_800BC420_work;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 pad06[0x2A];
} func_800BCF6C_joint;

// EffectSkeleton has no halfwords at 0x14, so this view is needed
typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 pad01[7];
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 pad0E[6];
    /** 0x14 */ func_800BCF6C_joint unk14[0];
} func_800BCF6C_skeleton;

typedef struct {
    /** 0x00 */ u8 pad00[4];
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x20];
} func_800BCA3C_joint;

typedef struct {
    /** 0x00 */ union {
        /** 0x00 */ u16 hw;
        /** 0x00 */ u8 b;
        struct {
            /** 0x00 */ u16 unk0_0 : 8;
            /** 0x01 */ s16 unk0_8 : 1;
        } bits;
    } unk0;
    /** 0x02 */ u8 pad02[6];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u8 pad0E[2];
    /** 0x10 */ func_800BCA3C_joint unk10[0];
} func_800BCA3C_skeleton;

// EffectAttachment_unk00C is word aligned, so gcc writes a bitfield in it with word stores, and the original writes this one with halfword stores.
typedef struct {
    /** 0x00 */ u16 unk0_0 : 10;
    /** 0x01 */ u16 unk0_10 : 2;
} func_800BCA3C_arg1;

typedef struct {
    /** 0x00 */ SVECTOR unk00;
    /** 0x08 */ VECTOR unk08;
    /** 0x18 */ s32 unk18;
} func_800BBE48_scratch;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ u16 unk4;
    /** 0x6 */ u8 pad6[2];
} func_800BC060_point;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BC060_point unk20[FUNC_800BC060_POINT_COUNT];
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
} func_800BC060_work;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1[3];
    /** 0x04 */ RECT unk4;
    /** 0x0C */ union {
        /** 0x0C */ u32 word;
        /** 0x0C */ void *ptr;
    } unkC;
} func_800BAEE8_entry;

#define FUNC_800BAEE8_ENTRY_COUNT 32

extern func_800BAEE8_entry D_800F1468[FUNC_800BAEE8_ENTRY_COUNT];
extern VECTOR D_800E3E84;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ u16 unk10;
} func_800BD804_task;
extern SVECTOR D_800E3EA4[FUNC_800BC060_POINT_COUNT];
extern MATRIX D_800E3EF4;

// The two GTE flags of a point that reject its polygon.
#define FUNC_800BB3F8_POINT_FLAG_UNK20000 0x20000
#define FUNC_800BB3F8_POINT_FLAG_UNK40000 0x40000
#define FUNC_800BB3F8_POINT_FLAGS (FUNC_800BB3F8_POINT_FLAG_UNK20000 | FUNC_800BB3F8_POINT_FLAG_UNK40000)
#define FUNC_800BB3F8_CODE_FT3 0x24000000
#define FUNC_800BB3F8_CODE_SEMI 0x02000000
#define FUNC_800BB3F8_CODE_QUAD 0x08000000
#define FUNC_800BB3F8_SEMI_CLUT 0x3BC00000
#define FUNC_800BB3F8_SEMI_TPAGE 0x200000

typedef union {
    u32 word;
    s16 x;
} func_800BB3F8_corner;

// The polygons of a mesh, by kind: textured triangles and quads, then the same with a colour each.
typedef struct {
    /** 0x00 */ u16 index[3]; // the top four bits of the first move the polygon in the ordering table
    /** 0x06 */ u16 uv2;
    /** 0x08 */ u32 uv0;
    /** 0x0C */ u32 uv1;
} func_800BB3F8_tri;

typedef struct {
    /** 0x00 */ u16 index[4];
    /** 0x08 */ u32 uv0;
    /** 0x0C */ u32 uv1;
    /** 0x10 */ u16 uv2;
    /** 0x12 */ u16 uv3;
} func_800BB3F8_quad;

typedef struct {
    /** 0x00 */ u16 index[3];
    /** 0x06 */ u16 uv2;
    /** 0x08 */ u32 uv0;
    /** 0x0C */ u32 uv1;
    /** 0x10 */ u32 color;
} func_800BB3F8_colorTri;

typedef struct {
    /** 0x00 */ u16 index[4];
    /** 0x08 */ u32 uv0;
    /** 0x0C */ u32 uv1;
    /** 0x10 */ u16 uv2;
    /** 0x12 */ u16 uv3;
    /** 0x14 */ u32 color;
} func_800BB3F8_colorQuad;

typedef struct {
    /** 0x0 */ u32 xy;
    /** 0x4 */ union {
        u32 word;
        u16 half;
    } uv;
} func_800BB3F8_vertex;

// A POLY_FT4 written a word at a time. A POLY_FT3 is the same without the last corner.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 color;
    /** 0x08 */ func_800BB3F8_vertex corner[4];
} func_800BB3F8_packet;

// Two POLY_FT3 in one packet: the semi-transparent one, then the plain one over it.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 color0;
    /** 0x08 */ func_800BB3F8_vertex corner0[3];
    /** 0x20 */ u32 color1;
    /** 0x24 */ func_800BB3F8_vertex corner1[3];
} func_800BB3F8_doubleTri;

// The original writes this address out, and nothing else names it.
#define FUNC_800BB3F8_DRAWN (*PSX_RAM(s32, 0x800FA5EC))

void func_800BAEE8(void) {
    s32 i;
    func_800BAEE8_entry *p = D_800F1468;

    for (i = 0; i < D_800F1668; p++, i++) {
        switch (p->unk0) {
            case 0:
                LoadImage(&p->unk4, p->unkC.ptr);
                break;
            case 1: {
                Tim *tim = p->unkC.ptr;
                TimSection *image;

                LoadImage(&tim->clut.rect, tim->clut.data);
                // The pixel block starts clut.len bytes after the CLUT. Reading
                // p->unkC again keeps the pointer load after the call above.
                image = (TimSection *)((u8 *)&((Tim *)p->unkC.ptr)->clut + tim->clut.len);
                LoadImage(&image->rect, image->data);
                break;
            }
            case 2:
                StoreImage(&p->unk4, p->unkC.ptr);
                break;
            case 3:
                MoveImage(&p->unk4, p->unkC.word & 0xFFFF, p->unkC.word >> 16);
                break;
        }
    }
    D_800F1668 = 0;
}

void func_800BB024(RECT *arg0, u16 *arg1) {
    func_800BAEE8_entry *p = &D_800F1468[D_800F1668++];

    if (D_800F1668 < FUNC_800BAEE8_ENTRY_COUNT) {
        p->unk0 = 0;
        p->unk4 = *arg0;
        p->unkC.ptr = arg1;
    }
}

Tim *func_800BB084(void *arg0) {
    func_800BAEE8_entry *p;
    Tim *tim = arg0; // callers keep the TIM in a raw byte blob
    TimSection *clut;
    TimSection *image;

    p = &D_800F1468[D_800F1668++];
    if (D_800F1668 < FUNC_800BAEE8_ENTRY_COUNT) {
        p->unk0 = 1;
        p->unkC.ptr = tim;
        clut = &tim->clut;
        image = (TimSection *)((u8 *)clut + clut->len);
        return (Tim *)((u8 *)image + image->len); // the next TIM in the blob
    }
    // The original returns nothing when the queue is full, so callers must not rely on the result then.
}

void func_800BB0DC(RECT *arg0, u16 *arg1) {
    func_800BAEE8_entry *p = &D_800F1468[D_800F1668++];

    if (D_800F1668 < FUNC_800BAEE8_ENTRY_COUNT) {
        p->unk0 = 2;
        p->unk4 = *arg0;
        p->unkC.ptr = arg1;
    }
}

void func_800BB140(RECT *arg0, s16 arg1, s16 arg2) {
    func_800BAEE8_entry *p = &D_800F1468[D_800F1668++];

    if (D_800F1668 < FUNC_800BAEE8_ENTRY_COUNT) {
        p->unk0 = 3;
        p->unk4 = *arg0;
        p->unkC.word = (arg2 << 16) | arg1;
    }
}

s32 func_800BB1B4(struct EffectMesh *arg0, func_800BB1B4_arg1 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    u32 *offsets;
    EffectJoint *joints;
    s32 count;
    s16 *stream;
    func_800BB368_out *out;
    s32 result;
    s32 i;
    s32 j;
    s32 n;

    result = arg4;
    offsets = arg0->parts;
    count = *offsets++;
    joints = arg0->skeleton->joints;
    SetFarColor(arg1->unk1C.byte.unk1C, arg1->unk1C.byte.unk1D, arg1->unk1C.byte.unk1E);
    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk20 & (1 << i)) {
            out = arg1->unk04;
            n = *stream++;
            for (j = 0; j < n; j++) {
                func_800B3650(&joints[*stream++].mtx);
                func_800BB368(&stream, &out);
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk08 = *stream++;
            arg1->unk0A = *stream++;
            arg1->unk0C = *stream++;
            arg1->unk0E = *stream++;
            arg1->unk00 = stream + 2;
            result = func_800BB3F8(arg1, arg2, arg3, result);
        }
    }
    return result;
}

#ifdef NON_MATCHING
// Handwritten in the original, with an add that traps on overflow.
void func_800BB368(s16 **arg0, func_800BB368_out **arg1) {
    SVECTOR vertex;
    s16 *stream;
    func_800BB368_out *out;
    s32 count;
    s32 z;
    s32 flag;
    s32 i;

    stream = *arg0;
    out = *arg1;
    count = *stream++;
    if (count == 0) {
        return; // the original leaves the stream on the count here
    }
    vertex.vx = stream[0];
    vertex.vy = stream[1];
    vertex.vz = stream[2];
    vertex.pad = 0;
    for (i = 0; i < count; i++) {
        gte_ldv0(&vertex);
        gte_rtps();
        // The next vertex is read before this point is stored, and after the last one too.
        stream += 3;
        vertex.vx = stream[0];
        vertex.vy = stream[1];
        vertex.vz = stream[2];
        gte_stsxy(&out->unk0);
        gte_stsz(&z);
        gte_stflg(&flag);
        out->unk4 = (z & 0xFFFF) | (flag & ~0xFFFF);
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object11", func_800BB368);
#endif

#ifdef NON_MATCHING
// The original is handwritten. It takes its arguments in the registers its caller keeps them in, and
// skips the caller's polygon by jumping through $at, where this returns 1. It also compares the
// y halves, but masks them to 0 first, so only x counts.
static s32 func_800BBBF8(void *prim, void *end, s16 minX, s16 maxX, func_800BB3F8_corner *corners) {
    if (prim >= end) {
        return 1;
    }
    if (corners[0].x < minX && corners[1].x < minX && corners[2].x < minX) {
        return 1;
    }
    return corners[0].x > maxX && corners[1].x > maxX && corners[2].x > maxX;
}

// The same for the four corners of a quad.
static s32 func_800BBD00(void *prim, void *end, s16 minX, s16 maxX, func_800BB3F8_corner *corners) {
    if (prim >= end) {
        return 1;
    }
    if (corners[0].x < minX && corners[1].x < minX && corners[2].x < minX && corners[3].x < minX) {
        return 1;
    }
    return corners[0].x > maxX && corners[1].x > maxX && corners[2].x > maxX && corners[3].x > maxX;
}

// Handwritten in the original, with adds that trap on overflow.
s32 func_800BB3F8(func_800BB1B4_arg1 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_800BB368_out *points;
    func_800BB368_out *point0;
    func_800BB368_out *point1;
    func_800BB368_out *point2;
    func_800BB368_out *point3;
    func_800BB3F8_corner corners[4];
    func_800BB3F8_tri *tri;
    func_800BB3F8_quad *quad;
    func_800BB3F8_colorTri *colorTri;
    func_800BB3F8_colorQuad *colorQuad;
    func_800BB3F8_doubleTri *doubleTri;
    func_800BB3F8_packet *packet;
    func_800BB3F8_packet *second;
    u8 *prim;
    u8 *end;
    u32 *ot;
    u32 color;
    u32 semiColor;
    u32 code;
    u32 next;
    s32 fade;
    s32 value;
    s32 depth;
    s32 shift;
    s32 drawn;
    s32 count;
    s16 minX;
    s16 maxX;
    s32 i;

    // The addresses are words here, as func_800BB1B4 passes them.
    prim = (u8 *)arg3;
    end = (u8 *)arg0->unk10 - 160;
    points = arg0->unk04;
    minX = arg0->unk14;
    maxX = arg0->unk14 + arg0->unk18;
    shift = arg2 - 2;
    color = arg0->unk1C.word | FUNC_800BB3F8_CODE_FT3;
    semiColor = (*(u32 *)&arg0->unk28 & 0xFFFFFF) | FUNC_800BB3F8_CODE_FT3 | FUNC_800BB3F8_CODE_SEMI;
    drawn = FUNC_800BB3F8_DRAWN;

    tri = (func_800BB3F8_tri *)arg0->unk00;
    count = arg0->unk08;
    for (i = 0; i < count; i++, tri++) {
        point0 = &points[tri->index[0] & 0xFFF];
        point1 = &points[tri->index[1]];
        point2 = &points[tri->index[2]];
        if ((point0->unk4 | point1->unk4 | point2->unk4) & FUNC_800BB3F8_POINT_FLAGS) {
            continue;
        }
        corners[0].word = point0->unk4 & 0xFFFF;
        corners[1].word = point1->unk4 & 0xFFFF;
        corners[2].word = point2->unk4 & 0xFFFF;
        gte_ldsz3(corners[0].word, corners[1].word, corners[2].word);
        gte_avsz3();
        gte_stotz(&depth);
        ot = &arg1[(depth >> shift) + (tri->index[0] >> 12) - 8];
        corners[0].word = point0->unk0;
        corners[1].word = point1->unk0;
        corners[2].word = point2->unk0;
        gte_ldsxy3(corners[0].word, corners[1].word, corners[2].word);
        gte_nclip();
        gte_stopz(&value);
        if (value <= 0 || func_800BBBF8(prim, end, minX, maxX, corners)) {
            continue;
        }
        if ((color & FUNC_800BB3F8_CODE_SEMI) && (semiColor & 0xFFFF) && !(tri->uv1 >> 25)) {
            doubleTri = (func_800BB3F8_doubleTri *)prim;
            doubleTri->color0 = semiColor;
            doubleTri->corner0[0].xy = corners[0].word;
            doubleTri->corner0[1].xy = corners[1].word;
            doubleTri->corner0[2].xy = corners[2].word;
            doubleTri->corner0[0].uv.word = (tri->uv0 & 0xFFFF) | FUNC_800BB3F8_SEMI_CLUT;
            doubleTri->corner0[1].uv.word = tri->uv1 + FUNC_800BB3F8_SEMI_TPAGE;
            doubleTri->corner0[2].uv.half = tri->uv2;
            doubleTri->color1 = color;
            doubleTri->corner1[0].xy = corners[0].word;
            doubleTri->corner1[1].xy = corners[1].word;
            doubleTri->corner1[2].xy = corners[2].word;
            doubleTri->corner1[0].uv.word = tri->uv0;
            doubleTri->corner1[1].uv.word = tri->uv1;
            doubleTri->corner1[2].uv.half = tri->uv2;
            doubleTri->tag = (*ot & 0xFFFFFF) | 14 << 24;
            *ot = (u32)prim & 0xFFFFFF;
            prim += sizeof(func_800BB3F8_doubleTri);
            // The original's jump past the plain triangle has that path's first store in its delay
            // slot, so it also leaves this word in the space after the packet.
            ((func_800BB3F8_packet *)prim)->corner[0].xy = *ot;
        } else {
            packet = (func_800BB3F8_packet *)prim;
            code = color;
            if (tri->uv1 >> 25) {
                code |= FUNC_800BB3F8_CODE_SEMI;
            }
            packet->color = code;
            packet->corner[0].xy = corners[0].word;
            packet->corner[1].xy = corners[1].word;
            packet->corner[2].xy = corners[2].word;
            packet->corner[0].uv.word = tri->uv0;
            packet->corner[1].uv.word = tri->uv1;
            packet->corner[2].uv.half = tri->uv2;
            packet->tag = (*ot & 0xFFFFFF) | 7 << 24;
            *ot = (u32)prim & 0xFFFFFF;
            prim += sizeof(POLY_FT3);
        }
        drawn++;
    }

    color += FUNC_800BB3F8_CODE_QUAD;
    semiColor += FUNC_800BB3F8_CODE_QUAD;
    quad = (func_800BB3F8_quad *)tri;
    count = arg0->unk0A;
    for (i = 0; i < count; i++, quad++) {
        point0 = &points[quad->index[0] & 0xFFF];
        point1 = &points[quad->index[1]];
        point2 = &points[quad->index[2]];
        point3 = &points[quad->index[3]];
        if ((point0->unk4 | point1->unk4 | point2->unk4 | point3->unk4) & FUNC_800BB3F8_POINT_FLAGS) {
            continue;
        }
        depth = ((point0->unk4 & 0xFFFF) + (point1->unk4 & 0xFFFF) + (point2->unk4 & 0xFFFF) + (point3->unk4 & 0xFFFF)) >> 4;
        ot = &arg1[(depth >> shift) + (quad->index[0] >> 12) - 8];
        corners[0].word = point0->unk0;
        corners[1].word = point1->unk0;
        corners[2].word = point2->unk0;
        corners[3].word = point3->unk0;
        gte_ldsxy3(corners[0].word, corners[1].word, corners[2].word);
        gte_nclip();
        gte_stopz(&value);
        if (value < 0 || func_800BBD00(prim, end, minX, maxX, corners)) {
            continue;
        }
        packet = (func_800BB3F8_packet *)prim;
        prim += sizeof(func_800BB3F8_packet);
        next = *ot;
        *ot = (u32)packet & 0xFFFFFF;
        if ((color & FUNC_800BB3F8_CODE_SEMI) && (semiColor & 0xFFFF) && !(quad->uv1 >> 25)) {
            packet->color = semiColor;
            packet->corner[0].xy = corners[0].word;
            packet->corner[1].xy = corners[1].word;
            packet->corner[2].xy = corners[2].word;
            packet->corner[3].xy = corners[3].word;
            packet->corner[0].uv.word = (quad->uv0 & 0xFFFF) | FUNC_800BB3F8_SEMI_CLUT;
            packet->corner[1].uv.word = quad->uv1 + FUNC_800BB3F8_SEMI_TPAGE;
            packet->corner[2].uv.half = quad->uv2;
            packet->corner[3].uv.half = quad->uv3;
            second = (func_800BB3F8_packet *)prim;
            prim += sizeof(func_800BB3F8_packet);
            packet->tag = ((u32)second & 0xFFFFFF) | 9 << 24;
            ((func_800BB3F8_packet *)prim)->corner[0].xy = next; // as after two triangles
            packet = second;
            code = color;
        } else {
            code = color;
            if (quad->uv1 >> 25) {
                code |= FUNC_800BB3F8_CODE_SEMI;
            }
        }
        packet->tag = (next & 0xFFFFFF) | 9 << 24;
        packet->color = code;
        packet->corner[0].xy = corners[0].word;
        packet->corner[1].xy = corners[1].word;
        packet->corner[2].xy = corners[2].word;
        packet->corner[3].xy = corners[3].word;
        packet->corner[0].uv.word = quad->uv0;
        packet->corner[1].uv.word = quad->uv1;
        packet->corner[2].uv.half = quad->uv2;
        packet->corner[3].uv.half = quad->uv3;
        drawn += 2;
    }

    fade = arg0->unk24;
    colorTri = (func_800BB3F8_colorTri *)quad;
    count = arg0->unk0C;
    for (i = 0; i < count; i++, colorTri++) {
        point0 = &points[colorTri->index[0]];
        point1 = &points[colorTri->index[1]];
        point2 = &points[colorTri->index[2]];
        if ((point0->unk4 | point1->unk4 | point2->unk4) & FUNC_800BB3F8_POINT_FLAGS) {
            continue;
        }
        corners[0].word = point0->unk4 & 0xFFFF;
        corners[1].word = point1->unk4 & 0xFFFF;
        corners[2].word = point2->unk4 & 0xFFFF;
        gte_ldsz3(corners[0].word, corners[1].word, corners[2].word);
        gte_avsz3();
        gte_stotz(&depth);
        ot = &arg1[(u32)depth >> shift];
        corners[0].word = point0->unk0;
        corners[1].word = point1->unk0;
        corners[2].word = point2->unk0;
        gte_ldsxy3(corners[0].word, corners[1].word, corners[2].word);
        gte_nclip();
        gte_stopz(&value);
        if (value <= 0 || func_800BBBF8(prim, end, minX, maxX, corners)) {
            continue;
        }
        packet = (func_800BB3F8_packet *)prim;
        packet->color = colorTri->color;
        if (fade != 0) {
            gte_ldrgb(&colorTri->color);
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&packet->color);
        }
        packet->corner[0].xy = corners[0].word;
        packet->corner[1].xy = corners[1].word;
        packet->corner[2].xy = corners[2].word;
        packet->corner[0].uv.word = colorTri->uv0;
        packet->corner[1].uv.word = colorTri->uv1;
        packet->corner[2].uv.half = colorTri->uv2;
        packet->tag = (*ot & 0xFFFFFF) | 7 << 24;
        *ot = (u32)prim & 0xFFFFFF;
        prim += sizeof(POLY_FT3);
        drawn += 2;
    }

    // The original adds the quads' code bit to the fade too, as to the colours above, so the test
    // below is always true.
    fade += FUNC_800BB3F8_CODE_QUAD;
    colorQuad = (func_800BB3F8_colorQuad *)colorTri;
    count = arg0->unk0E;
    for (i = 0; i < count; i++, colorQuad++) {
        point0 = &points[colorQuad->index[0]];
        point1 = &points[colorQuad->index[1]];
        point2 = &points[colorQuad->index[2]];
        point3 = &points[colorQuad->index[3]];
        if ((point0->unk4 | point1->unk4 | point2->unk4 | point3->unk4) & FUNC_800BB3F8_POINT_FLAGS) {
            continue;
        }
        depth = ((point0->unk4 & 0xFFFF) + (point1->unk4 & 0xFFFF) + (point2->unk4 & 0xFFFF) + (point3->unk4 & 0xFFFF)) >> 4;
        ot = &arg1[depth >> shift];
        corners[0].word = point0->unk0;
        corners[1].word = point1->unk0;
        corners[2].word = point2->unk0;
        corners[3].word = point3->unk0;
        gte_ldsxy3(corners[0].word, corners[1].word, corners[2].word);
        gte_nclip();
        gte_stopz(&value);
        if (value < 0 || func_800BBD00(prim, end, minX, maxX, corners)) {
            continue;
        }
        packet = (func_800BB3F8_packet *)prim;
        packet->color = colorQuad->color;
        if (fade != 0) {
            gte_ldrgb(&colorQuad->color);
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&packet->color);
        }
        packet->corner[0].xy = corners[0].word;
        packet->corner[1].xy = corners[1].word;
        packet->corner[2].xy = corners[2].word;
        packet->corner[3].xy = corners[3].word;
        packet->corner[0].uv.word = colorQuad->uv0;
        packet->corner[1].uv.word = colorQuad->uv1;
        packet->corner[2].uv.half = colorQuad->uv2;
        packet->corner[3].uv.half = colorQuad->uv3;
        packet->tag = (*ot & 0xFFFFFF) | 9 << 24;
        *ot = (u32)prim & 0xFFFFFF;
        prim += sizeof(func_800BB3F8_packet);
        drawn++;
    }
    FUNC_800BB3F8_DRAWN = drawn;
    return (s32)prim;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object11", func_800BB3F8);

/**
 * func_800BB3F8 keeps its saved registers just below its own stack pointer when it calls
 * func_800BBBF8 and func_800BBD00, so C for those two must not use any stack.
 */
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object11", func_800BBBF8);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object11", func_800BBD00);
#endif

void func_800BBE48(BattleEffectSlot *arg0) {
    func_800BBE48_scratch *b = func_800B3698(sizeof(func_800BBE48_scratch));
    EffectSkeleton *skeleton = arg0->unk060.mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s16 x = joint->mtx.t[0];
    s16 minX = x - 500;
    s16 maxX = x + 500;
    s16 y = joint->mtx.t[1];
    s16 minY = y;
    s16 maxY = y;
    s16 z = joint->mtx.t[2];
    s16 minZ = z - 500;
    s16 maxZ = z + 500;
    s32 i;

    b->unk00.vy = 0; // the order of these two stores is needed for the match
    b->unk00.vx = 0;
    joint = &skeleton->joints[1];
    for (i = 1; i < skeleton->count; i++) {
        func_800B3650(&joint->mtx);
        b->unk00.vz = joint->unk002;
        RotTrans(&b->unk00, &b->unk08, &b->unk18);
        if (b->unk08.vx < minX) {
            minX = b->unk08.vx;
        } else if (maxX < b->unk08.vx) {
            maxX = b->unk08.vx;
        }
        if (b->unk08.vy < minY) {
            minY = b->unk08.vy;
        } else if (maxY < b->unk08.vy) {
            maxY = b->unk08.vy;
        }
        if (b->unk08.vz < minZ) {
            minZ = b->unk08.vz;
        } else if (maxZ < b->unk08.vz) {
            maxZ = b->unk08.vz;
        }
        joint++;
    }
    // The order of these six stores is needed for the match.
    arg0->unk034 = minX;
    arg0->unk03A = maxX;
    arg0->unk036 = minY;
    arg0->unk03C = maxY;
    arg0->unk038 = minZ;
    arg0->unk03E = maxZ;
    if (!(arg0->unk02 & BATTLE_SLOT_UNK02_FLAG_UNK08)) {
        EffectStruct *effect = PSX_NULLABLE(arg0->unk074);
        if (effect->unk0 == effect->unk2 && minY < arg0->unk092) {
            arg0->unk092 = minY;
        }
    }
    func_800B36B8(sizeof(func_800BBE48_scratch));
}

s32 func_800BC060(BattleEffectSlot *slot, u32 *buf, s32 mode, s32 head) {
    func_800BC060_work *work;
    DR_TPAGE *tpage;
    POLY_G3 *prim;
    s32 flags;
    s32 i;
    s16 centerX;
    s16 centerZ;
    s16 halfX;
    s16 halfZ;

    work = func_800B3698(sizeof(func_800BC060_work));
    centerX = (slot->unk034 + slot->unk03A) / 2;
    D_800E3EF4.t[0] = centerX;
    halfX = slot->unk03A - centerX;
    centerZ = (slot->unk038 + slot->unk03E) / 2;
    D_800E3EF4.t[2] = centerZ;
    halfZ = slot->unk03E - centerZ;
    work->unk0 = slot->mtx;
    work->unk0.t[1] = slot->unk024;
    CompMatrix(&work->unk0, &D_800E3EF4, &work->unk0);
    ScaleMatrixL(&work->unk0, &D_800E3E84);
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    func_800B3650(&work->unk0);
    D_800E3EA4[3].vx = -halfX;
    D_800E3EA4[2].vx = D_800E3EA4[4].vx = -((rsin(FUNC_800BC060_ANGLE) * halfX) >> 12);
    D_800E3EA4[7].vx = halfX;
    D_800E3EA4[6].vx = D_800E3EA4[8].vx = (rsin(FUNC_800BC060_ANGLE) * halfX) >> 12;
    D_800E3EA4[1].vz = D_800E3EA4[9].vz = -halfZ;
    D_800E3EA4[2].vz = D_800E3EA4[8].vz = -((rsin(FUNC_800BC060_ANGLE) * halfZ) >> 12);
    D_800E3EA4[5].vz = halfZ;
    D_800E3EA4[4].vz = D_800E3EA4[6].vz = (rsin(FUNC_800BC060_ANGLE) * halfZ) >> 12;
    flags = 0;
    for (i = 0; i < FUNC_800BC060_POINT_COUNT; i++) {
        work->unk20[i].unk4 = RotTransPers(&D_800E3EA4[i], &work->unk20[i].unk0, &work->unk74, &work->unk70);
        flags |= work->unk70;
    }
    if ((flags & (FUNC_800BC060_GTE_FLAG_20000 | FUNC_800BC060_GTE_FLAG_40000)) ||
        NormalClip(work->unk20[0].unk0, work->unk20[1].unk0, work->unk20[2].unk0) < 0) {
        func_800B36B8(sizeof(func_800BC060_work));
        return head;
    }
    // head holds the address of the next free primitive as a word.
    tpage = (DR_TPAGE *)head;
    buf += work->unk20[0].unk4 >> (mode - 2);
    SetDrawTPage(tpage, 1, 1, getTPage(0, 1, 0, 0));
    AddPrim(buf, tpage);
    prim = (POLY_G3 *)(tpage + 1);
    for (i = 0; i < FUNC_800BC060_PRIM_COUNT; i++) {
        prim->tag = FUNC_800BC060_POLY_G3_TAG;
        // Each colour and each screen position is stored as one word, which the match needs.
        *(u32 *)&prim->r0 = slot->unk02C.word;
        *(u32 *)&prim->r1 = 0;
        *(u32 *)&prim->r2 = 0;
        *(s32 *)&prim->x0 = work->unk20[0].unk0;
        // Indexing unk20 with i + 1 and i + 2 changes the code.
        *(s32 *)&prim->x1 = (&work->unk20[i])[1].unk0;
        *(s32 *)&prim->x2 = (&work->unk20[i])[2].unk0;
        AddPrim(buf, prim++);
    }
    tpage = (DR_TPAGE *)prim;
    SetDrawTPage(tpage, 1, 1, getTPage(0, 2, 0, 0));
    AddPrim(buf, tpage);
    func_800B36B8(sizeof(func_800BC060_work));
    return (s32)(tpage + 1);
}

MATRIX *func_800BC3B8(MATRIX *arg0, VECTOR *arg1, MATRIX *arg2) {
    // The original walks one pointer over the three components; indexing arg1 changes the code.
    s32 *factor = &arg1->vx;
    s32 i;
    s32 j;
    s32 scale;

    for (i = 0; i < 3; i++) {
        scale = *factor++;
        for (j = 0; j < 3; j++) {
            arg2->m[j][i] = (arg0->m[j][i] * scale) >> 12;
        }
    }
    return arg2;
}

void func_800BC420(struct EffectAttachment *arg0) {
    func_800BC420_skeleton *skeleton;
    EffectJoint *joint;
    EffectJoint *parent;
    EffectJoint *entries;
    func_800BC420_work *work;
    MATRIX matrices[FUNC_800BC420_COUNT];
    VECTOR vectors[FUNC_800BC420_COUNT];
    s16 scale;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_800BC420_work));
    skeleton = (func_800BC420_skeleton *)arg0->mesh->skeleton;
    entries = skeleton->entries;
    if (!(skeleton->unk0.hw & FUNC_800BC420_UNK_100)) {
        for (i = 0; i < skeleton->unk0.b; i++) {
            joint = &entries[i];
            RotMatrixYXZ(&joint->unk004, &work->unk0);
            if (joint->unk000 == -1) {
                scale = skeleton->unk2;
                work->unk40.vz = scale;
                work->unk40.vy = scale;
                work->unk40.vx = scale;
                ScaleMatrix(&work->unk0, &work->unk40);
                joint->mtx = work->unk0;
                joint->mtx.t[0] = (skeleton->unk8 * skeleton->unk2) >> 8;
                joint->mtx.t[1] = (skeleton->unkA * skeleton->unk2) >> 8;
                joint->mtx.t[2] = (skeleton->unkC * skeleton->unk2) >> 8;
            } else {
                parent = &entries[joint->unk000];
                work->unk0.t[0] = 0;
                work->unk0.t[1] = 0;
                work->unk0.t[2] = parent->unk002;
                CompMatrix(&parent->mtx, &work->unk0, &joint->mtx);
            }
        }
    } else {
        for (i = 0; i < skeleton->unk0.b; i++) {
            joint = &entries[i];
            RotMatrixYXZ(&joint->unk004, &work->unk0);
            j = joint->unk000;
            if (j == -1) {
                scale = skeleton->unk2;
                work->unk40.vz = scale;
                work->unk40.vy = scale;
                work->unk40.vx = scale;
                func_800BC3B8(&work->unk0, &work->unk40, &matrices[i]);
                vectors[i].vx = joint->unk004.pad * 4;
                vectors[i].vy = joint->unk00C * 4;
                vectors[i].vz = joint->unk00E * 4;
                func_800BC3B8(&matrices[i], &vectors[i], &joint->mtx);
                joint->mtx.t[0] = (skeleton->unk8 * skeleton->unk2) >> 8;
                joint->mtx.t[1] = (skeleton->unkA * skeleton->unk2) >> 8;
                joint->mtx.t[2] = (skeleton->unkC * skeleton->unk2) >> 8;
            } else {
                parent = &entries[j];
                work->unk50.vx = 0;
                work->unk50.vy = 0;
                work->unk50.vz = parent->unk002;
                ApplyMatrix(&parent->mtx, &work->unk50, &work->unk40);
                joint->mtx.t[0] = work->unk40.vx + parent->mtx.t[0];
                joint->mtx.t[1] = work->unk40.vy + parent->mtx.t[1];
                joint->mtx.t[2] = work->unk40.vz + parent->mtx.t[2];
                MulMatrix0(&matrices[j], &work->unk0, &matrices[i]);
                vectors[i].vx = (vectors[j].vx * joint->unk004.pad) >> 10;
                vectors[i].vy = (vectors[j].vy * joint->unk00C) >> 10;
                vectors[i].vz = (vectors[j].vz * joint->unk00E) >> 10;
                func_800BC3B8(&matrices[i], &vectors[i], &joint->mtx);
            }
        }
    }
    func_800B36B8(sizeof(func_800BC420_work));
}

/**
 * @brief Process entity data and optional extra pointer.
 *
 * Calls func_800BC420 with entity base + 0x60. If the word at
 * entity + 0x78 is non-null, also calls func_800BC420 with that pointer.
 *
 * @param slot Entity whose animations are stepped.
 */
void func_800BC7D4(BattleEffectSlot *slot) {
    func_800BC420(&slot->unk060);
    if (slot->unk078 != NULL) {
        func_800BC420(slot->unk078);
    }
}

static s16 func_800BC818(func_800BC88C_arg0 *arg0, s16 arg1) {
    u8 *ptr = arg0->unk0;
    s32 bitIndex = arg0->unk4;
    s32 next = bitIndex + arg1;
    s32 value = ((ptr[0] | (ptr[1] << 8) | (ptr[2] << 16)) >> bitIndex) & ~(-1 << arg1);

    arg0->unk0 = ptr + (next >> 3);
    arg0->unk4 = next & 7;
    // The cast is needed for the match; it sign-extends the field.
    return (s16)(value << (16 - arg1)) >> (16 - arg1);
}

s16 func_800BC88C(func_800BC88C_arg0 *arg0) {
    u8 *ptr = arg0->unk0;
    s32 bitIndex = arg0->unk4;
    s32 bits = ((ptr[0] | (ptr[1] << 8)) >> bitIndex) & 3;
    s32 nextIndex;

    if (bitIndex < 6) {
        nextIndex = bitIndex + 2;
    } else {
        arg0->unk0 = ptr + 1;
        nextIndex = (arg0->unk4 + 2) & 7;
    }
    arg0->unk4 = nextIndex;
    return func_800BC818(arg0, D_800E3F14[bits]);
}

s16 func_800BC908(func_800BC88C_arg0 *arg0) {
    u8 *ptr = arg0->unk0;
    s32 bitIndex = arg0->unk4;
    s32 bits = ptr[0] & (1 << bitIndex);
    s32 nextIndex;

    if (bitIndex < 7) {
        arg0->unk4 = bitIndex + 1;
    } else {
        arg0->unk0 = ptr + 1;
        arg0->unk4 = 0;
    }
    if (bits == 0) {
        return 0;
    }
    ptr = arg0->unk0;
    bitIndex = arg0->unk4;
    bits = ((ptr[0] | (ptr[1] << 8)) >> bitIndex) & 3;
    if (bitIndex < 6) {
        nextIndex = bitIndex + 2;
    } else {
        arg0->unk0 = ptr + 1;
        nextIndex = (arg0->unk4 + 2) & 7;
    }
    arg0->unk4 = nextIndex;
    return func_800BC818(arg0, D_800E3F18[bits]);
}

/**
 * @brief Read next bit from a bit stream and optionally process.
 *
 * Reads a bit at position a0[4] from byte at *a0[0]. Advances the bit
 * index; when it reaches 7, advances the byte pointer and resets index.
 * If the bit was set, calls func_800BC818 and returns (result + 0x400)
 * sign-extended to s16. Otherwise returns 0x400.
 *
 * @param a0 Pointer to bit stream state (word 0 = byte ptr, word 4 = bit index).
 * @return Processed value or 0x400.
 */
s16 func_800BC9C8(func_800BC88C_arg0 *arg0) {
    u8 *ptr = arg0->unk0;
    s32 bitIndex = arg0->unk4;
    s32 bits = ptr[0] & (1 << bitIndex);

    if (bitIndex < 7) {
        arg0->unk4 = bitIndex + 1;
    } else {
        arg0->unk0 = ptr + 1;
        arg0->unk4 = 0;
    }
    if (bits == 0) {
        return 0x400;
    }
    return func_800BC818(arg0, 16) + 0x400;
}

s32 func_800BCA3C(struct EffectAttachment *arg0, struct EffectAttachment_unk00C *arg1) {
    func_800BCA3C_skeleton *skeleton;
    func_800BCA3C_joint *joints;
    func_800BC88C_arg0 *stream;
    EffectMesh *mesh;
    u8 *base;
    u8 *start;
    s32 i;
    s32 j;
    func_800BCA3C_arg1 *state;

    if (arg1->unk6 >= arg1->unk7) {
        return 1;
    }
    stream = func_800B3698(8);
    mesh = arg0->mesh;
    base = mesh->unk008;
    start = base + ((u32 *)base)[arg1->unk0.b + 1];
    skeleton = (func_800BCA3C_skeleton *)mesh->skeleton;
    stream->unk0 = start + arg1->unk0.half.unk2;
    stream->unk4 = arg1->unk4;
    joints = skeleton->unk10;
    for (i = 0; i < ((arg1->unk0.hw >> 9) & 1) + 1; i++) {
        if (!(arg1->unk0.hw & EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100) || arg1->unk6 == 0) {
            skeleton->unk8 += func_800BC88C(stream);
            skeleton->unkA += func_800BC88C(stream);
            skeleton->unkC += func_800BC88C(stream);
            if (!((skeleton->unk0.bits.unk0_8 = func_800BC818(stream, 1)) & 1)) {
                for (j = 0; j < skeleton->unk0.b; j++) {
                    joints[j].unk4 += func_800BC908(stream);
                    joints[j].unk6 += func_800BC908(stream);
                    joints[j].unk8 += func_800BC908(stream);
                }
            } else {
                for (j = 0; j < skeleton->unk0.b; j++) {
                    joints[j].unk4 += func_800BC908(stream);
                    joints[j].unk6 += func_800BC908(stream);
                    joints[j].unk8 += func_800BC908(stream);
                    joints[j].unkA = func_800BC9C8(stream);
                    joints[j].unkC = func_800BC9C8(stream);
                    joints[j].unkE = func_800BC9C8(stream);
                }
            }
        } else {
            skeleton->unk8 += func_800BC88C(stream) / 2;
            skeleton->unkA += func_800BC88C(stream) / 2;
            skeleton->unkC += func_800BC88C(stream) / 2;
            if (!((skeleton->unk0.bits.unk0_8 = func_800BC818(stream, 1)) & 1)) {
                for (j = 0; j < skeleton->unk0.b; j++) {
                    joints[j].unk4 += func_800BC908(stream) / 2;
                    joints[j].unk6 += func_800BC908(stream) / 2;
                    joints[j].unk8 += func_800BC908(stream) / 2;
                }
            } else {
                for (j = 0; j < skeleton->unk0.b; j++) {
                    joints[j].unk4 += func_800BC908(stream) / 2;
                    joints[j].unk6 += func_800BC908(stream) / 2;
                    joints[j].unk8 += func_800BC908(stream) / 2;
                    joints[j].unkA = func_800BC9C8(stream);
                    joints[j].unkC = func_800BC9C8(stream);
                    joints[j].unkE = func_800BC9C8(stream);
                }
            }
        }
        arg1->unk6++;
        if (arg1->unk6 >= arg1->unk7) {
            break;
        }
    }
    if (!(arg1->unk0.hw & EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100) ||
        (arg1->unk0.hw & (EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100 | EFFECTATTACHMENT_UNK00C_UNK0_FLAG_400 | EFFECTATTACHMENT_UNK00C_UNK0_FLAG_800)) == EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100) {
        arg1->unk0.half.unk2 = stream->unk0 - start;
        arg1->unk4 = stream->unk4;
    }
    state = (func_800BCA3C_arg1 *)arg1;
    state->unk0_10 = (state->unk0_10 + 1) & 1;
    func_800BC420(arg0);
    func_800B36B8(8);
    return 0;
}

void func_800BCF6C(struct EffectAttachment *arg0, struct EffectAttachment_unk00C *arg1, s16 arg2) {
    func_800BCF6C_skeleton *skeleton;
    func_800BCF6C_joint *joints;
    u8 *base;
    s32 offset;
    s32 i;

    base = arg0->mesh->unk008;
    offset = ((u32 *)base)[arg2 + 1];
    arg1->unk0.b = arg2;
    arg1->unk6 = 0;
    arg1->unk7 = base[offset];
    arg1->unk0.half.unk2 = 1;
    arg1->unk4 = 0;
    arg1->unk0.hw &= ~(EFFECTATTACHMENT_UNK00C_UNK0_FLAG_400 | EFFECTATTACHMENT_UNK00C_UNK0_FLAG_800);
    if (arg1->unk0.hw & EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100) {
        arg1->unk7 = (arg1->unk7 - 1) * 2 + 1;
    }
    skeleton = (func_800BCF6C_skeleton *)arg0->mesh->skeleton;
    skeleton->unk8 = 0;
    skeleton->unkA = 0;
    skeleton->unkC = 0;
    for (i = 0; i < skeleton->unk0; i++) {
        joints = skeleton->unk14;
        joints[i].unk4 = 0;
        joints[i].unk2 = 0;
        joints[i].unk0 = 0;
    }
    func_800BCA3C(arg0, arg1);
}

/**
 * @brief Look up a byte from a nested pointer table.
 *
 * Dereferences a0->0x64->0x8 to get a base pointer, then indexes
 * by a1 to read an offset, and returns the byte at base + offset.
 *
 * @param a0 Entity pointer with table reference at offset 0x64.
 * @param a1 Table index.
 * @return Byte value from the resolved address.
 */
s32 func_800BD040(BattleEffectSlot *a0, s32 a1) {
    u8 *base = a0->unk060.mesh->unk008;
    s32 offset = ((s32 *)base)[a1 + 1];
    return base[offset];
}

/**
 * @brief Call func_800BCA3C for entity fields, optionally for extra pointer.
 *
 * If the word at entity + 0x78 is non-null, calls func_800BCA3C with that
 * pointer and its data at +0xC. Then always calls func_800BCA3C with
 * entity + 0x60 and entity + 0x6C.
 *
 * @param slot Entity whose animations are checked.
 */
s32 func_800BD06C(BattleEffectSlot *slot) {
    struct EffectAttachment *attach = slot->unk078;
    if (attach != NULL) {
        func_800BCA3C(attach, &attach->unk00C);
    }
    return func_800BCA3C(&slot->unk060, &slot->unk060.unk00C);
}

void func_800BD0B4(BattleEffectSlot *slot, s16 arg1) {
    struct EffectAttachment *attach;
    EffectStruct *effect;
    s32 unk8;

    unk8 = slot->unk8;
    slot->unk060.unk00C.unk0.word &= ~EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100;
    slot->unk060.unk00C.unk0.word &= ~EFFECTATTACHMENT_UNK00C_UNK0_FLAG_200;
    if (unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK8000 | BATTLE_SLOT_UNK8_FLAG_UNK4000)) {
        effect = slot->unk074;
        if (effect->unk0 == effect->unk2 && !(slot->unk02 & BATTLE_SLOT_UNK02_FLAG_UNK08)) {
            if (unk8 & BATTLE_SLOT_UNK8_FLAG_UNK8000) {
                slot->unk060.unk00C.unk0.word |= EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100;
            } else if (unk8 & BATTLE_SLOT_UNK8_FLAG_UNK4000) {
                slot->unk060.unk00C.unk0.word |= EFFECTATTACHMENT_UNK00C_UNK0_FLAG_200;
            }
        }
    }
    attach = slot->unk078;
    if (attach != NULL) {
        attach->unk00C.unk0.word = (attach->unk00C.unk0.word & ~EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100) |
            (slot->unk060.unk00C.unk0.word & EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100);
        attach->unk00C.unk0.word = (attach->unk00C.unk0.word & ~EFFECTATTACHMENT_UNK00C_UNK0_FLAG_200) |
            (slot->unk060.unk00C.unk0.word & EFFECTATTACHMENT_UNK00C_UNK0_FLAG_200);
        func_800BCF6C(attach, &attach->unk00C, arg1);
    }
    func_800BCF6C(&slot->unk060, &slot->unk060.unk00C, arg1);
}

void func_800BD1B4(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

/**
 * @brief Call func_800C00D8 with fields from the D_800F16A4 pointer.
 *
 * Loads the pointer stored in D_800F16A4, reads a word at +8 and
 * a byte at +0x10, then passes them to func_800C00D8.
 */
void func_800BD230(void) {
    D_800F16A4_Struct *ptr = D_800F16A4;
    func_800C00D8(ptr->unk8, ptr->unk10);
}

void func_800BD260(void) {
    func_800BFE1C(D_800F16A8++);
    D_800F16BC[0] = D_800F16A8->half[0].unk0;
}

/** @brief Call @c func_800BFE1C with the pointer stored in @c D_800F16A8. */
void func_800BD2AC(void) {
    func_800BFE1C(D_800F16A8);
}

/**
 * @brief Read byte at offset 0x11 from pointer stored in D_800F16A4.
 *
 * @return The byte value.
 */
s32 func_800BD2D4(void) {
    return D_800F16A4->unk11;
}

/**
 * @brief Read byte at offset 0x3 from pointer in D_800F16A8, mask with 0x2.
 *
 * @return Bit 1 of byte at offset 3.
 */
s32 func_800BD2EC(void) {
    return D_800F16A8->half[0].unk3 & 2;
}

/**
 * @brief Read byte at offset 0x3 from pointer in D_800F16A8, mask with 0x4.
 *
 * @return Bit 2 of byte at offset 3.
 */
s32 func_800BD304(void) {
    return D_800F16A8->half[0].unk3 & 4;
}

/**
 * @brief Read byte at offset 0x1 from pointer stored in D_800F16A8.
 *
 * @return The byte value.
 */
s32 func_800BD31C(void) {
    return D_800F16A8->half[0].unk1;
}

/**
 * @brief Check entity rendering bit and trigger animation reset if set.
 *
 * Loads the entity pointer from D_800F16A8, checks if bit 3 of byte 3
 * is set. If so, calls func_800BF888 and returns 0. Otherwise returns 1.
 *
 * @return 0 if animation was reset, 1 otherwise.
 */
s32 func_800BD334(void) {
    SubEntry *entity = D_800F16A8;
    if (entity->half[0].unk3 & FUNC_800BF888_FLAG_UNK08) {
        func_800BF888(entity);
        return 0;
    }
    return 1;
}

/**
 * @brief Call func_800C5A34 with D_800F16AC pointer, a1=0x1A, a2=0x40.
 */
s32 func_800BD374(void) {
    return func_800C5A34(D_800F16AC, 0x1A, 0x40);
}

s32 func_800BD3A0(void) {
    s32 i;
    BattleEffectSlot *slot;

    for (i = 0; i < 7; i++) {
        slot = &D_800EF2D0[i];
        if ((((D_800F16B0 | D_800F16B2) >> i) & 1) != 0) {
            if (func_800C5A34(slot, 0x1A, 0x140) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/**
 * @brief Call func_800BD374 and conditionally call func_800BD3A0.
 *
 * If func_800BD374 returns non-zero, returns 1 immediately.
 * Otherwise calls func_800BD3A0 and returns its result.
 *
 * @return 1 if func_800BD374 succeeded, or func_800BD3A0's result.
 */
s32 func_800BD434(void) {
    if (func_800BD374() != 0) {
        return 1;
    }
    return func_800BD3A0();
}

s32 func_800BD464(void) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;
    s32 ret;

    for (i = 0; i < BATTLE_SLOT_COUNT; i++) {
        if ((slot[i].flags & BATTLE_SLOT_FLAG_UNK02) && slot[i].unk060.mesh != slot[i].unk060.unk008) {
            return 1;
        }
    }
    ret = 0;
    if (D_800EEC58 != NULL || D_800F02F4.b[0] != 0 || func_800C42FC() != 0) {
        ret = 1;
    }
    return ret;
}

void func_800BD508(void) {
    s32 i;

    if (D_800F02EC != 3) {
        if (D_800F02F4.hw != 0 || (D_800EF724 & D_800EF724_FLAG_8000) != 0) {
            D_800F02F4.hw = 0;
            D_800F02E8 = ONE;
        }
    }
    D_800EF724 &= ~D_800EF724_FLAG_8000;
    for (i = 0; i < BATTLE_SLOT_COUNT; i++) {
        D_800EF2D0[i].flags &= ~(BATTLE_SLOT_FLAG_UNK800 | BATTLE_SLOT_FLAG_UNK1000 | BATTLE_SLOT_FLAG_UNK2000 | BATTLE_SLOT_FLAG_UNK4000);
    }
}

/**
 * @brief Set bit 15 of D_800EF724 halfword and clear D_800F02F4 halfword.
 */
void func_800BD594(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_800F02F4.hw = 0;
}

/**
 * @brief Initialize entity sound and finalize setup.
 *
 * Calls func_800B3534 with a1, func_800C5304 with a0+0x2FE and a1,
 * then FlushInstructionCache.
 *
 * @param a0 Entity base pointer.
 * @param a1 Sound/mode parameter.
 */
void func_800BD5B0(s32 a0, func_800B2A84_List *(*a1)(D_800F1698_Struct *)) {
    func_800B3534(a1);
    func_800C5304(a0 + 0x2FE, a1);
    FlushInstructionCache();
}

/**
 * @brief Conditionally dispatch visual effect command based on D_800F16B4 flag.
 *
 * If D_800F16B4 is zero, returns immediately. Otherwise, loads the byte
 * from @c GameConfig.battleMsgSpeed, computes slot = byte * 8 + 8, reads the pointer at
 * D_800F16A4 + 0xC, and calls func_800B2E04 with that pointer, the
 * computed slot, mode 1, and parameter 0. Clears D_800F16B4 on return.
 */
void func_800BD5FC(void) {
    if (D_800F16B4 == NULL) {
        return;
    }
    {
        s32 a1 = g_gameState.config.battleMsgSpeed;
        u8 *a0 = D_800F16A4->unkC;
        a1 = a1 * 8 + 8;
        func_800B2E04(a0, a1, 1, 0);
    }
    D_800F16B4 = NULL;
}

void func_800BD658(void) {
    BattleEffectSlot *slot;
    s32 slotIndex; // only set inside the loop, so a path that skips it uses the uninitialised value
    s32 i;

    if (D_800F16A4->unk0[1] == FUNC_800BD658_UNK_F0) {
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            slot = &D_800EF2D0[i];
            if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                slotIndex = i;
                if (slot->unk4 == 4) {
                    break;
                }
            }
        }
    } else {
        slotIndex = D_800F16A4->unk0[0];
    }
    func_800C02D4(slotIndex, D_800F16B2 != 0 ? D_800F16B2 : D_800F16B0);
    if (D_800F16B2 != 0) {
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            if ((D_800F16B0 >> i) & 1) {
                D_800F1A24 = i;
            }
        }
    }
    D_800F1698.unk0 = D_800F16A4->unk0[0];
    D_800F1698.unk1 = D_800F16B8;
    D_800F1698.unk2 = D_800F16B0;
    D_800F1698.unk4 = D_800F16A4;
    D_800F1698.unk9 = 0;
    D_800F1698.unkB = 0;
}

/**
 * @brief Clear status bits 0x410 from entity flags and update.
 *
 * Loads the word at a0+8, clears bits 4 and 10 (mask 0x410),
 * stores the result back, then calls func_800B5C10 with the
 * original (pre-mask) flags value.
 *
 * @param a0 Pointer to entity data.
 */
void func_800BD77C(BattleEffectSlot *a0) {
    s32 flags = a0->unk8;
    a0->unk8 = flags & ~0x410;
    func_800B5C10(a0, flags);
}

/**
 * @brief Propagate a flag mask through a linked list of entities.
 *
 * Traverses a linked list starting from the pointer at a0+0xC. For each
 * node with bit 1 set in its status halfword (offset 0x0), ORs the mask
 * from a0+0x10 into the sub-object's halfword at offset 0x2C. The list
 * terminates when the next pointer (offset 0x8C) is null or loops back
 * to the head.
 *
 * @param a0 Pointer to entity structure (list head at +0xC, mask at +0x10).
 * @return Always returns 2.
 */
s32 func_800BD7A8(u8 *a0) {
    u8 *head;
    u8 *node;

    head = *(u8 **)(a0 + 0xC);
    node = head;
    do {
        if (*(u16 *)node & 2) {
            u8 *sub = *(u8 **)(node + 0x74);
            *(u16 *)(sub + 0x2C) |= *(u16 *)(a0 + 0x10);
        }
        node = *(u8 **)(node + 0x8C);
        if (node == head) {
            break;
        }
    } while (node != 0);
    return 2;
}

s32 func_800BD804(func_800BECB0_arg0 *arg0) {
    func_800B4E54_arg0 *ptr;
    func_800BD804_task *task;
    BattleEffectSlot *slot;
    s32 result;

    ptr = arg0->unk10;
    switch (arg0->unkD) {
    case 0:
        D_800F16BA = func_800C4B78(D_800F16A4, D_800F16B0);
        arg0->unkD++;
    case 1:
        if (D_800F16BA != 0) {
            result = func_800C5A94(FUNC_800BECB0_UNK_1A, FUNC_800BECB0_UNK_40);
        } else {
            result = func_800BD434();
        }
        if (result != 0) {
            return 0;
        }
        arg0->unkD++;
    case 2:
        D_800EEC5C |= BATTLE_STATE_UNK010;
        func_800BD658();
        if (D_800F16A4->unk0[1] == FUNC_800BD804_UNK_B) {
            if (D_800F16A4->unk4 == FUNC_800BD804_UNK_FFFB) {
                D_800F16A0 = 0;
            }
        } else if (D_800F16A4->unk0[1] == FUNC_800BD804_UNK_E) {
            D_800F16A0 = 0;
        }
        D_800F16AC->unk8 &= ~FUNC_800BECB0_UNK8_FLAG_UNK800000;
        func_800C2AB0(D_800F16AC, D_800F16A4->unk0[2]);
        func_800C4D70(D_800F16A4, D_800F16BA);
        func_800BD5B0(D_800F16A4->unk6, FUNC_801A0000_ENTRY);
        arg0->unkD++;
        break;
    case 3:
        if (D_800EEC60 != 0 && !(D_800EEC5C & BATTLE_STATE_UNK20000000)) {
            return 0;
        }
        if (D_800F1B90 < 0) {
            return 0;
        }
        if (D_800F02F4.b[0] != 0) {
            return 0;
        }
        if (D_800F16AC->unk08C == NULL) {
            D_800F16AC->unk074->unk2C |= EFFECT_STRUCT_FLAG_UNK10;
        } else {
            task = func_800B2C58(func_800BD7A8);
            task->unk10 = EFFECT_STRUCT_FLAG_UNK10;
            task->unkC = D_800F16AC;
        }
        arg0->unkD++;
        break;
    case 4:
        if (D_800EEC60 != 0 && !(D_800EEC5C & BATTLE_STATE_UNK20000000)) {
            return 0;
        }
        if (!(D_800F16AC->unk074->unk2C & EFFECT_STRUCT_FLAG_UNK20)) {
            return 0;
        }
        arg0->unkD++;
        if (D_800F16B2 != 0) {
            D_800EF2D0[D_800F1A24].pos.vx = D_800EF2D0[D_800F16B9].unk14;
            D_800EF2D0[D_800F1A24].pos.vz = D_800EF2D0[D_800F16B9].unk18;
            D_800EF2D0[D_800F16B9].pos.vz = D_800EF2D0[D_800F16B9].unk18 + FUNC_800BD804_UNK_800;
            func_800C2AB0(&D_800EF2D0[D_800F1A24], FUNC_800BD804_UNK_1B);
            return 0;
        }
    case 5:
        D_800F16AC->unk074->unk2C &= ~EFFECT_STRUCT_FLAG_UNK20;
        if (D_800EEC5C & BATTLE_STATE_UNK20000000) {
            D_800EEC5C &= ~BATTLE_STATE_UNK20000000;
            if (D_800F0290[0] >= 0) {
                D_800F02F4.hw |= D_800F02F4_FLAG_8000;
            }
        }
        if (D_800F16A4->unk0[1] == FUNC_800BD804_UNK_2 || D_800F16A4->unk0[1] == FUNC_800BD804_UNK_6) {
            if (D_800F16AC->unk4 >= FUNC_800BD804_UNK_10) {
                D_800EEC5C |= BATTLE_STATE_UNK020;
            }
        }
        D_800EEC58 = FUNC_801A0000_ENTRY(&D_800F1698);
        if (D_800F16A4->unk0[1] == FUNC_800BD804_UNK_FE) {
            func_800DFEE0(D_800ED148.unk12F7, D_800F16A4->unk4);
        }
        D_800F1678.unk0 = 0;
        arg0->unkD++;
        break;
    case 6:
        if (D_800F16A4->unk4 == FUNC_800BD804_UNK_FFFE) {
            if (D_800EEC58 != NULL) {
                return 0;
            }
            arg0->unkD++;
            break;
        }
        if (D_800F16A4->unk0[1] == FUNC_800BD804_UNK_B || D_800F16A4->unk0[1] == FUNC_800BD804_UNK_E) {
            if (D_800F16A1 != 1) {
                return 0;
            }
            arg0->unkD++;
            break;
        }
        if (func_800BD464() != 0) {
            if (D_800EEC58 != NULL) {
                return 0;
            }
            if (++D_800F1678.unk0 >= FUNC_800BDE28_UNK_900) {
                sndCmdF1();
            }
            return 0;
        }
        func_800BD508();
        if (!(D_800F1698.unk1 & D_800F1698_UNK1_FLAG_2)) {
            D_800EEC5C &= ~BATTLE_STATE_UNK010;
        }
        if (D_800F16B2 != 0) {
            D_800EF2D0[D_800F1A24].pos.vx = D_800EF2D0[D_800F1A24].unk14;
            D_800EF2D0[D_800F1A24].pos.vz = D_800EF2D0[D_800F1A24].unk18;
            D_800EF2D0[D_800F16B9].pos.vz = D_800EF2D0[D_800F16B9].unk18;
            D_800EF2D0[D_800F1A24].unk074->unk2C |= EFFECT_STRUCT_FLAG_UNK200;
        }
        arg0->unkD++;
        break;
    case 7:
        D_800EEC5C &= ~BATTLE_STATE_UNK020;
        if (D_800F16AC->unk08C == NULL) {
            D_800F16AC->unk074->unk2C |= EFFECT_STRUCT_FLAG_UNK200;
        } else {
            task = func_800B2C58(func_800BD7A8);
            task->unk10 = EFFECT_STRUCT_FLAG_UNK200;
            task->unkC = D_800F16AC;
        }
        ptr->unk1 = FUNC_800BECB0_UNK_FF;
        return 2;
    }
    return 0;
}

s32 func_800BDE28(func_800BECB0_arg0 *arg0) {
    func_800B4E54_arg0 *ptr;

    ptr = arg0->unk10;
    switch (arg0->unkD) {
    case 0:
        if (func_800BD434() != 0) {
            return 0;
        }
        arg0->unkD++;
    case 1:
        D_800EEC5C |= BATTLE_STATE_UNK010;
        func_800BD658();
        D_800F1698.unk1 |= D_800F1698_UNK1_FLAG_1;
        func_800B37B4(D_800F16AC);
        D_800EEC58 = FUNC_801A0000_ENTRY(&D_800F1698);
        D_800F1678.unk2 = 0;
        arg0->unkD++;
        break;
    case 2:
        if (func_800BD464() == 0) {
            func_800BD508();
            D_800EEC5C &= ~BATTLE_STATE_UNK010;
            ptr->unk1 = FUNC_800BECB0_UNK_FF;
            return 2;
        }
        if (D_800EEC58 == NULL) {
            s16 *counter = &D_800F1678.unk2; // the match needs the increment through a pointer

            (*counter)++;
            if (*counter >= FUNC_800BDE28_UNK_900) {
                sndCmdF1();
            }
        }
        break;
    }
    return 0;
}

s32 func_800BDF94(func_800BECB0_arg0 *arg0) {
    func_800B4E54_arg0 *ptr = arg0->unk10;

    switch (arg0->unkD) {
    case 0:
        if (func_800C5A94(FUNC_800BECB0_UNK_1A, FUNC_800BECB0_UNK_40) != 0) {
            return 0;
        }
        arg0->unkD++;
        // fall through to start loading straight away
    case 1:
        func_800BD5B0(D_800F16A4->unk6, FUNC_801A0000_ENTRY);
        arg0->unkD++;
        break;
    case 2:
        if (D_800F1B90 >= 0 && D_800EEC60 == 0) {
            arg0->unkD++;
        }
        break;
    case 3:
        func_800BD5FC();
        func_800BD658();
        func_800B37B4(D_800F16AC);
        D_800F0290[0] = -1;
        D_800EEC58 = FUNC_801A0000_ENTRY(&D_800F1698);
        D_800EEC5C |= BATTLE_STATE_UNK010;
        arg0->unkD++;
        break;
    case 4:
        if (func_800BD464() == 0) {
            func_800BD508();
            D_800EEC5C &= ~BATTLE_STATE_UNK010;
            ptr->unk1 = FUNC_800BECB0_UNK_FF;
            return 2;
        }
        break;
    }
    return 0;
}

#ifdef NON_MATCHING
s32 func_800BE104(func_800BECB0_arg0 *arg0) {
    func_800B4E54_arg0 *ptr;
    BattleEffectSlot *slot;
    s32 i;

    ptr = arg0->unk10;
    switch (arg0->unkD) {
    case 0:
        if (func_800C5A94(FUNC_800BECB0_UNK_1A, FUNC_800BECB0_UNK_40) != 0) {
            return 0;
        }
        if (func_800C42FC() != 0) {
            return 0;
        }
        arg0->unkD++;
    case 1:
        D_800EF724 |= D_800EF724_FLAG_8000;
        D_800EEC5C |= BATTLE_STATE_UNK010;
        func_800BD658();
        D_800F16AC->unk8 &= ~BATTLE_SLOT_UNK8_FLAG_UNK800000;
        func_800C2AB0(D_800F16AC, D_800F16A4->unk0[2]);
        D_800F1683 = ((u32)func_80023D04() % 3) | 0x10;
        func_800B789C(((func_800BE104_unk84 *)D_800F16AC->unk084)->unk2C, D_800F1683);
        D_800F1682 = 0;
        slot = D_800EF2D0;
        for (i = 0; i < 3; i++, slot++) {
            if (slot != D_800F16AC && (slot->flags & BATTLE_SLOT_FLAG_UNK02)) {
                func_800C63D4(slot, 11);
                D_800F1682 |= 1 << i;
            }
        }
        func_800BD5B0(D_800F16A4->unk6, FUNC_801A0000_ENTRY);
        arg0->unkD++;
        D_800F167E = 0;
        return 0;
    case 2:
        if (D_800F1B90 < 0) {
            break;
        }
        if (D_800F02F4.b[0] != 0) {
            return 0;
        }
        D_800F16AC->unk074->unk2C |= EFFECT_STRUCT_FLAG_UNK10;
        D_800F1B7C = D_800F16AC - D_800EF2D0;
        if (D_800F1B7C >= 2) {
            D_800F1B7C = 1;
        }
        arg0->unkD++;
        break;
    case 3:
        if (D_800EEC60 != 0) {
            return 0;
        }
        if (!(D_800F16AC->flags & BATTLE_SLOT_FLAG_UNK04)) {
            return 0;
        }
        sndCmdF1();
        D_800F16AC->flags = (D_800F16AC->flags | BATTLE_SLOT_FLAG_UNK08) & ~BATTLE_SLOT_FLAG_UNK02;
        D_800F16AC->unk074->unk2C &= ~EFFECT_STRUCT_FLAG_UNK20;
        D_800F16AC->unk060.unk001 = 0;
        if (D_800F1A2C != 2 && (D_800F1682 & 4)) {
            func_800B3574(D_80170000[D_800F1A2C].unk0, D_80170000[2].unk0, sizeof(func_800B9BF8_block));
            D_800EF2D0[2].flags &= ~BATTLE_SLOT_FLAG_UNK02;
        }
        func_800B3574(func_80190000, &func_801A0000, 0x60000);
        D_800EEC58 = func_80190000(&D_800F1698);
        if (D_800F16A4->unk0[1] == FUNC_800BE104_UNK_FE) {
            func_800DFEE0(D_800ED148.unk12F7, D_800F16A4->unk4);
        }
        arg0->unkD++;
    case 4:
        if (func_800BD464() != 0) {
            return 0;
        }
        if (D_800F1A2C != 2 && (D_800F1682 & 4)) {
            func_800B3574(D_80170000[2].unk0, D_80170000[D_800F1A2C].unk0, sizeof(func_800B9BF8_block));
            D_800EF2D0[2].flags |= BATTLE_SLOT_FLAG_UNK02;
        }
        func_800BAAC8(D_800F16AC->unk4, D_800F16AC - D_800EF2D0, NULL);
        arg0->unkD++;
    case 5:
        if (func_800BAAA4() != 0) {
            return 0;
        }
        func_800BAAC8(D_800F16AC->unk4 | FUNC_800BAAC8_ARG0_FLAG_1000, D_800F16AC - D_800EF2D0, NULL);
        arg0->unkD++;
    case 6:
        if (func_800BAAA4() != 0) {
            return 0;
        }
        func_800BD77C(D_800F16AC);
        D_800F1681 = D_800F16AC - D_800EF2D0;
        if (D_800F1681 < 2) {
            D_800F1681++;
        } else {
            D_800F1681--;
        }
        slot = &D_800EF2D0[D_800F1681];
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            func_800BAAC8(slot->unk4 | FUNC_800BAAC8_ARG0_FLAG_1000, D_800F1681, NULL);
        }
        arg0->unkD++;
    case 7:
        if (func_800BAAA4() != 0) {
            return 0;
        }
        slot = &D_800EF2D0[D_800F1681];
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->unk02 |= BATTLE_SLOT_UNK02_FLAG_UNK04;
            func_800C2AB0(&D_800EF2D0[D_800F1681], func_800B5604(slot) | FUNC_800C2AB0_ARG1_UNK1000);
        }
        slot = D_800EF2D0;
        for (i = 0; i < 3; i++, slot++) {
            if (slot != D_800F16AC && (slot->flags & BATTLE_SLOT_FLAG_UNK02)) {
                slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
                if (D_800F1698.unk9 != 2) {
                    func_800C63D4(slot, 12);
                } else {
                    slot->unk02C.cv = D_800E3E80;
                }
            }
        }
        D_800F16AC->flags =
            (D_800F16AC->flags & ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08)) | BATTLE_SLOT_FLAG_UNK02;
        D_800F16AC->unk02 |= BATTLE_SLOT_UNK02_FLAG_UNK04;
        if (D_800F16A1 != 2) {
            func_800C2AB0(D_800F16AC, 20);
            func_800B789C(((func_800BE104_unk84 *)D_800F16AC->unk084)->unk2C, D_800F1683 + 3);
        } else {
            D_800F16AC->unk074->unk28 = 0;
            func_800C2AB0(D_800F16AC, 1);
            func_800B56B8(D_800F16AC);
        }
        arg0->unkD++;
        break;
    case 8:
        if (D_800F02F4.b[0] != 0) {
            return 0;
        }
        func_800BD508();
        arg0->unkD++;
        break;
    case 9:
        if (D_800F16A1 == 3) {
            func_800C4900(0x87, 0, 0x80);
            func_800C4900(0x88, 0, 0x80);
            func_800BD230();
        }
        D_800EEC5C &= ~BATTLE_STATE_UNK010;
        ptr->unk1 = FUNC_800BECB0_UNK_FF;
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object11", func_800BE104);
#endif

s32 func_800BE89C(func_800BECB0_arg0 *arg0) {
    func_800B4E54_arg0 *ptr;
    BattleEffectSlot *slot;
    s32 i;

    D_800F16BB = 0xFF;
    ptr = arg0->unk10;
    switch (arg0->unkD) {
    case 0:
        if (func_800C5A94(FUNC_800BECB0_UNK_1A, FUNC_800BECB0_UNK_40) != 0) {
            return 0;
        }
        if (func_800C42FC() != 0) {
            return 0;
        }
        arg0->unkD++;
    case 1:
        if (D_800F16A4->unk4 < 7 || D_800F16A4->unk4 > 10) {
            func_800BD5FC();
        }
        D_800EF724 |= D_800EF724_FLAG_8000;
        D_800EEC5C |= BATTLE_STATE_UNK010;
        func_800BD658();
        D_800F1687 = 0;
        for (i = 0; i < 3; i++) {
            if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
                func_800C63D4(&D_800EF2D0[i], 11);
                D_800F1687 |= 1 << i;
            }
        }
        func_800C4900(24, 0, 128);
        func_800C4900(25, 0, 128);
        func_800BD5B0(D_800F16A4->unk6, FUNC_801A0000_ENTRY);
        arg0->unkD++;
        break;
    case 2:
        if (D_800F1B90 < 0) {
            break;
        }
        for (i = 0; i < 3; i++) {
            if (((D_800F1687 >> i) & 1) && !(D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK04)) {
                return 0;
            }
        }
        sndCmdF1();
        if (D_800F1687 & 4) {
            D_800EF2D0[2].unk060.unk001 = 0;
            D_800EF2D0[2].flags &= ~BATTLE_SLOT_FLAG_UNK02;
        }
        func_800B3574(func_80190000, &func_801A0000, 0x58000);
        D_800F1B7C = 1;
        D_800EEC58 = func_80190000(&D_800F1698);
        arg0->unkD++;
        break;
    case 3:
        if (func_800BD464() != 0) {
            return 0;
        }
        arg0->unkD++;
    case 4:
        if (D_800F1687 & 4) {
            func_800BAAC8(D_800EF2D0[2].unk4, 2, NULL);
        }
        arg0->unkD++;
    case 5:
        if (func_800BAAA4() != 0) {
            return 0;
        }
        if (D_800F1687 & 4) {
            slot = &D_800EF2D0[2];
            func_800BD77C(slot);
            func_800BAAC8(slot->unk4 | FUNC_800BAAC8_ARG0_FLAG_1000, 2, NULL);
        }
        arg0->unkD++;
    case 6:
        if (func_800BAAA4() != 0) {
            return 0;
        }
        if (D_800F1687 & 2) {
            func_800BAAC8(D_800EF2D0[1].unk4 | FUNC_800BAAC8_ARG0_FLAG_1000, 1, NULL);
        }
        arg0->unkD++;
    case 7:
        if (func_800BAAA4() != 0) {
            return 0;
        }
        for (i = 0; i < 3; i++) {
            if ((D_800F1687 >> i) & 1) {
                D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK02;
                func_800C2AB0(&D_800EF2D0[i], func_800B5604(&D_800EF2D0[i]) | FUNC_800C2AB0_ARG1_UNK1000);
                func_800C63D4(&D_800EF2D0[i], 12);
            }
        }
        func_800BD508();
        D_800EEC5C &= ~BATTLE_STATE_UNK010;
        ptr->unk1 = FUNC_800BECB0_UNK_FF;
        return 2;
    }
    return 0;
}

s32 func_800BECB0(func_800BECB0_arg0 *arg0) {
    func_800B4E54_arg0 *ptr;
    s32 result;

    ptr = arg0->unk10;
    switch (arg0->unkD) {
    case 0:
        D_800F16BA = func_800C4B78(D_800F16A4, D_800F16B0);
        arg0->unkD++;
    case 1:
        if (D_800F16BA != 0) {
            result = func_800C5A94(FUNC_800BECB0_UNK_1A, FUNC_800BECB0_UNK_40);
        } else {
            result = func_800BD434();
        }
        if (result != 0) {
            return 0;
        }
        arg0->unkD++;
    case 2: {
        BattleEffectSlot *slot;

        func_800BD658();
        slot = D_800F16AC;
        slot->unk8 &= ~FUNC_800BECB0_UNK8_FLAG_UNK800000;
        if (D_800F16A4->unk0[2] != 0) {
            func_800C2AB0(slot, D_800F16A4->unk0[2]);
        } else {
            func_800BD230();
        }
        func_800C4D70(D_800F16A4, D_800F16BA);
        arg0->unkD++;
    }
    case 3: {
        BattleEffectSlot *slot;
        EffectStruct *effect;
        u16 flags;

        slot = D_800F16AC;
        effect = slot->unk074;
        flags = effect->unk2C;
        if (!(flags & (EFFECT_STRUCT_FLAG_UNK40 | FUNC_800BECB0_UNK2C_FLAG_UNK80)) && (slot->flags & BATTLE_SLOT_FLAG_UNK02)) {
            return 0;
        }
        if (D_800F02F4.b[0] != 0) {
            return 0;
        }
        effect->unk2C = flags & ~FUNC_800BECB0_UNK2C_FLAG_UNK80;
        func_800BD508();
        ptr->unk1 = FUNC_800BECB0_UNK_FF;
        return 2;
    }
    }
    return 0;
}

s32 func_800BEE78(func_800BECB0_arg0 *arg0) {
    func_800B4E54_arg0 *ptr;

    ptr = arg0->unk10;
    switch (arg0->unkD) {
    case 0:
        func_800BD5FC();
        func_800BD5B0(D_800F16A4->unk6, func_801B0000);
        arg0->unkD++;
        break;
    case 1:
        if (D_800F1B90 >= 0) {
            arg0->unkD = 2;
        }
        break;
    case 2:
        if (D_800EEC60 == 0 && D_800F02F4.b[0] == 0) {
            func_800BD658();
            D_800F0290[0] = -1;
            D_800EEC58 = func_801B0000(&D_800F1698);
            arg0->unkD++;
        }
        break;
    case 3:
        if (func_800BD464() == 0) {
            func_800BD508();
            D_800EEC5C &= ~BATTLE_STATE_UNK010;
            ptr->unk1 = FUNC_800BECB0_UNK_FF;
            return 2;
        }
        break;
    }
    return 0;
}

s32 func_800BEFD0(func_800BECB0_arg0 *arg0) {
    func_800B4E54_arg0 *ptr;

    ptr = arg0->unk10;
    switch (arg0->unkD) {
    case 0:
        if (func_800BD374() != 0) {
            return 0;
        }
        arg0->unkD++;
    case 1:
        D_800F16AC->unk8 &= ~FUNC_800BECB0_UNK8_FLAG_UNK800000;
        func_800C2AB0(D_800F16AC, D_800F16A4->unk0[2]);
        if (D_800F16A4->unk0[2] != 10) {
            ptr->unk1 = FUNC_800BECB0_UNK_FF;
            return 2;
        }
        arg0->unkD++;
        return 0;
    case 2:
        if (func_800BD374() != 0) {
            return 0;
        }
        ptr->unk1 = FUNC_800BECB0_UNK_FF;
        return 2;
    }
} // The original has no return for other states; adding one breaks the match.

