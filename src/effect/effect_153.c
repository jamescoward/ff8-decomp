/**
 * @file effect_153.c
 * @brief Sticky Web
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_801A00DC.h"
#include "effect/gte_func_801A0774.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "effect/effect_153.h"

#define D_801CFF40_COUNT 100
#define D_801BEF30_COUNT 100
#define D_801BEF10_COUNT 1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801CFF40_Entry;

#define D_801CFF40_UNK0_FLAG_1 0x1
#define D_801CFF40_UNK0_FLAG_2 0x2

extern D_801CFF40_Entry D_801CFF40[D_801CFF40_COUNT];

extern func_800B2A84_List D_801BFD40;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} D_801BEF30_Node;

extern D_801BEF30_Node D_801BEF30[D_801BEF30_COUNT];

extern func_800B2A84_List D_801BEF20;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801BEF10_Node;

extern D_801BEF10_Node D_801BEF10[D_801BEF10_COUNT];

extern s32 D_801BEF08;
extern s32 D_801BEF04;
extern EffectAnimSet *D_801BEF00;
extern u8 D_801A3804[];
extern u8 D_801A35B0[];
extern u8 D_801BED10[];
extern s32 D_801BBDD0[];
extern s32 D_801BE688[];
extern BattleSpriteAnim D_801BBC24;

#define D_801BFD50_HALF 0x8000

extern u8 D_801BFD50[];
extern void *D_801CFD50;
extern SVECTOR D_801CFD58;
extern SVECTOR D_801CFD60;
extern SVECTOR D_801CFD68;

#define D_801CFD70_COUNT 5
#define D_801CFE40_COUNT 16

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801CFD70_entry; /* 0x14 */

extern D_801CFD70_entry D_801CFD70[D_801CFD70_COUNT];
extern SVECTOR D_801CFDE0[];
extern SVECTOR D_801CFE10[];
extern SVECTOR D_801CFE40[D_801CFE40_COUNT];
extern SVECTOR D_801CFEC0[D_801CFE40_COUNT];

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ u8 pad28[0x40 - 0x28];
} func_801A1F8C_work;

s32 func_801A352C(D_801BEF10_Node *arg0);
s32 func_801A31AC(D_801BEF30_Node *arg0);
s32 func_801A1F8C(D_801BEF30_Node *arg0);
s32 func_801A2620(D_801BEF30_Node *arg0);
s32 func_801A2844(D_801BEF30_Node *arg0);
s32 func_801A2C80(D_801BEF30_Node *arg0);
s32 func_801A3014(D_801BEF30_Node *arg0);

static void func_801A00F4(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);

extern MATRIX *D_801D08A0;

#define D_801BEE20_COUNT 56

extern s32 D_801BEE20[D_801BEE20_COUNT];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801A1DC8_arg0_unk58;

#define FUNC_801A1DC8_ARG0_UNK24_FLAG_2000 0x2000
#define FUNC_801A1DC8_ARG0_UNK2C_FLAG_1 0x1
#define FUNC_801A1DC8_ARG0_UNK2C_FLAG_2 0x2
#define FUNC_801A1DC8_ARG0_UNK2C_FLAG_4 0x4

typedef struct {
    /** 0x00 */ EffectMeshTri *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ CVECTOR unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u8 pad1A[0x1C - 0x1A];
    /** 0x1C */ s32 *unk1C;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ s32 *unk28;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ u32 unk30;
    /** 0x34 */ u32 unk34;
    /** 0x38 */ u32 unk38;
    /** 0x3C */ u32 *unk3C;
    /** 0x40 */ s32 unk40;
    /** 0x44 */ POLY_FT3 *unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ u8 pad4C[0x50 - 0x4C];
    /** 0x50 */ s32 unk50;
    /** 0x54 */ s32 unk54;
    /** 0x58 */ func_801A1DC8_arg0_unk58 unk58[6];
    /** 0xB8 */ SVECTOR unkB8;
    /** 0xC0 */ u8 padC0[0xC8 - 0xC0];
    /** 0xC8 */ union {
        func_801A1DC8_arg0_unk58 *ptrs[D_801BEE20_COUNT];
        MATRIX mtx;
    } unkC8;
} func_801A1DC8_arg0;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk0;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A1C18_unk078;

static void func_801A02E0(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_801A048C(func_801A1DC8_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4);
static void func_801A05CC(func_801A1DC8_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_801A06E0(func_801A1DC8_arg0 *arg0);
static void func_801A07D0(func_801A1DC8_arg0 *arg0);
static void func_801A091C(func_801A1DC8_arg0 *arg0);
static POLY_FT3 *func_801A10A4(func_801A1DC8_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static void func_801A1C18(func_801A1DC8_arg0 *arg0, BattleEffectSlot *arg1);
static void func_801A1DC8(func_801A1DC8_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2);
s32 func_801A195C(EffectMesh *arg0, func_801A1DC8_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);


static void func_801A0BDC(func_801A1DC8_arg0 *arg0);
POLY_FT3 *func_801A11C4(func_801A1DC8_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801BEF10_Node *task;
    D_801BEF30_Node *node;
    s32 i;

    D_801BEF00 = arg0;
    D_801BEF04 = arg0->anims->parts->half[0].unk0;
    D_801BEF08 = arg0->slot;
    func_800B2A00(&D_801BEF20, D_801BEF10, sizeof(D_801BEF10_Node), D_801BEF10_COUNT);
    task = func_800B2A84(&D_801BEF20, func_801A352C);
    task->unkC = 0;
    func_800B2A00(&D_801BFD40, D_801BEF30, sizeof(D_801BEF30_Node), D_801BEF30_COUNT);
    node = func_800B2A84(&D_801BFD40, func_801A31AC);
    node->unkC = 0;
    for (i = 0; i < D_801CFF40_COUNT; i++) {
        D_801CFF40[i].unk0 = 0;
    }
    func_800C3BE0(D_801A35B0);
    func_800BB084(D_801A3804);
    return &D_801BEF20;
}

static void func_801A00F4(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_801A0188(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_801A00F4(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_801A028C(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801A02E0(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    s32 dx; // dx and dy also hold the u and v differences, which the match needs
    s32 dy;
    s32 dz;
    s32 value; // the divisor, then arg0's u and v: the match needs one variable for all of them
    s32 t;

    dx = arg1->vx - arg0->vx;
    dy = arg1->vy - arg0->vy;
    dz = arg1->vz - arg0->vz;
    value = (arg2->vx * dx + arg2->vy * dy + arg2->vz * dz) >> 12;
    if (value == 0) {
        value = 1;
    }
    t = -(arg2->vx * arg0->vx + arg2->vy * arg0->vy + arg2->vz * arg0->vz + (arg2->pad << 12)) / value;
    arg3->vx = arg0->vx + (t * dx >> 12);
    arg3->vy = arg0->vy + (t * dy >> 12);
    arg3->vz = arg0->vz + (t * dz >> 12);

    // The pads of arg0, arg1 and arg3 hold u in the low byte and v in the high byte.
    value = arg0->pad & 0xFF;
    dx = (arg1->pad & 0xFF) - value;
    arg3->pad = value + (t * dx >> 12);
    value = arg0->pad & 0xFF00;
    dy = (arg1->pad & 0xFF00) - value;
    arg3->pad |= (value + (t * dy >> 12)) & 0xFF00;
}

static void func_801A048C(func_801A1DC8_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4) {
    POLY_FT4 *prim = (POLY_FT4 *)arg0->unk44; // the packet buffer holds both POLY_FT3 and POLY_FT4

    gte_ldv3(arg1, arg2, arg3);
    gte_rtpt();
    setlen(prim, 9);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    *(u32 *)&prim->r0 = arg0->unk30 | EFFECT_PRIM_CODE(0x2C);
    *(u32 *)&prim->u0 = arg0->unk34;
    *(u32 *)&prim->u1 = arg0->unk38;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_ldv0(arg4);
    gte_rtps();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg1->pad;
    *(u16 *)&prim->u1 = arg2->pad;
    *(u16 *)&prim->u2 = arg3->pad;
    *(u16 *)&prim->u3 = arg4->pad;
    gte_stsxy(&prim->x3);
    gte_avsz4();
    gte_stotz(&arg0->unk50);
    addPrim(&arg0->unk3C[arg0->unk50 >> arg0->unk40], prim);
    prim++;
    arg0->unk44 = (POLY_FT3 *)prim;
}

static void func_801A05CC(func_801A1DC8_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    POLY_FT3 *prim = arg0->unk44;

    gte_ldv3(arg1, arg2, arg3);
    gte_rtpt();
    setlen(prim, 7);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    *(u32 *)&prim->r0 = arg0->unk30 | EFFECT_PRIM_CODE(0x24);
    *(u32 *)&prim->u0 = arg0->unk34;
    *(u32 *)&prim->u1 = arg0->unk38;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_avsz3();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg1->pad;
    *(u16 *)&prim->u1 = arg2->pad;
    *(u16 *)&prim->u2 = arg3->pad;
    gte_stotz(&arg0->unk50);
    addPrim(&arg0->unk3C[arg0->unk50 >> arg0->unk40], prim);
    arg0->unk44 = prim + 1;
}

static void func_801A06E0(func_801A1DC8_arg0 *arg0) {
    POLY_FT3 *prim = arg0->unk44;

    setlen(prim, 7);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    *(u32 *)&prim->r0 = arg0->unk30 | EFFECT_PRIM_CODE(0x24);
    *(u32 *)&prim->u0 = arg0->unk34;
    *(u32 *)&prim->u1 = arg0->unk38;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_avsz3();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg0->unk58[0].unk0.pad;
    *(u16 *)&prim->u1 = arg0->unk58[1].unk0.pad;
    *(u16 *)&prim->u2 = arg0->unk58[2].unk0.pad;
    gte_stotz(&arg0->unk50);
    addPrim(&arg0->unk3C[arg0->unk50 >> arg0->unk40], prim);
    arg0->unk44 = prim + 1;
}

static void func_801A07D0(func_801A1DC8_arg0 *arg0) {
    s32 base;

    if (arg0->unk58[3].unk8 != 0) {
        func_801A02E0(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unkB8, &arg0->unk58[3].unk0);
    }
    if (arg0->unk58[4].unk8 != 0) {
        func_801A02E0(&arg0->unk58[1].unk0, &arg0->unk58[2].unk0, &arg0->unkB8, &arg0->unk58[4].unk0);
    }
    if (arg0->unk58[5].unk8 != 0) {
        func_801A02E0(&arg0->unk58[2].unk0, &arg0->unk58[0].unk0, &arg0->unkB8, &arg0->unk58[5].unk0);
    }
    base = arg0->unk2C * 8;
    switch (arg0->unk2C) {
    case 1:
    case 2:
    case 4:
        if (arg0->unkC8.ptrs[base + 3]->unkC > 0) {
            func_801A05CC(arg0, &arg0->unkC8.ptrs[base]->unk0, &arg0->unkC8.ptrs[base + 1]->unk0, &arg0->unkC8.ptrs[base + 2]->unk0);
        } else {
            func_801A05CC(arg0, &arg0->unkC8.ptrs[base + 4]->unk0, &arg0->unkC8.ptrs[base + 5]->unk0, &arg0->unkC8.ptrs[base + 6]->unk0);
        }
        break;
    case 3:
    case 5:
    case 6:
        if (arg0->unkC8.ptrs[base + 3]->unkC > 0) {
            func_801A05CC(arg0, &arg0->unkC8.ptrs[base]->unk0, &arg0->unkC8.ptrs[base + 1]->unk0, &arg0->unkC8.ptrs[base + 2]->unk0);
        } else {
            func_801A048C(arg0, &arg0->unkC8.ptrs[base + 4]->unk0, &arg0->unkC8.ptrs[base + 5]->unk0, &arg0->unkC8.ptrs[base + 6]->unk0, &arg0->unkC8.ptrs[base + 7]->unk0);
        }
        break;
    }
}

static void func_801A091C(func_801A1DC8_arg0 *arg0) {
    EffectEmitTexTri *rec;
    s32 *data;
    s32 count;
    s32 i;

    data = arg0->unk28;
    count = *data;
    arg0->unk28 = data + 1;
    // after the count, the list at unk28 holds EffectEmitTexTri records
    rec = (EffectEmitTexTri *)(data + 1);
    for (i = 0; i < count; i++, rec++) {
        // each index counts words, and an SVECTOR starts there
        arg0->unk58[0].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx0];
        arg0->unk58[1].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx1];
        arg0->unk58[2].unk0 = *(SVECTOR *)&arg0->unk20[(u16)rec->idx2uv2];
        gte_ldv3(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        gte_rtpt();
        arg0->unk30 = rec->colour & (EFFECT_PRIM_CODE(0x02) | EFFECT_PRIM_RGB);
        arg0->unk34 = rec->uv0;
        arg0->unk38 = rec->uv1;
        arg0->unk58[0].unk0.pad = arg0->unk34;
        arg0->unk58[1].unk0.pad = arg0->unk38;
        arg0->unk58[2].unk0.pad = rec->idx2uv2 >> 16;
        gte_stflg(&arg0->unk54);
        if (!(arg0->unk54 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_mvmva(1, 1, 0, 1, 0);
            arg0->unk58[3].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[3].unkC);
            gte_mvmva(1, 1, 1, 1, 0);
            arg0->unk58[4].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[4].unkC);
            gte_mvmva(1, 1, 2, 1, 0);
            arg0->unk58[5].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[5].unkC);
            if (arg0->unk58[3].unkC != 0 && (arg0->unk58[3].unkC ^ arg0->unk58[4].unkC) < 0) {
                arg0->unk58[3].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801A07D0(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801A05CC(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
        }
    }
    arg0->unk28 = (s32 *)rec;
}

static void func_801A0BDC(func_801A1DC8_arg0 *arg0) {
    EffectEmitTexQuad *rec;
    s32 *data;
    s32 count;
    s32 i;
    u32 uv23;

    data = arg0->unk28;
    count = *data;
    arg0->unk28 = data + 1;
    // after the count, the list at unk28 holds EffectEmitTexQuad records
    rec = (EffectEmitTexQuad *)(data + 1);
    for (i = 0; i < count; i++, rec++) {
        // each index counts words, and an SVECTOR starts there
        arg0->unk58[0].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx0];
        arg0->unk58[1].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx1];
        arg0->unk58[2].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx2];
        gte_ldv3(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        gte_rtpt();
        arg0->unk30 = rec->colour & (EFFECT_PRIM_CODE(0x02) | EFFECT_PRIM_RGB);
        arg0->unk34 = rec->uv0;
        arg0->unk38 = rec->uv1;
        arg0->unk58[0].unk0.pad = arg0->unk34;
        arg0->unk58[1].unk0.pad = arg0->unk38;
        uv23 = rec->uv23;
        arg0->unk58[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk54);
        if (!(arg0->unk54 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_mvmva(1, 1, 0, 1, 0);
            arg0->unk58[3].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[3].unkC);
            gte_mvmva(1, 1, 1, 1, 0);
            arg0->unk58[4].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[4].unkC);
            gte_mvmva(1, 1, 2, 1, 0);
            arg0->unk58[5].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[5].unkC);
            if (arg0->unk58[3].unkC != 0 && (arg0->unk58[3].unkC ^ arg0->unk58[4].unkC) < 0) {
                arg0->unk58[3].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801A07D0(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801A05CC(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
            arg0->unk58[0].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx3];
            arg0->unk58[1].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx1];
            arg0->unk58[2].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx2];
            gte_ldv3(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            gte_rtpt();
            arg0->unk58[0].unk0.pad = uv23 >> 16;
            arg0->unk58[1].unk0.pad = arg0->unk38;
            arg0->unk58[2].unk0.pad = uv23;
            gte_stflg(&arg0->unk54);
            gte_mvmva(1, 1, 0, 1, 0);
            arg0->unk58[3].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[3].unkC);
            gte_mvmva(1, 1, 1, 1, 0);
            arg0->unk58[4].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[4].unkC);
            gte_mvmva(1, 1, 2, 1, 0);
            arg0->unk58[5].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[5].unkC);
            if (arg0->unk58[3].unkC != 0 && (arg0->unk58[3].unkC ^ arg0->unk58[4].unkC) < 0) {
                arg0->unk58[3].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801A07D0(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801A05CC(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
        }
    }
    arg0->unk28 = (s32 *)rec;
}

static POLY_FT3 *func_801A10A4(func_801A1DC8_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    func_801A1DC8_arg0_unk58 *base;
    s32 i;

    if (!(arg0->unk24 & FUNC_801A1DC8_ARG0_UNK24_FLAG_2000)) {
        arg0->unk20 = arg0->unk1C + 2;
    }
    arg0->unk28 = (s32 *)((u8 *)arg0->unk1C + arg0->unk1C[0]); // unk1C[0] is an offset in bytes
    gte_func_801A0774(&arg0->unkB8);
    base = arg0->unk58;
    for (i = 0; i < D_801BEE20_COUNT; i++) {
        arg0->unkC8.ptrs[i] = &base[D_801BEE20[i]];
    }
    arg0->unk3C = arg1;
    arg0->unk40 = arg2;
    arg0->unk44 = arg3;
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        func_801A091C(arg0);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        func_801A0BDC(arg0);
    } else {
        arg0->unk28++;
    }
    return arg0->unk44;
}

POLY_FT3 *func_801A11C4(func_801A1DC8_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    SVECTOR *verts = arg0->unk4;
    s32 uv23;
    s32 i;

    // The colour, and each pair of u, v and CLUT or texture page, are copied as one word.
    arg0->unk30 = *(u32 *)&arg0->unk10;
    arg0->unk3C = arg1;
    arg0->unk40 = arg2;
    arg0->unk44 = arg3;
    for (i = 0; i < arg0->unk8; i++, tri++) {
        arg0->unk58[0].unk0 = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1].unk0 = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2].unk0 = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        gte_rtpt();
        arg0->unk34 = tri->uv0;
        arg0->unk38 = *(u32 *)&tri->uv1;
        arg0->unk58[0].unk0.pad = arg0->unk34;
        arg0->unk58[1].unk0.pad = arg0->unk38;
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        arg0->unk58[2].unk0.pad = *(u32 *)&tri->idx2 >> 16;
        gte_stflg(&arg0->unk54);
        if (arg0->unk54 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk48);
        if (arg0->unk48 <= 0) {
            continue;
        }
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk58[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk58[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk58[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[5].unkC);
        if (arg0->unk58[3].unkC != 0 && (arg0->unk58[3].unkC ^ arg0->unk58[4].unkC) < 0) {
            arg0->unk58[3].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801A07D0(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801A05CC(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        }
    }
    quad = (EffectMeshQuad *)tri;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        arg0->unk58[0].unk0 = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1].unk0 = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2].unk0 = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        gte_rtpt();
        arg0->unk34 = quad->uv0;
        arg0->unk38 = *(u32 *)&quad->uv1;
        arg0->unk58[0].unk0.pad = arg0->unk34;
        arg0->unk58[1].unk0.pad = arg0->unk38;
        uv23 = *(s32 *)&quad->uv2;
        arg0->unk58[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk54);
        if (arg0->unk54 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk48);
        if (arg0->unk48 <= 0) {
            continue;
        }
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk58[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk58[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk58[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[5].unkC);
        if (arg0->unk58[3].unkC != 0 && (arg0->unk58[3].unkC ^ arg0->unk58[4].unkC) < 0) {
            arg0->unk58[3].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801A07D0(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801A05CC(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        }
        arg0->unk58[0].unk0 = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1].unk0 = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2].unk0 = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        gte_rtpt();
        arg0->unk58[0].unk0.pad = uv23 >> 16;
        arg0->unk58[1].unk0.pad = arg0->unk38;
        arg0->unk58[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk54);
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk58[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk58[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk58[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[5].unkC);
        if (arg0->unk58[3].unkC != 0 && (arg0->unk58[3].unkC ^ arg0->unk58[4].unkC) < 0) {
            arg0->unk58[3].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_801A1DC8_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801A07D0(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801A05CC(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        }
    }
    return arg0->unk44;
}

#ifdef NON_MATCHING
s32 func_801A195C(EffectMesh *arg0, func_801A1DC8_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    EffectJoint *joints;
    MATRIX *mtx;
    SVECTOR *out;
    SVECTOR next;
    u32 *offsets;
    s16 *cursor;
    s32 partCount;
    s32 jointCount;
    s32 vertCount;
    s32 i;
    s32 j;
    s32 k;

    gte_func_801A0774(&arg1->unkB8);
    for (i = 0; i < D_801BEE20_COUNT; i++) {
        arg1->unkC8.ptrs[i] = &arg1->unk58[D_801BEE20[i]];
    }
    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    partCount = *offsets++;
    for (i = 0; i < partCount; i++) {
        cursor = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk14 & (1 << i)) {
            jointCount = *cursor++;
            out = arg1->unk4;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*cursor++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                vertCount = *cursor++;
                // Like the original, it reads the next vertex's x and y before it stores this one.
                next.vx = cursor[0];
                next.vy = cursor[1];
                next.vz = cursor[2];
                for (k = 0; k < vertCount; k++) {
                    gte_ldv0(&next);
                    gte_rt();
                    cursor += 3;
                    next.vx = cursor[0];
                    next.vy = cursor[1];
                    gte_stsv(out);
                    next.vz = cursor[2];
                    out++;
                }
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            cursor = (s16 *)(((u32)cursor + 3) & ~3);
            arg1->unk8 = *cursor++;
            arg1->unkA = *cursor++;
            arg1->unkC = *cursor++;
            arg1->unkE = *cursor;
            cursor += 3;
            arg1->unk0 = (EffectMeshTri *)cursor;
            gte_SetRotMatrix(D_801D08A0);
            gte_SetTransMatrix(D_801D08A0);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_801A11C4(arg1, arg2, arg3, (POLY_FT3 *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A195C);
#endif

static void func_801A1C18(func_801A1DC8_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;
    MATRIX *mtx = &arg0->unkC8.mtx;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 16, D_800FA5F0);
    }
    *mtx = arg1->mtx;
    D_801D08A0 = &D_800F02C8;
    func_800BD1B4(attach, mtx);
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk4 = (SVECTOR *)D_800F085C;
    // Written as one word: the match needs the cast, or gcc loads D_800FA5F0 too early.
    *(s32 *)&arg0->unk10 = arg1->unk028.word;
    arg0->unk14 = arg1->unk07C;
    D_800FA5F0 = func_801A195C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk14 = -1;
        // A bug in the original: func_801A195C has already overwritten this matrix with pointers.
        CompMatrix(mtx, &((func_801A1C18_unk078 *)arg1->unk078)->unk24, mtx);
        func_800BD1B4(attach, mtx);
        D_800FA5F0 = func_801A195C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800BC420(attach);
    }
}

static void func_801A1DC8(func_801A1DC8_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2) {
    struct EffectAttachment *attach = &arg1->unk060;

    func_800BD1B4(attach, &arg1->mtx);
    // Written as one word: the match needs the cast, or gcc loads D_800FA5F0 too early.
    *(s32 *)&arg0->unk10 = arg1->unk028.word;
    arg0->unk18 = 0;
    D_801D08A0 = arg2;
    arg0->unk14 = arg1->unk07C;
    D_800FA5F0 = func_801A195C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
}

static void func_801A1E6C(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
    LINE_G2 *prim;
    s32 otz;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    prim = D_801CFD50;
    gte_ldv3(arg0, arg1, arg1);
    gte_rtpt();
    *(u32 *)&prim->r0 = arg2;
    *(u32 *)&prim->r1 = arg2;
    setlen(prim, 4);
    setcode(prim, 0x52);
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x1);
    gte_avsz3();
    gte_stotz(&otz);
    addPrim(&D_800FA5E8->ot[otz >> 2], prim);
    prim++;
    D_801CFD50 = prim;
}

s32 func_801A1F8C(D_801BEF30_Node *arg0) {
    func_801A1F8C_work *work;
    func_800C71D8_arg1 *curve;
    POLY_G4 *front;
    POLY_G4 *back;
    s32 i;
    s32 j;
    s32 count;

    work = func_800B3698(sizeof(func_801A1F8C_work));
    work->unk20.vx = -0x1000;
    work->unk20.vy = 0;
    work->unk20.vz = 0;
    ApplyMatrixSV(&D_800EF2D0[D_801BEF08].mtx, &work->unk20, &work->unk20);
    j = rsin(arg0->unk10.vx) * 600 >> 12;
    D_801CFD68.vx = D_801CFD60.vx + (j * work->unk20.vx >> 12);
    D_801CFD68.vy = arg0->unk10.vy;
    D_801CFD68.vz = D_801CFD60.vz + (j * work->unk20.vz >> 12);
    j = arg0->unkC % D_801CFD70_COUNT;
    D_801CFD70[j].unk0 = 1;
    D_801CFD70[j].unk4 = D_801CFD58;
    D_801CFD70[j].unkC = D_801CFD68;
    func_801A1E6C(&D_801CFD58, &D_801CFD68, 0x808080);
    if (arg0->unkC < 25) {
        count = D_801CFD70_COUNT;
    } else {
        count = 30 - arg0->unkC;
    }
    for (i = 0; i < count; i++) {
        if (D_801CFD70[j].unk0 == 0) {
            break;
        }
        D_801CFDE0[i] = D_801CFD70[j].unk4;
        D_801CFE10[i] = D_801CFD70[j].unkC;
        j--;
        if (j < 0) {
            j = D_801CFD70_COUNT - 1;
        }
    }
    if (i >= 2) {
        curve = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(i, D_801CFDE0, curve->unk0);
        for (j = 0; j < D_801CFE40_COUNT; j++) {
            func_800C71D8(i, curve, &D_801CFE40[j], (j << 12) / (D_801CFE40_COUNT - 1));
        }
        func_800C7134(i, D_801CFE10, curve->unk0);
        for (j = 0; j < D_801CFE40_COUNT; j++) {
            func_800C71D8(i, curve, &D_801CFEC0[j], (j << 12) / (D_801CFE40_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        front = D_801CFD50;
        work->unk1C = work->unk14 = 0x3A203040;
        back = front + 1;
        for (j = 0; j < D_801CFE40_COUNT - 2; j++) {
            work->unk10 = work->unk14;
            front->tag = 8 << 24;
            gte_ldv3(&D_801CFE40[j], &D_801CFE40[j + 1], &D_801CFEC0[j]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&front->x0, &front->x1, &front->x2);
                gte_ldv0(&D_801CFEC0[j + 1]);
                gte_rtps();

                // Reusing count for the fade is needed for the match: it puts the value in the right register.
                count = (j << 12) / (D_801CFE40_COUNT - 2);
                gte_stsxy(&front->x3);
                gte_avsz4();
                gte_stotz(&work->unk8);
                gte_lddp(count);
                gte_ldrgb(&work->unk1C);
                gte_dpcs();
                gte_strgb(&work->unk14);

                // The colour words carry the primitive code, and the GTE packs each x and y into one word.
                *(u32 *)&front->r0 = *(u32 *)&front->r2 = work->unk10;
                *(u32 *)&front->r1 = *(u32 *)&front->r3 = work->unk14;
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], front);
                back->tag = 8 << 24;
                *(u32 *)&back->r0 = *(u32 *)&back->r1 = 0x3A000000;
                *(u32 *)&back->r2 = work->unk10;
                *(u32 *)&back->r3 = work->unk14;
                *(u32 *)&back->x0 = *(u32 *)&front->x0;
                *(u32 *)&back->x1 = *(u32 *)&front->x1;
                *(u32 *)&back->x2 = *(u32 *)&front->x2;
                *(u32 *)&back->x3 = *(u32 *)&front->x3;
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], back);
                front += 2;
                back += 2;
            }
        }
        D_801CFD50 = back;
    }
    func_800B36B8(sizeof(func_801A1F8C_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 25) {
        arg0->unk10.vx += arg0->unk10.vz;
        arg0->unk10.vy += arg0->unk10.pad;
    }
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

s32 func_801A2620(D_801BEF30_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801A1DC8_arg0 *work;
    BattleEffectPrim *prim;
    s32 inverse;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (arg0->unkC < 30) {
        work = func_800B3698(sizeof(func_801A1DC8_arg0));
        work->unk1C = D_801BBDD0;
        work->unk24 = 0;
        inverse = (ONE * ONE) / arg0->unk1C;
        work->unk58[0].unk0.vy = (D_801CFD68.vy - arg0->unk10.vy) * inverse >> 12;
        work->unk58[0].unk0.vx = 0;
        work->unk58[0].unk0.vz = 0;
        work->unkB8.vx = 0;
        work->unkB8.vy = ONE;
        work->unkB8.vz = 0;
        func_801A028C(&work->unk58[0].unk0, &work->unkB8);
        D_801CFD50 = func_801A10A4(work, D_800FA5E8->ot, 2, D_801CFD50);
        func_800B36B8(sizeof(func_801A1DC8_arg0));
    } else {
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801BBDD0;
        prim->unk08.word = 0;
        prim->flags = 0;
        if (arg0->unkC >= 37) {
            prim->depth = (arg0->unkC - 37) << 9;
            prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        }
        D_801CFD50 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CFD50);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 44) * 2;
}

s32 func_801A2844(D_801BEF30_Node *arg0) {
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j;
    s32 speed;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801BBC24;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    for (i = 0; i < D_801CFF40_COUNT; i++) {
        if (D_801CFF40[i].unk0 & D_801CFF40_UNK0_FLAG_1) {
            prim->frame = D_801CFF40[i].unk4;
            func_800C96E4(&D_801CFF40[i].unk8, D_801CFF40[i].unk6, -(D_801CFF40[i].unk6 >> 4));
            D_801CFD50 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CFD50);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CFF40[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801CFF40[i].unk0 = 0;
                } else {
                    active++;
                    D_801CFF40[i].unk8.vx += D_801CFF40[i].unk10.vx;
                    D_801CFF40[i].unk8.vy += D_801CFF40[i].unk10.vy;
                    D_801CFF40[i].unk8.vz += D_801CFF40[i].unk10.vz;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 23) {
        dir.vx = D_801CFD60.vx - D_801CFD58.vx;
        dir.vy = 0;
        dir.vz = D_801CFD60.vz - D_801CFD58.vz;
        VectorNormal(&dir, &dir);
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801CFF40_COUNT; j++) {
                if (D_801CFF40[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801CFF40_COUNT) {
                break;
            }
            D_801CFF40[j].unk0 = D_801CFF40_UNK0_FLAG_1;
            D_801CFF40[j].unk4 = 0;
            D_801CFF40[j].unk6 = rand() % 1280 + 0xB00;
            D_801CFF40[j].unk8 = D_801CFD58;
            D_801CFF40[j].unk8.vx += rand() % 50 - 25;
            D_801CFF40[j].unk8.vy += rand() % 50 - 25;
            D_801CFF40[j].unk8.vz += rand() % 50 - 25;
            speed = rand() % 5 + 5;
            D_801CFF40[j].unk10.vx = speed * dir.vx >> 12;
            D_801CFF40[j].unk10.vy = speed * dir.vy >> 12;
            D_801CFF40[j].unk10.vz = speed * dir.vz >> 12;
            D_801CFF40[j].unk10.vy += rand() % 20 - 10;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

s32 func_801A2C80(D_801BEF30_Node *arg0) {
    VECTOR unused; // never used, but the match needs its room on the stack
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801BBC24;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    for (i = 0; i < D_801CFF40_COUNT; i++) {
        if (D_801CFF40[i].unk0 & D_801CFF40_UNK0_FLAG_2) {
            prim->frame = D_801CFF40[i].unk4;
            func_800C96E4(&D_801CFF40[i].unk8, D_801CFF40[i].unk6, -(D_801CFF40[i].unk6 >> 4));
            D_801CFD50 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CFD50);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CFF40[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801CFF40[i].unk0 = 0;
                } else {
                    active++;
                    D_801CFF40[i].unk8.vy += D_801CFF40[i].unk10.vy;
                    D_801CFF40[i].unk10.vy -= D_801CFF40[i].unk10.vy >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 9) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801CFF40_COUNT; j++) {
                if (D_801CFF40[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801CFF40_COUNT) {
                break;
            }
            D_801CFF40[j].unk0 = D_801CFF40_UNK0_FLAG_2;
            D_801CFF40[j].unk4 = 0;
            D_801CFF40[j].unk6 = rand() % 2304 + 0xD00;
            D_801CFF40[j].unk8 = D_801CFD60;
            D_801CFF40[j].unk8.vx += rand() % 1000 - 500;
            D_801CFF40[j].unk8.vy += rand() % 1000 - 500;
            D_801CFF40[j].unk8.vz += rand() % 1000 - 500;
            D_801CFF40[j].unk10.vy = -(rand() % 60 + 10);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

s32 func_801A3014(D_801BEF30_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801BE688;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801CFD50 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CFD50);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 7;
    arg0->unkC++;
    return (arg0->unkC > 13) * 2;
}

s32 func_801A31AC(D_801BEF30_Node *arg0) {
    D_801BEF30_Node *node;
    s32 i;

    func_800B3960(&D_800EF2D0[D_801BEF08], 14, 0x1000, &D_801CFD58);
    D_801CFD58.vy -= 100;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[D_801BEF04], &D_801CFD60);
        D_801CFD60.vy = ((s16)D_800EF2D0[D_801BEF04].unk036 + D_800EF2D0[D_801BEF04].unk03C) >> 1;
    }
    if (arg0->unkC == 13) {
        node = func_800B2A84(&D_801BFD40, func_801A1F8C);
        node->unkC = 0;
        node->unk10.vx = 0;
        node->unk10.vz = 0x380;
        node->unk10.vy = D_801CFD60.vy + 750;
        node->unk10.pad = -60;
        for (i = 0; i < D_801CFD70_COUNT; i++) {
            D_801CFD70[i].unk0 = 0;
        }
    }
    if (arg0->unkC == 13) {
        node = func_800B2A84(&D_801BFD40, func_801A2620);
        node->unkC = 0;
        node->unk10 = D_801CFD60;
        node->unk18 = rand() % 4096;
        node->unk1C = 0xC00;
    }
    if (arg0->unkC == 10) {
        node = func_800B2A84(&D_801BFD40, func_801A2844);
        node->unkC = 0;
    }
    if (arg0->unkC == 48) {
        node = func_800B2A84(&D_801BFD40, func_801A2C80);
        node->unkC = 0;
    }
    if (arg0->unkC == 50) {
        node = func_800B2A84(&D_801BFD40, func_801A3014);
        node->unkC = 0;
        node->unk10 = D_801CFD60;
        node->unk18 = rand() % 4096;
        node->unk1C = node->unk1E = (rand() % 1280 + 0x980) / 4;
    }
    if (arg0->unkC == 55) {
        func_800BFE1C(D_801BEF00->anims->parts);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801BED10, 0, 128);
    }
    arg0->unkC++;
    return (arg0->unkC > 60) * 2;
}

s32 func_801A352C(D_801BEF10_Node *arg0) {
    s32 done;

    D_801CFD50 = (arg0->unkC & 1) ? D_801BFD50 + D_801BFD50_HALF : D_801BFD50;
    done = (func_800B2B68(&D_801BFD40) == 0) * 2;
    arg0->unkC++;
    return done;
}
