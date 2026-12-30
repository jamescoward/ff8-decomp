/**
 * @file effect_167.c
 * @brief Zantetsuken
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/emit_common.h"
#include "effect/lib/emit_mode.h"
#include "effect/gte_func_801A00DC.h"
#include "effect/gte_func_801A0774.h"
#include "effect/gte_func_801A2144.h"
#include "effect/gte_func_801ABBD8.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "effect/effect_167.h"

static void func_801A010C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);

extern s32 D_801C7110;

extern u8 *D_801C710C;

extern func_800B2A84_List D_801C70FC;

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
} D_801C70FC_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801C62DC_Node;

#define FUNC_801A158C_ARG0_UNK14_FLAG_1 0x1
#define FUNC_801A158C_ARG0_UNK14_FLAG_2 0x2
#define FUNC_801A158C_ARG0_UNK14_FLAG_4 0x4

#define D_801C61DC_COUNT 56

extern s32 D_801C61DC[D_801C61DC_COUNT];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801A158C_arg0_unk40;

typedef struct {
    /** 0x000 */ EffectMeshTri *unk0;
    /** 0x004 */ SVECTOR *unk4;
    /** 0x008 */ u16 unk8;
    /** 0x00A */ u16 unkA;
    /** 0x00C */ u16 unkC;
    /** 0x00E */ u16 unkE;
    /** 0x010 */ u32 unk10;
    /** 0x014 */ s32 unk14;
    /** 0x018 */ u32 unk18;
    /** 0x01C */ u32 unk1C;
    /** 0x020 */ u32 unk20;
    /** 0x024 */ u32 *unk24;
    /** 0x028 */ s32 unk28;
    /** 0x02C */ POLY_FT3 *unk2C;
    /** 0x030 */ s32 unk30;
    /** 0x034 */ u8 pad34[0x38 - 0x34];
    /** 0x038 */ s32 unk38;
    /** 0x03C */ s32 unk3C;
    /** 0x040 */ func_801A158C_arg0_unk40 unk40[6];
    /** 0x0A0 */ SVECTOR unkA0;
    /** 0x0A8 */ u8 padA8[0xB0 - 0xA8];
    /** 0x0B0 */ func_801A158C_arg0_unk40 *unkB0[D_801C61DC_COUNT];
    /** 0x190 */ MATRIX unk190;
    /** 0x1B0 */ MATRIX unk1B0;
} func_801A158C_arg0; /* 0x1D0 */

typedef struct {
    /** 0x00 */ struct EffectAttachment unk0;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A158C_unk078;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ u8 pad30[0x50 - 0x30];
} func_801A1924_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u8 pad20[0x30 - 0x20];
    /** 0x30 */ VECTOR unk30;
} func_801A24B8_work;

/** The header of a draw list: its dispatch words, then its vertices. */
typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1];
} D_801C567C_Struct;

#define D_801C711C_COUNT 100

#define D_801C711C_UNK0_FLAG_1 0x1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801C711C_Struct;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801C7A7C_Struct;

extern u8 D_801A3B24[];

extern u8 D_801A3C50[];

extern BattleSpriteAnim D_801C4270;

extern s32 D_801C441C[];

extern s32 D_801C4DCC[];

extern D_801C567C_Struct D_801C567C;

extern SVECTOR D_801C5D0C[];

extern u8 D_801C5F04[];

extern EffectAnimSet *D_801C62BC;

extern s32 D_801C62C0;

extern s32 D_801C62C4;

#define D_801C62CC_COUNT 1

extern D_801C62DC_Node D_801C62CC[D_801C62CC_COUNT];

extern func_800B2A84_List D_801C62DC;

#define D_801C62EC_COUNT 100

extern D_801C70FC_Node D_801C62EC[D_801C62EC_COUNT];

extern D_801C711C_Struct D_801C711C[D_801C711C_COUNT];

#define D_801C7A7C_COUNT 10

extern D_801C7A7C_Struct D_801C7A7C[D_801C7A7C_COUNT];

#define D_801C7B4C_COUNT 3

extern D_801C7A7C_Struct D_801C7B4C[D_801C7B4C_COUNT];

extern SVECTOR D_801C7CEC[12];

extern SVECTOR D_801C7D4C[12];

#define D_801C7DAC_COUNT 32

extern SVECTOR D_801C7DAC[D_801C7DAC_COUNT];

extern SVECTOR D_801C7EAC[D_801C7DAC_COUNT];

extern SVECTOR D_801C7FAC;

extern SVECTOR D_801C7FB4;

extern s32 D_801C7FBC;

extern SVECTOR D_801C7FC4;

s32 func_801A12E4(EffectMesh *arg0, func_801A158C_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);

s32 func_801A1924(D_801C70FC_Node *arg0);

static s32 func_801A3508(D_801C70FC_Node *arg0);

static s32 func_801A3AA0(D_801C70FC_Node *arg0);

s32 func_801A2EC4(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_801A2EC4_scratch;

static s32 func_801A3508(D_801C70FC_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801C62DC_Node *task;
    D_801C70FC_Node *node;
    s32 i;

    D_801C710C = D_801A3C50;
    D_801C62BC = arg0;
    D_801C62C0 = arg0->anims->parts->half[0].unk0;
    D_801C62C4 = arg0->slot;
    func_800B2A00(&D_801C62DC, D_801C62CC, sizeof(D_801C62DC_Node), D_801C62CC_COUNT);
    task = func_800B2A84(&D_801C62DC, func_801A3AA0);
    task->unkC = 0;
    func_800B2A00(&D_801C70FC, D_801C62EC, sizeof(D_801C70FC_Node), D_801C62EC_COUNT);
    node = func_800B2A84(&D_801C70FC, func_801A3508);
    node->unkC = 0;
    for (i = 0; i < D_801C711C_COUNT; i++) {
        D_801C711C[i].unk0 = 0;
    }
    func_800BD594();
    func_800C3BE0(D_801A3B24);
    func_800BB084(D_801A3C50);
    return &D_801C62DC;
}

static void func_801A010C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_801A01A0(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_801A010C(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_801A02A4(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801A02F8(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A04A4(func_801A158C_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4) {
    POLY_FT4 *prim = (POLY_FT4 *)arg0->unk2C; // the packet buffer holds both POLY_FT3 and POLY_FT4
    u32 code;

    gte_ldv3(arg1, arg2, arg3);
    gte_rtpt();
    setlen(prim, 9);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    code = (arg0->unk20 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x2C);
    *(u32 *)&prim->r0 = arg0->unk18 | code;
    *(u32 *)&prim->u0 = arg0->unk1C;
    *(u32 *)&prim->u1 = arg0->unk20 & 0x1FFFFFF;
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
    gte_stotz(&arg0->unk38);
    addPrim(&arg0->unk24[arg0->unk38 >> arg0->unk28], prim);
    prim++;
    arg0->unk2C = (POLY_FT3 *)prim;
}

static void func_801A0600(func_801A158C_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    POLY_FT3 *prim = arg0->unk2C;
    u32 code;

    gte_ldv3(arg1, arg2, arg3);
    gte_rtpt();
    setlen(prim, 7);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    code = (arg0->unk20 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x24);
    *(u32 *)&prim->r0 = arg0->unk18 | code;
    *(u32 *)&prim->u0 = arg0->unk1C;
    *(u32 *)&prim->u1 = arg0->unk20 & 0x1FFFFFF;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_avsz3();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg1->pad;
    *(u16 *)&prim->u1 = arg2->pad;
    *(u16 *)&prim->u2 = arg3->pad;
    gte_stotz(&arg0->unk38);
    addPrim(&arg0->unk24[arg0->unk38 >> arg0->unk28], prim);
    arg0->unk2C = prim + 1;
}

static void func_801A0730(func_801A158C_arg0 *arg0) {
    POLY_FT3 *prim = arg0->unk2C;
    u32 code;

    setlen(prim, 7);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    code = (arg0->unk20 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x24);
    *(u32 *)&prim->r0 = arg0->unk18 | code;
    *(u32 *)&prim->u0 = arg0->unk1C;
    *(u32 *)&prim->u1 = arg0->unk20 & 0x1FFFFFF;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_avsz3();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg0->unk40[0].unk0.pad;
    *(u16 *)&prim->u1 = arg0->unk40[1].unk0.pad;
    *(u16 *)&prim->u2 = arg0->unk40[2].unk0.pad;
    gte_stotz(&arg0->unk38);
    addPrim(&arg0->unk24[arg0->unk38 >> arg0->unk28], prim);
    arg0->unk2C = prim + 1;
}

static void func_801A083C(func_801A158C_arg0 *arg0) {
    s32 base;

    if (arg0->unk40[3].unk8 != 0) {
        func_801A02F8(&arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unkA0, &arg0->unk40[3].unk0);
    }
    if (arg0->unk40[4].unk8 != 0) {
        func_801A02F8(&arg0->unk40[1].unk0, &arg0->unk40[2].unk0, &arg0->unkA0, &arg0->unk40[4].unk0);
    }
    if (arg0->unk40[5].unk8 != 0) {
        func_801A02F8(&arg0->unk40[2].unk0, &arg0->unk40[0].unk0, &arg0->unkA0, &arg0->unk40[5].unk0);
    }
    base = arg0->unk14 * 8;
    switch (arg0->unk14) {
    case 1:
    case 2:
    case 4:
        if (arg0->unkB0[base + 3]->unkC > 0) {
            func_801A0600(arg0, &arg0->unkB0[base + 4]->unk0, &arg0->unkB0[base + 5]->unk0, &arg0->unkB0[base + 6]->unk0);
            gte_SetTransMatrix(&arg0->unk1B0);
            func_801A0600(arg0, &arg0->unkB0[base]->unk0, &arg0->unkB0[base + 1]->unk0, &arg0->unkB0[base + 2]->unk0);
        } else {
            func_801A0600(arg0, &arg0->unkB0[base]->unk0, &arg0->unkB0[base + 1]->unk0, &arg0->unkB0[base + 2]->unk0);
            gte_SetTransMatrix(&arg0->unk1B0);
            func_801A0600(arg0, &arg0->unkB0[base + 4]->unk0, &arg0->unkB0[base + 5]->unk0, &arg0->unkB0[base + 6]->unk0);
        }
        break;
    case 3:
    case 5:
    case 6:
        if (arg0->unkB0[base + 3]->unkC > 0) {
            func_801A04A4(arg0, &arg0->unkB0[base + 4]->unk0, &arg0->unkB0[base + 5]->unk0, &arg0->unkB0[base + 6]->unk0, &arg0->unkB0[base + 7]->unk0);
            gte_SetTransMatrix(&arg0->unk1B0);
            func_801A0600(arg0, &arg0->unkB0[base]->unk0, &arg0->unkB0[base + 1]->unk0, &arg0->unkB0[base + 2]->unk0);
        } else {
            func_801A0600(arg0, &arg0->unkB0[base]->unk0, &arg0->unkB0[base + 1]->unk0, &arg0->unkB0[base + 2]->unk0);
            gte_SetTransMatrix(&arg0->unk1B0);
            func_801A04A4(arg0, &arg0->unkB0[base + 4]->unk0, &arg0->unkB0[base + 5]->unk0, &arg0->unkB0[base + 6]->unk0, &arg0->unkB0[base + 7]->unk0);
        }
        break;
    }
    gte_SetTransMatrix(&arg0->unk190);
}

POLY_FT3 *func_801A0A80(func_801A158C_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    SVECTOR *verts = arg0->unk4;
    s32 uv23;
    s32 i;

    arg0->unk24 = arg1;
    arg0->unk28 = arg2;
    arg0->unk2C = arg3;
    for (i = 0; i < arg0->unk8; i++, tri++) {
        arg0->unk40[0].unk0 = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk40[1].unk0 = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk40[2].unk0 = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unk40[2].unk0);
        gte_rtpt();
        arg0->unk1C = tri->uv0;
        arg0->unk20 = *(u32 *)&tri->uv1;
        arg0->unk40[0].unk0.pad = arg0->unk1C;
        arg0->unk40[1].unk0.pad = arg0->unk20;
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        arg0->unk40[2].unk0.pad = *(u32 *)&tri->idx2 >> 16;
        gte_stflg(&arg0->unk3C);
        if (arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk30);
        if (arg0->unk30 <= 0) {
            continue;
        }
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk40[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk40[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk40[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[5].unkC);
        if (arg0->unk40[3].unkC != 0 && (arg0->unk40[3].unkC ^ arg0->unk40[4].unkC) < 0) {
            arg0->unk40[3].unk8 = FUNC_801A158C_ARG0_UNK14_FLAG_1;
        }
        if (arg0->unk40[4].unkC != 0 && (arg0->unk40[4].unkC ^ arg0->unk40[5].unkC) < 0) {
            arg0->unk40[4].unk8 = FUNC_801A158C_ARG0_UNK14_FLAG_2;
        }
        if (arg0->unk40[5].unkC != 0 && (arg0->unk40[5].unkC ^ arg0->unk40[3].unkC) < 0) {
            arg0->unk40[5].unk8 = FUNC_801A158C_ARG0_UNK14_FLAG_4;
        }
        arg0->unk14 = arg0->unk40[3].unk8 | arg0->unk40[4].unk8 | arg0->unk40[5].unk8;
        if (arg0->unk14 != 0) {
            func_801A083C(arg0);
        } else if ((arg0->unk40[3].unkC | arg0->unk40[4].unkC | arg0->unk40[5].unkC) > 0) {
            gte_SetTransMatrix(&arg0->unk1B0);
            func_801A0600(arg0, &arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unk40[2].unk0);
            gte_SetTransMatrix(&arg0->unk190);
        } else {
            func_801A0730(arg0);
        }
    }
    quad = (EffectMeshQuad *)tri;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        arg0->unk40[0].unk0 = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk40[1].unk0 = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk40[2].unk0 = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unk40[2].unk0);
        gte_rtpt();
        arg0->unk1C = quad->uv0;
        arg0->unk20 = *(u32 *)&quad->uv1;
        arg0->unk40[0].unk0.pad = arg0->unk1C;
        arg0->unk40[1].unk0.pad = arg0->unk20;
        uv23 = *(s32 *)&quad->uv2;
        arg0->unk40[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk3C);
        if (arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk30);
        if (arg0->unk30 <= 0) {
            continue;
        }
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk40[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk40[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk40[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[5].unkC);
        if (arg0->unk40[3].unkC != 0 && (arg0->unk40[3].unkC ^ arg0->unk40[4].unkC) < 0) {
            arg0->unk40[3].unk8 = FUNC_801A158C_ARG0_UNK14_FLAG_1;
        }
        if (arg0->unk40[4].unkC != 0 && (arg0->unk40[4].unkC ^ arg0->unk40[5].unkC) < 0) {
            arg0->unk40[4].unk8 = FUNC_801A158C_ARG0_UNK14_FLAG_2;
        }
        if (arg0->unk40[5].unkC != 0 && (arg0->unk40[5].unkC ^ arg0->unk40[3].unkC) < 0) {
            arg0->unk40[5].unk8 = FUNC_801A158C_ARG0_UNK14_FLAG_4;
        }
        arg0->unk14 = arg0->unk40[3].unk8 | arg0->unk40[4].unk8 | arg0->unk40[5].unk8;
        if (arg0->unk14 != 0) {
            func_801A083C(arg0);
        } else if ((arg0->unk40[3].unkC | arg0->unk40[4].unkC | arg0->unk40[5].unkC) > 0) {
            gte_SetTransMatrix(&arg0->unk1B0);
            func_801A0600(arg0, &arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unk40[2].unk0);
            gte_SetTransMatrix(&arg0->unk190);
        } else {
            func_801A0730(arg0);
        }
        arg0->unk40[0].unk0 = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        arg0->unk40[1].unk0 = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk40[2].unk0 = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unk40[2].unk0);
        gte_rtpt();
        arg0->unk40[0].unk0.pad = uv23 >> 16;
        arg0->unk40[1].unk0.pad = arg0->unk20;
        arg0->unk40[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk3C);
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk40[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk40[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk40[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[5].unkC);
        if (arg0->unk40[3].unkC != 0 && (arg0->unk40[3].unkC ^ arg0->unk40[4].unkC) < 0) {
            arg0->unk40[3].unk8 = FUNC_801A158C_ARG0_UNK14_FLAG_1;
        }
        if (arg0->unk40[4].unkC != 0 && (arg0->unk40[4].unkC ^ arg0->unk40[5].unkC) < 0) {
            arg0->unk40[4].unk8 = FUNC_801A158C_ARG0_UNK14_FLAG_2;
        }
        if (arg0->unk40[5].unkC != 0 && (arg0->unk40[5].unkC ^ arg0->unk40[3].unkC) < 0) {
            arg0->unk40[5].unk8 = FUNC_801A158C_ARG0_UNK14_FLAG_4;
        }
        arg0->unk14 = arg0->unk40[3].unk8 | arg0->unk40[4].unk8 | arg0->unk40[5].unk8;
        if (arg0->unk14 != 0) {
            func_801A083C(arg0);
        } else if ((arg0->unk40[3].unkC | arg0->unk40[4].unkC | arg0->unk40[5].unkC) > 0) {
            gte_SetTransMatrix(&arg0->unk1B0);
            func_801A0600(arg0, &arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unk40[2].unk0);
            gte_SetTransMatrix(&arg0->unk190);
        } else {
            func_801A0730(arg0);
        }
    }
    return arg0->unk2C;
}

#ifdef NON_MATCHING
s32 func_801A12E4(EffectMesh *arg0, func_801A158C_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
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

    gte_func_801A0774(&arg1->unkA0);
    for (i = 0; i < D_801C61DC_COUNT; i++) {
        arg1->unkB0[i] = &arg1->unk40[D_801C61DC[i]];
    }
    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    partCount = *offsets++;
    for (i = 0; i < partCount; i++) {
        cursor = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk10 & (1 << i)) {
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
            gte_SetRotMatrix(&arg1->unk190);
            gte_SetTransMatrix(&arg1->unk190);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_801A0A80(arg1, arg2, arg3, (POLY_FT3 *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A12E4);
#endif

static void func_801A158C(func_801A158C_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 16, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unk190);
    CompMatrix(&D_800F02C8, arg2, &arg0->unk1B0);
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk4 = (SVECTOR *)D_800F085C;
    arg0->unk18 = arg1->unk028.word;
    arg0->unk10 = arg1->unk07C;
    D_800FA5F0 = func_801A12E4(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk10 = -1;
        CompMatrix(&arg0->unk190, &((func_801A158C_unk078 *)arg1->unk078)->unk24, &arg0->unk190);
        CompMatrix(&arg0->unk1B0, &((func_801A158C_unk078 *)arg1->unk078)->unk24, &arg0->unk1B0);
        D_800FA5F0 = func_801A12E4(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800BC420(attach);
    }
}

void func_801A1720(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A1750(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

static void func_801A1784(void) {
    s32 i;

    D_800EF2D0[D_801C62C4].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    for (i = 0; i < 3; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

static void func_801A17EC(void) {
    s32 i;

    D_800EF2D0[D_801C62C4].flags |= BATTLE_SLOT_FLAG_UNK04;
    for (i = 0; i < 3; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

static void func_801A1854(void) {
    s32 i;

    D_800EF2D0[D_801C62C4].flags |= BATTLE_SLOT_FLAG_UNK08;
    for (i = 0; i < 3; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK08;
        }
    }
}

static void func_801A18BC(void) {
    s32 i;

    D_800EF2D0[D_801C62C4].flags &= ~BATTLE_SLOT_FLAG_UNK08;
    for (i = 0; i < 3; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
    }
}

#ifdef NON_MATCHING
s32 func_801A1924(D_801C70FC_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A1924_work *work;
    func_800C71D8_arg1 *curve;
    s32 speed;
    s32 alive;
    s32 count;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_801A1924_work));
    func_800B3960(&D_800EF2D0[D_801C62C4], 40, 0, &work->unk0);
    func_800B3960(&D_800EF2D0[D_801C62C4], 40, 0x1000, &work->unk8);
    work->unk0.vx = work->unk8.vx - work->unk0.vx;
    work->unk0.vy = work->unk8.vy - work->unk0.vy;
    work->unk0.vz = work->unk8.vz - work->unk0.vz;
    VectorNormalSS(&work->unk0, &work->unk0);
    i = arg0->unkC % D_801C7B4C_COUNT;
    D_801C7B4C[i].unk0 = 1;
    D_801C7B4C[i].unk4 = work->unk8;
    D_801C7B4C[i].unkC = work->unk0;
    for (count = 0; count < D_801C7B4C_COUNT; count++) {
        if (D_801C7B4C[i].unk0 == 0) {
            break;
        }
        D_801C7CEC[count] = D_801C7B4C[i].unk4;
        D_801C7D4C[count] = D_801C7B4C[i].unkC;
        i--;
        if (i < 0) {
            i = D_801C7B4C_COUNT - 1;
        }
    }
    prim->anim = &D_801C4270;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR | BATTLE_SPRITE_FLAG_UV_INSET;
    *(s32 *)&prim->colour = 0x483830; // the four colour bytes are written a word at a time
    alive = 0;
    work->unk10 = D_800F02C8;
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (i = 0; i < D_801C711C_COUNT; i++) {
        if (D_801C711C[i].unk0 & D_801C711C_UNK0_FLAG_1) {
            gte_ldv0(&D_801C711C[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801C711C[i].unk6);
            prim->frame = D_801C711C[i].unk4;
            gte_mvlvtr();
            D_801C7110 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801C7110);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801C711C[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801C711C[i].unk0 = 0;
                } else {
                    alive++;
                    D_801C711C[i].unk6 += D_801C711C[i].unk6 >> 5;
                    D_801C711C[i].unk8.vx += D_801C711C[i].unk10.vx;
                    D_801C711C[i].unk8.vy += D_801C711C[i].unk10.vy;
                    D_801C711C[i].unk8.vz += D_801C711C[i].unk10.vz;
                    D_801C711C[i].unk10.vx -= D_801C711C[i].unk10.vx >> 3;
                    D_801C711C[i].unk10.vy -= D_801C711C[i].unk10.vy >> 3;
                    D_801C711C[i].unk10.vz -= D_801C711C[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A1924_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 12 && count >= 2) {
        curve = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(count, D_801C7CEC, curve->unk0);
        for (i = 0; i < 6; i++) {
            func_800C71D8(count, curve, &D_801C7DAC[i], (i << 12) / 5);
        }
        func_800C7134(count, D_801C7D4C, curve->unk0);
        for (i = 0; i < 6; i++) {
            func_800C71D8(count, curve, &D_801C7EAC[i], (i << 12) / 5);
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        for (i = 0; i < 5; i++) {
            for (j = 0; j < D_801C711C_COUNT; j++) {
                if (D_801C711C[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C711C_COUNT) {
                break;
            }
            D_801C711C[j].unk0 = D_801C711C_UNK0_FLAG_1;
            D_801C711C[j].unk4 = 0;
            D_801C711C[j].unk6 = rand() % 896 + 0x280;
            D_801C711C[j].unk8 = D_801C7DAC[i];
            D_801C711C[j].unk8.vx += rand() % 10 - 5;
            D_801C711C[j].unk8.vy += rand() % 10 - 5;
            D_801C711C[j].unk8.vz += rand() % 10 - 5;
            speed = rand() % 15 + 25;
            D_801C711C[j].unk10.vx = (speed * D_801C7EAC[i].vx >> 12) + (rand() % 10 - 5);
            D_801C711C[j].unk10.vy = (speed * D_801C7EAC[i].vy >> 12) + (rand() % 10 - 5);
            D_801C711C[j].unk10.vz = (speed * D_801C7EAC[i].vz >> 12) + (rand() % 10 - 5);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A1924);
#endif

static s32 func_801A218C(D_801C70FC_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *out;
    s32 blend;
    s32 count;
    s32 i;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0x400;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&D_800EF2D0[D_801C62C4].mtx, &m);
    func_800B3960(&D_800EF2D0[D_801C62C4], arg0->unk18, 0, &rot);
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&rot, arg0->unk1C, -arg0->unk1A);
    MulMatrix2(&D_800F02C8, &m);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = &D_801C567C.unk0;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) * 341;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    if (D_801C7FBC != 0) {
        from = D_801C567C.unk8;
        to = D_801C5D0C;
        count = D_801C567C.unk4;
        // D_800F085C is a byte cursor reused here as this pointer type.
        out = (SVECTOR *)D_800F085C;
        blend = (arg0->unkC << 12) / 14;
        for (i = 0; i < count; i++, from++, to++, out++) {
            out->vx = from->vx + ((to->vx - from->vx) * blend >> 12);
            out->vy = from->vy + ((to->vy - from->vy) * blend >> 12);
            out->vz = from->vz + ((to->vz - from->vz) * blend >> 12);

        }
        D_801C7FBC = 0;
    }
    prim->unk04 = (s32 *)D_800F085C;
    D_801C7110 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_801C7110);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C -= arg0->unk1E;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 6;
    arg0->unkC++;
    return (arg0->unkC > 13) * 2;
}

static s32 func_801A24B8(D_801C70FC_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX joint;
    MATRIX *mtx;
    func_801A24B8_work *work;
    func_800C71D8_arg1 *curve;
    POLY_G4 *front;
    POLY_G4 *back;
    s32 fade;
    s32 i;
    s32 count;

    work = func_800B3698(sizeof(func_801A24B8_work));
    rot.vx = 0x400;
    rot.vy = 0;
    rot.vz = 0x800;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 0;
    work->unk30.vx = work->unk30.vy = work->unk30.vz = 0x1A00;
    ScaleMatrix(&m, &work->unk30);
    mtx = &D_800EF2D0[D_801C62C4].unk060.mesh->skeleton->joints[59].mtx;
    CompMatrix(&D_800EF2D0[D_801C62C4].mtx, mtx, &joint);
    MulMatrix2(&joint, &m);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    ApplyMatrixLV(&joint, (VECTOR *)m.t, (VECTOR *)m.t);
    m.t[0] += joint.t[0];
    m.t[1] += joint.t[1];
    m.t[2] += joint.t[2];
    rot.vx = 0;
    rot.vy = 1000;
    rot.vz = -1000;
    ApplyMatrixSV(&m, &rot, &D_801C7FAC);
    D_801C7FAC.vx += m.t[0];
    D_801C7FAC.vy += m.t[1];
    D_801C7FAC.vz += m.t[2];
    rot.vx = 0;
    rot.vy = 6200;
    rot.vz = 600;
    ApplyMatrixSV(&m, &rot, &D_801C7FB4);
    D_801C7FB4.vx += m.t[0];
    D_801C7FB4.vy += m.t[1];
    D_801C7FB4.vz += m.t[2];
    i = arg0->unkC % D_801C7A7C_COUNT;
    D_801C7A7C[i].unk0 = 1;
    D_801C7A7C[i].unk4 = D_801C7FAC;
    D_801C7A7C[i].unkC = D_801C7FB4;
    for (count = 0; count < D_801C7A7C_COUNT; count++) {
        if (D_801C7A7C[i].unk0 == 0) {
            break;
        }
        D_801C7CEC[count] = D_801C7A7C[i].unk4;
        D_801C7D4C[count] = count != 0 ? D_801C7A7C[i].unkC : D_801C7FB4;
        i--;
        if (i < 0) {
            i = D_801C7A7C_COUNT - 1;
        }
    }
    if (count >= 2) {
        curve = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(count, D_801C7CEC, curve->unk0);
        for (i = 0; i < D_801C7DAC_COUNT; i++) {
            func_800C71D8(count, curve, &D_801C7DAC[i], (i << 12) / (D_801C7DAC_COUNT - 1));
        }
        func_800C7134(count, D_801C7D4C, curve->unk0);
        for (i = 0; i < D_801C7DAC_COUNT; i++) {
            func_800C71D8(count, curve, &D_801C7EAC[i], (i << 12) / (D_801C7DAC_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        // The packet pointer is kept as a word.
        front = (POLY_G4 *)D_801C7110;
        work->unk1C = work->unk14 = 0x3A903030;
        back = front + 1;
        for (i = 0; i < D_801C7DAC_COUNT - 2; i++) {
            work->unk10 = work->unk14;
            front->tag = 8 << 24;
            gte_ldv3(&D_801C7DAC[i], &D_801C7DAC[i + 1], &D_801C7EAC[i]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&front->x0, &front->x1, &front->x2);
                gte_ldv0(&D_801C7EAC[i + 1]);
                gte_rtps();
                fade = (i << 12) / (D_801C7DAC_COUNT - 2);
                gte_stsxy(&front->x3);
                gte_avsz4();
                gte_stotz(&work->unk8);
                gte_lddp(fade);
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
        D_801C7110 = (s32)back;
    }
    func_800B36B8(sizeof(func_801A24B8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 19) * 2;
}

static s32 func_801A2BF8(D_801C70FC_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0x8AC;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = 288;
    scale.vx = arg0->unk1C;
    scale.vy = scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801C441C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    SetGeomScreen(288);
    D_801C7110 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_801C7110);
    SetGeomScreen(D_800FA500);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 3;
    arg0->unkC++;
    return (arg0->unkC > 12) * 2;
}

static s32 func_801A2D64(D_801C70FC_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = 288;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801C4DCC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    SetGeomScreen(288);
    D_801C7110 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_801C7110);
    SetGeomScreen(D_800FA500);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 3;
    arg0->unkC++;
    return (arg0->unkC > 8) * 2;
}

s32 func_801A2EC4(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out) {
    SVECTOR offset;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    func_801A2EC4_scratch *scratch;
    MATRIX *mtx;

    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0;
    if (!(slot->flags & BATTLE_SLOT_FLAG_UNK02)) {
        out->vx = slot->pos.vx;
        out->vy = slot->pos.vy;
        out->vz = slot->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_801A2EC4_scratch));
    skeleton = slot->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (id >= EFFECT_SKELETON_UNK_F0) {
        id = skeleton->unk004[id - EFFECT_SKELETON_UNK_F0];
        if (id & EFFECT_SKELETON_FLAG_80) {
            arg2 = ONE;
            id &= ~EFFECT_SKELETON_FLAG_80;
        }
    }
    joint = &joints[id];
    if (joint->unk000 >= 0) {
        offset.vz = (joint->unk002 * arg2) >> 12;
    } else {
        offset.vz = 0; // already zero, but the match needs the store repeated here
    }
    mtx = &joint->mtx;
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    RotTrans(&offset, &scratch->unk20, &scratch->unk30);
    out->vx = scratch->unk20.vx;
    out->vy = scratch->unk20.vy;
    out->vz = scratch->unk20.vz;
    func_800B36B8(sizeof(func_801A2EC4_scratch));
    return 0;
}

void func_801A3020(BattleEffectSlot *arg0, SVECTOR *arg1) {
    SVECTOR top;

    func_801A2EC4(arg0, 0xF0, 0, &top);
    func_801A2EC4(arg0, 0xF1, 0, arg1);
    arg1->vx = (arg1->vx + top.vx) / 2;
    arg1->vy = (arg1->vy + top.vy) / 2;
    arg1->vz = (arg1->vz + top.vz) / 2;
    arg1->pad = arg0->unk024;
}

static s32 func_801A30E0(D_801C70FC_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    s32 black;
    func_801A158C_arg0 *work;
    s32 distance;
    s32 fade;
    s32 colour;

    if (arg0->unkC < 40) {
        D_800EF2D0[arg0->unkE].flags |= BATTLE_SLOT_FLAG_UNK04;
        work = func_800B3698(sizeof(func_801A158C_arg0));
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = arg0->unk18;
        RotMatrixYXZ(&rot, &m);
        work->unk40[0].unk0 = arg0->unk10;
        work->unkA0.vx = 0;
        work->unkA0.vy = -0x1000;
        work->unkA0.vz = 0;
        ApplyMatrixSV(&m, &work->unkA0, &work->unkA0);
        func_801A02A4(&work->unk40[0].unk0, &work->unkA0);
        rot.vx = 0x1000;
        rot.vy = 0;
        rot.vz = 0;
        MulMatrix2(&D_800EF2D0[arg0->unkE].mtx, &m);
        ApplyMatrixSV(&m, &rot, &rot);
        distance = arg0->unk1C;
        if (rot.vy < 0) {
            distance = -distance;
        }
        m = D_800EF2D0[arg0->unkE].mtx;
        m.t[0] += distance * rot.vx >> 12;
        m.t[1] += distance * rot.vy >> 12;
        m.t[2] += distance * rot.vz >> 12;
        if (arg0->unkC >= 32) {
            distance = ONE - rsin((arg0->unkC - 32) << 7);
            fade = distance * 128 >> 12;
            colour = fade | EFFECT_PRIM_CODE(0x32);
            fade = colour | (fade << 8 | fade << 16);
            *(u32 *)&D_800EF2D0[arg0->unkE].unk02C.cv = fade; // the four colour bytes are written a word at a time
            gte_SetFarColor(D_800E3D10.r, D_800E3D10.g, D_800E3D10.b);
            black = 0;
            gte_ldrgb(&black);
            gte_lddp(distance);
            gte_dpcs();
            gte_strgb(&D_800EF2D0[arg0->unkE].unk028);
            D_800EF2D0[arg0->unkE].unk028.cv.cd = 2;
            D_800EF2D0[arg0->unkE].unk7 = 0;
        }
        func_801A158C(work, &D_800EF2D0[arg0->unkE], &m);
        func_800B36B8(sizeof(func_801A158C_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 4) {
        arg0->unk1C += arg0->unk1E * 3;
    } else {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 10;
        if (arg0->unk1E < 2) {
            arg0->unk1E = 2;
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 40) * 2;
}

static s32 func_801A3508(D_801C70FC_Node *arg0) {
    D_801C70FC_Node *task;
    BattleEffectSlot *slot;
    s32 range;
    s32 scale;
    s32 i;

    D_801C7FBC = 1;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 27) {
        task = func_800B2A84(&D_801C70FC, func_801A1924);
        task->unkC = 0;
        for (i = 0; i < D_801C7B4C_COUNT; i++) {
            D_801C7B4C[i].unk0 = 0;
        }
    }
    if (arg0->unkC == 44) {
        task = func_800B2A84(&D_801C70FC, func_801A24B8);
        task->unkC = 0;
        for (i = 0; i < D_801C7A7C_COUNT; i++) {
            D_801C7A7C[i].unk0 = 0;
        }
    }
    if (arg0->unkC == 64) {
        task = func_800B2A84(&D_801C70FC, func_801A2BF8);
        task->unkC = 0;
        task->unk10.vx = -170;
        task->unk10.vy = -50;
        task->unk1C = task->unk1E = 0x700;
        task->unk20 = 0x800;
    }
    if (arg0->unkC == 68) {
        task = func_800B2A84(&D_801C70FC, func_801A2D64);
        task->unkC = 0;
        task->unk10.vx = 0;
        task->unk10.vy = 0;
        task->unk1C = task->unk1E = 0x500;
    }
    if (arg0->unkC == 97) {
        for (i = 0; i < D_801C62BC->anims->unk010; i++) {
            range = D_801C62BC->anims->parts[i].half[0].unk0;
            task = func_800B2A84(&D_801C70FC, func_801A30E0);
            task->unkC = 0;
            task->unkE = range;
            slot = &D_800EF2D0[range];
            func_801A2EC4(slot, 241, 0, &task->unk10);
            scale = slot->unk026;
            range = (rand() % 256 + 128) * scale >> 12;
            task->unk10.vx += rand() % (range * 2) - range;
            task->unk10.vy += rand() % (range * 2) - range;
            task->unk10.vz += rand() % (range * 2) - range;
            task->unk18 = rand() % 1280 - 640;
            task->unk1C = 0;
            if (scale > 0xA00) {
                scale = 0xA00;
            }
            task->unk1E = (rand() % 48 + 48) * scale >> 12;
        }
    }
    if (arg0->unkC == 64) {
        func_801A1750();
        func_801A17EC();
    }
    if (arg0->unkC == 77) {
        func_801A1720();
        func_801A1784();
    }
    if (arg0->unkC == 72) {
        func_800C6D3C(4, 3, 5, 0xFF);
    }
    if (arg0->unkC == 74) {
        func_801A1854();
        D_801C7FC4 = D_800EF2D0[D_801C62C4].pos;
        D_800EF2D0[D_801C62C4].pos.vy += 700;
        D_800EF2D0[D_801C62C4].pos.vz += 4400;
    }
    if (arg0->unkC == 143) {
        func_800C00D8(D_801C62BC->anims->parts, D_801C62BC->anims->unk010);
    }
    if (arg0->unkC == 28) {
        func_800C4764(D_801C5F04, 0, 0x80);
    }
    arg0->unkC++;
    if (arg0->unkC <= 145) {
        return 0;
    }
    D_800EF2D0[D_801C62C4].unk074->unk2C |= 0x40;
    return 2;
}

static s32 func_801A3AA0(D_801C70FC_Node *arg0) {
    s32 done;

    D_801C7110 = (s32)((arg0->unkC & 1) ? D_801C710C + 0x8000 : D_801C710C);
    done = (func_800B2B68(&D_801C70FC) == 0) * 2;
    arg0->unkC++;
    return done;
}
