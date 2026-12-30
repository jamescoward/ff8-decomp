/**
 * @file effect_171.c
 * @brief Poison Gas
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_801A2144.h"
#include "psxsdk/inline_c.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/libc.h"
#include "effect/effect_171.h"

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ RECT unk34;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x44 - 0x40];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ SVECTOR unk4C[4];
    /** 0x6C */ u32 unk6C;
    /** 0x70 */ s32 unk70[4];
    /** 0x80 */ u8 pad80[0x84 - 0x80];
    /** 0x84 */ s32 unk84;
    /** 0x88 */ u32 unk88;
    /** 0x8C */ u32 unk8C;
    /** 0x90 */ MATRIX unk90;
} func_801A0D60_arg0; /* 0xB0 */

static void *func_801A0124(func_801A0D60_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

/** A POLY_FT3 with its own texture window, and one that puts the window back. */
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 window;
    /** 0x08 */ u32 colour;
    /** 0x0C */ s32 xy0;
    /** 0x10 */ u8 u0;
    /** 0x11 */ u8 v0;
    /** 0x12 */ u16 clut;
    /** 0x14 */ s32 xy1;
    /** 0x18 */ u8 u1;
    /** 0x19 */ u8 v1;
    /** 0x1A */ u16 tpage;
    /** 0x1C */ s32 xy2;
    /** 0x20 */ s32 uv2;
    /** 0x24 */ u32 windowEnd;
} func_801A0124_ft3; /* 0x28 */

/** A POLY_FT4 with its own texture window, and one that puts the window back. */
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 window;
    /** 0x08 */ u32 colour;
    /** 0x0C */ s32 xy0;
    /** 0x10 */ u8 u0;
    /** 0x11 */ u8 v0;
    /** 0x12 */ u16 clut;
    /** 0x14 */ s32 xy1;
    /** 0x18 */ u8 u1;
    /** 0x19 */ u8 v1;
    /** 0x1A */ u16 tpage;
    /** 0x1C */ s32 xy2;
    /** 0x20 */ s32 uv2;
    /** 0x24 */ s32 xy3;
    /** 0x28 */ s32 uv3;
    /** 0x2C */ u32 windowEnd;
} func_801A0124_ft4; /* 0x30 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801CE628_Node;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801CF468_Struct;

extern u8 D_801A25E0[];

extern u8 D_801A2694[];

extern BattleSpriteAnim D_801CAEB4;

extern BattleSpriteAnim D_801CB060;

extern s32 D_801CB20C[];

extern u8 D_801CE474[];

extern SVECTOR D_801CE5C8[8];

extern EffectAnimSet *D_801CE608;

extern s32 D_801CE60C;

extern s32 D_801CE610;

#define D_801CE618_COUNT 1

extern D_801CE628_Node D_801CE618[D_801CE618_COUNT];

extern func_800B2A84_List D_801CE628;

#define D_801CF468_COUNT 100

extern D_801CF468_Struct D_801CF468[D_801CF468_COUNT];

extern D_801CF468_Struct D_801CFDC8[D_801CF468_COUNT];

extern s32 D_801CF45C;

extern u8 *D_801CF458;

extern func_800B2A84_List D_801CF448;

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
} D_801CF448_Node; /* 0x24 */

#define D_801CE638_COUNT 100

extern D_801CF448_Node D_801CE638[D_801CE638_COUNT];

static s32 func_801A2130(D_801CF448_Node *arg0);

static s32 func_801A2574(D_801CF448_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801CE628_Node *task;
    D_801CF448_Node *node;
    s32 i;

    D_801CF458 = D_801A2694;
    D_801CE608 = arg0;
    D_801CE60C = arg0->anims->parts->half[0].unk0;
    D_801CE610 = arg0->slot;
    func_800B2A00(&D_801CE628, D_801CE618, sizeof(D_801CE628_Node), D_801CE618_COUNT);
    task = func_800B2A84(&D_801CE628, func_801A2574);
    task->unkC = 0;
    func_800B2A00(&D_801CF448, D_801CE638, sizeof(D_801CF448_Node), D_801CE638_COUNT);
    node = func_800B2A84(&D_801CF448, func_801A2130);
    node->unkC = 0;
    for (i = 0; i < D_801CF468_COUNT; i++) {
        D_801CF468[i].unk0 = 0;
    }
    for (i = 0; i < D_801CF468_COUNT; i++) {
        D_801CFDC8[i].unk0 = 0;
    }
    func_800C3BE0(D_801A25E0);
    func_800BB084(D_801A2694);
    return &D_801CE628;
}

static void *func_801A0124(func_801A0D60_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A0124_ft3 *over3;
    func_801A0124_ft4 *over4;
    s32 depth;
    s32 height = arg0->unk34.h;
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; i++, tri++) {
        gte_ldv3(&verts[tri->idx0 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx1 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
        *(u32 *)&ft3->r0 = arg0->unk0.unk1C.word | EFFECT_PRIM_CODE(0x24);
        *(u32 *)&ft3->u0 = tri->uv0;
        *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
        gte_stflg(&arg0->unk48);
        if (arg0->unk48 & EFFECT_GTE_OUT_OF_RANGE) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk3C);
        if (arg0->unk3C <= 0) {
            continue;
        }
        gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
        gte_avsz3();
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        *(s32 *)&ft3->u2 = *(s32 *)&tri->idx2 >> 16;
        gte_stotz(&arg0->unk44);
        depth = arg0->unk44 >> arg2;
        addPrim(&arg1[depth], ft3);
        if (depth > 0) {
            depth--;
        }
        over3 = (func_801A0124_ft3 *)(ft3 + 1);
        over3->tag = EFFECT_PRIM_TAG(func_801A0124_ft3);
        over3->colour = arg0->unk6C | EFFECT_PRIM_CODE(0x26);
        *(u16 *)&over3->u0 = *(u16 *)&ft3->u0;
        *(u16 *)&over3->u1 = *(u16 *)&ft3->u1;
        over3->uv2 = *(s32 *)&ft3->u2;
        over3->xy0 = *(s32 *)&ft3->x0;
        over3->xy1 = *(s32 *)&ft3->x1;
        over3->xy2 = *(s32 *)&ft3->x2;
        over3->clut = getClut(320, 253);
        over3->tpage = getTPage(1, 1, 576, 256);
        if (arg0->unk84 != 0) {
            arg0->unk70[0] = over3->v0 + arg0->unk84;
            arg0->unk70[1] = over3->v1 + arg0->unk84;
            arg0->unk70[2] = *((u8 *)&over3->uv2 + 1) + arg0->unk84;
            if (arg0->unk70[0] >= 256 || arg0->unk70[1] >= 256 || arg0->unk70[2] >= 256) {
                arg0->unk70[0] -= height;
                arg0->unk70[1] -= height;
                arg0->unk70[2] -= height;
            } else if (arg0->unk70[0] < 0 || arg0->unk70[1] < 0 || arg0->unk70[2] < 0) {
                arg0->unk70[0] += height;
                arg0->unk70[1] += height;
                arg0->unk70[2] += height;
            }
            over3->v0 = arg0->unk70[0];
            over3->v1 = arg0->unk70[1];
            *((u8 *)&over3->uv2 + 1) = arg0->unk70[2];
        }
        over3->window = arg0->unk88;
        over3->windowEnd = arg0->unk8C;
        addPrim(&arg1[depth], over3);
        ft3 = (POLY_FT3 *)(over3 + 1);
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unk0.unk0A; i++, quad++) {
        gte_ldv3(&verts[quad->idx0 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx1 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
        *(u32 *)&ft4->r0 = arg0->unk0.unk1C.word | EFFECT_PRIM_CODE(0x2C);
        *(u32 *)&ft4->u0 = quad->uv0;
        *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
        gte_stflg(&arg0->unk48);
        if (arg0->unk48 & EFFECT_GTE_OUT_OF_RANGE) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk3C);
        if (arg0->unk3C <= 0) {
            continue;
        }
        gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
        gte_ldv0(&verts[quad->idx3 & EFFECT_MESH_INDEX_MASK]);
        gte_rtps();
        depth = *(s32 *)&quad->uv2;
        *(s32 *)&ft4->u2 = depth;
        *(s32 *)&ft4->u3 = depth >> 16;
        gte_stsxy(&ft4->x3);
        gte_avsz4();
        gte_stotz(&arg0->unk44);
        depth = arg0->unk44 >> arg2;
        addPrim(&arg1[depth], ft4);
        if (depth > 0) {
            depth--;
        }
        over4 = (func_801A0124_ft4 *)(ft4 + 1);
        over4->tag = EFFECT_PRIM_TAG(func_801A0124_ft4);
        over4->colour = arg0->unk6C | EFFECT_PRIM_CODE(0x2E);
        *(u16 *)&over4->u0 = *(u16 *)&ft4->u0;
        *(u16 *)&over4->u1 = *(u16 *)&ft4->u1;
        over4->uv2 = *(s32 *)&ft4->u2;
        over4->uv3 = *(s32 *)&ft4->u3;
        over4->xy0 = *(s32 *)&ft4->x0;
        over4->xy1 = *(s32 *)&ft4->x1;
        over4->xy2 = *(s32 *)&ft4->x2;
        over4->xy3 = *(s32 *)&ft4->x3;
        over4->clut = getClut(320, 253);
        over4->tpage = getTPage(1, 1, 576, 256);
        if (arg0->unk84 != 0) {
            arg0->unk70[0] = over4->v0 + arg0->unk84;
            arg0->unk70[1] = over4->v1 + arg0->unk84;
            arg0->unk70[2] = *((u8 *)&over4->uv2 + 1) + arg0->unk84;
            arg0->unk70[3] = *((u8 *)&over4->uv3 + 1) + arg0->unk84;
            if (arg0->unk70[0] >= 256 || arg0->unk70[1] >= 256 || arg0->unk70[2] >= 256 || arg0->unk70[3] >= 256) {
                arg0->unk70[0] -= height;
                arg0->unk70[1] -= height;
                arg0->unk70[2] -= height;
                arg0->unk70[3] -= height;
            } else if (arg0->unk70[0] < 0 || arg0->unk70[1] < 0 || arg0->unk70[2] < 0 || arg0->unk70[3] < 0) {
                arg0->unk70[0] += height;
                arg0->unk70[1] += height;
                arg0->unk70[2] += height;
                arg0->unk70[3] += height;
            }
            over4->v0 = arg0->unk70[0];
            over4->v1 = arg0->unk70[1];
            *((u8 *)&over4->uv2 + 1) = arg0->unk70[2];
            *((u8 *)&over4->uv3 + 1) = arg0->unk70[3];
        }
        over4->window = arg0->unk88;
        over4->windowEnd = arg0->unk8C;
        addPrim(&arg1[depth], over4);
        ft4 = (POLY_FT4 *)(over4 + 1);
    }
    return ft4;
}

void *func_801A0848(func_801A0D60_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    s32 uv23;
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; tri++, i++) {
        gte_ldv3(&verts[tri->idx0 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx1 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
        *(u32 *)&ft3->r0 = EFFECT_PRIM_CODE(0x24) | 0x808080;
        *(u32 *)&ft3->u0 = tri->uv0;
        *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
        gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
        gte_avsz3();
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        *(s32 *)&ft3->u2 = *(s32 *)&tri->idx2 >> 16;
        gte_stotz(&arg0->unk44);
        addPrim(&arg1[arg0->unk44 >> arg2], ft3);
        ft3++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unk0.unk0A; quad++, i++) {
        gte_ldv3(&verts[quad->idx0 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx1 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
        *(u32 *)&ft4->r0 = EFFECT_PRIM_CODE(0x2C) | 0x808080;
        *(u32 *)&ft4->u0 = quad->uv0;
        *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
        gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
        gte_ldv0(&verts[quad->idx3 & EFFECT_MESH_INDEX_MASK]);
        gte_rtps();
        uv23 = *(s32 *)&quad->uv2;
        *(s32 *)&ft4->u2 = uv23;
        *(s32 *)&ft4->u3 = uv23 >> 16;
        gte_stsxy(&ft4->x3);
        gte_avsz4();
        gte_stotz(&arg0->unk44);
        addPrim(&arg1[arg0->unk44 >> arg2], ft4);
        ft4++;
    }
    return ft4;
}

static s32 func_801A0B14(EffectMesh *arg0, func_801A0D60_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    u32 *offsets;
    EffectJoint *joints;
    MATRIX *mtx;
    s32 count;
    s16 *stream;
    SVECTOR *out;
    s32 i;
    s32 j;
    s32 jointCount;
    s32 n;

    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    count = *offsets++;
    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk0.unk20 & (1 << i)) {
            jointCount = *stream++;

            out = (SVECTOR *)arg1->unk0.unk04;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                n = *stream++;

                while (n > 0) {
                    gte_func_801A2144_ld(stream);
                    stream += 3;
                    gte_rt();
                    n--;
                    gte_func_801A2144_st(out);
                    out++;
                }
            }

            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk0.unk08 = *stream++;
            arg1->unk0.unk0A = *stream++;
            arg1->unk0.unk0C = *stream++;
            arg1->unk0.unk0E = *stream++;
            stream += 2;
            arg1->unk0.unk00 = stream;
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);

            arg4 = (s32)func_801A0124(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}

static void func_801A0D60(func_801A0D60_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach;
    RECT window;

    window.x = window.y = 0;
    window.w = window.h = 0;
    arg0->unk88 = _get_tw(&arg0->unk34);
    arg0->unk8C = _get_tw(&window);
    arg0->unk84 = arg0->unk30 % arg0->unk34.h;
    attach = &arg1->unk060;
    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 0x10, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unk90);
    func_800BD1B4(attach, &arg1->mtx);
    arg0->unk0.unk18 = 320;
    arg0->unk0.unk14 = 0;
    arg0->unk0.unk16 = 0;
    arg0->unk0.unk1A = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk0.unk04 = (func_800BB368_out *)D_800F085C;
    arg0->unk0.unk1C.word = arg1->unk028.word;
    arg0->unk0.unk20 = arg1->unk07C;
    arg0->unk0.unk28 = arg0->unk0.unk29 = arg0->unk0.unk2A = arg1->unk7;
    arg0->unk0.unk10 = D_800FA4FC;
    D_800FA5F0 = func_801A0B14(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg0->unk90);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &arg0->unk0, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(attach);
    }
}

static s32 func_801A0FF4(D_801CF448_Node *arg0) {
    func_801A0D60_arg0 *work;
    s32 fade;

    if (arg0->unkC < 24) {
        if (arg0->unkC < 4) {
            fade = arg0->unkC << 5;
        } else if (arg0->unkC < 16) {
            fade = 128;
        } else {
            fade = 128 - ((arg0->unkC - 16) << 4);
        }
        fade |= fade << 16 | fade << 8;
        work = func_800B3698(sizeof(func_801A0D60_arg0));
        work->unk6C = fade;
        work->unk34.x = 0;
        work->unk34.y = 0;
        work->unk34.w = 128;
        work->unk34.h = 128;
        work->unk2C = 0;
        work->unk30 = arg0->unkC * 4;
        D_800EF2D0[D_801CE610].flags |= BATTLE_SLOT_FLAG_UNK04;
        func_801A0D60(work, &D_800EF2D0[D_801CE610]);
        func_800B36B8(sizeof(func_801A0D60_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 24) {
        return 0;
    }
    D_800EF2D0[D_801CE610].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[D_801CE610].flags |= arg0->unk1A;
    return 2;
}

static s32 func_801A1160(D_801CF448_Node *arg0) {
    SVECTOR from;
    SVECTOR to;
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 amount;
    s32 alive;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801CB060;
    prim->flags = 0;
    for (i = 0; i < D_801CF468_COUNT; i++) {
        if (D_801CF468[i].unk0 & arg0->unkE) {
            prim->frame = D_801CF468[i].unk4 >> 1;
            func_800C96E4(&D_801CF468[i].unk8, D_801CF468[i].unk6, -(D_801CF468[i].unk6 >> 4));
            D_801CF45C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801CF45C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CF468[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801CF468[i].unk0 = 0;
                } else {
                    alive++;
                    D_801CF468[i].unk6 += D_801CF468[i].unk6 >> 5;
                    D_801CF468[i].unk8.vx += D_801CF468[i].unk10.vx;
                    D_801CF468[i].unk8.vy += D_801CF468[i].unk10.vy;
                    D_801CF468[i].unk8.vz += D_801CF468[i].unk10.vz;
                    D_801CF468[i].unk10.vx -= D_801CF468[i].unk10.vx >> 5;
                    D_801CF468[i].unk10.vy -= D_801CF468[i].unk10.vy >> 5;
                    D_801CF468[i].unk10.vz -= D_801CF468[i].unk10.vz >> 5;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 17) {
        ApplyMatrixSV(&D_800EF2D0[D_801CE610].mtx, &D_801CE5C8[arg0->unk18], &from);
        to = D_801CE5C8[arg0->unk18 + 1];
        to.vx += arg0->unkC * (to.vx / 32);
        to.vz += arg0->unkC * (to.vz / 10);
        ApplyMatrixSV(&D_800EF2D0[D_801CE610].mtx, &to, &to);
        from.vx += arg0->unk10.vx;
        from.vy += arg0->unk10.vy;
        from.vz += arg0->unk10.vz;
        to.vx += arg0->unk10.vx;
        to.vy += arg0->unk10.vy;
        to.vz += arg0->unk10.vz;
        dir.vx = to.vx - from.vx;
        dir.vy = to.vy - from.vy;
        dir.vz = to.vz - from.vz;
        VectorNormal(&dir, &dir);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801CF468_COUNT; j++) {
                if (D_801CF468[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801CF468_COUNT) {
                break;
            }
            D_801CF468[j].unk0 = arg0->unkE;
            D_801CF468[j].unk4 = 0;
            D_801CF468[j].unk6 = rand() % 1024 + 0x680;
            D_801CF468[j].unk8 = from;
            amount = rand() % 95 + 40;
            D_801CF468[j].unk10.vx = (amount * dir.vx >> 12) + (rand() % 40 - 20);
            D_801CF468[j].unk10.vy = (amount * dir.vy >> 12) + (rand() % 40 - 20);
            D_801CF468[j].unk10.vz = (amount * dir.vz >> 12) + (rand() % 40 - 20);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1720(D_801CF448_Node *arg0) {
    SVECTOR from;
    SVECTOR to;
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 amount;
    s32 alive;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801CB060;
    prim->flags = 0;
    for (i = 0; i < D_801CF468_COUNT; i++) {
        if (D_801CFDC8[i].unk0 & arg0->unkE) {
            prim->frame = D_801CFDC8[i].unk4;
            func_800C96E4(&D_801CFDC8[i].unk8, D_801CFDC8[i].unk6, -(D_801CFDC8[i].unk6 >> 4));
            D_801CF45C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801CF45C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CFDC8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801CFDC8[i].unk0 = 0;
                } else {
                    alive++;
                    D_801CFDC8[i].unk6 += D_801CFDC8[i].unk6 >> 5;
                    D_801CFDC8[i].unk8.vx += D_801CFDC8[i].unk10.vx;
                    D_801CFDC8[i].unk8.vy += D_801CFDC8[i].unk10.vy;
                    D_801CFDC8[i].unk8.vz += D_801CFDC8[i].unk10.vz;
                    D_801CFDC8[i].unk10.vx -= D_801CFDC8[i].unk10.vx >> 5;
                    D_801CFDC8[i].unk10.vy -= D_801CFDC8[i].unk10.vy >> 5;
                    D_801CFDC8[i].unk10.vz -= D_801CFDC8[i].unk10.vz >> 5;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 17) {
        ApplyMatrixSV(&D_800EF2D0[D_801CE610].mtx, &D_801CE5C8[arg0->unk18], &from);
        ApplyMatrixSV(&D_800EF2D0[D_801CE610].mtx, &D_801CE5C8[arg0->unk18 + 1], &to);
        from.vx += arg0->unk10.vx;
        from.vy += arg0->unk10.vy;
        from.vz += arg0->unk10.vz;
        to.vx += arg0->unk10.vx;
        to.vy += arg0->unk10.vy;
        to.vz += arg0->unk10.vz;
        dir.vx = to.vx - from.vx;
        dir.vy = to.vy - from.vy;
        dir.vz = to.vz - from.vz;
        VectorNormal(&dir, &dir);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801CF468_COUNT; j++) {
                if (D_801CFDC8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801CF468_COUNT) {
                break;
            }
            D_801CFDC8[j].unk0 = arg0->unkE;
            D_801CFDC8[j].unk4 = 0;
            D_801CFDC8[j].unk6 = rand() % 1024 + 0x680;
            D_801CFDC8[j].unk8 = from;
            amount = rand() % 95 + 40;
            D_801CFDC8[j].unk10.vx = (amount * dir.vx >> 12) + (rand() % 80 - 40);
            D_801CFDC8[j].unk10.vy = (amount * dir.vy >> 12) + (rand() % 60 - 30);
            D_801CFDC8[j].unk10.vz = (amount * dir.vz >> 12) + (rand() % 80 - 40);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1C54(D_801CF448_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = arg0->unk18;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = 0;
    m.t[2] = D_800FA500;
    scale.vx = arg0->unk1C + (arg0->unk1C >> 1);
    scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CB20C;
    prim->depth = 0x800;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    if (arg0->unkC < 12) {
        prim->depth += 0x800 - arg0->unkC * 170;
    } else if (arg0->unkC >= 42) {
        prim->depth += (arg0->unkC - 42) * 170;
    }
    D_801CF45C = func_800CBC68(prim, D_800FA5E8->ot, 4, D_801CF45C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vx += arg0->unk10.pad;
    arg0->unk18 += arg0->unk1A;
    arg0->unkC++;
    return (arg0->unkC > 53) * 2;
}

static s32 func_801A1E0C(D_801CF448_Node *arg0) {
    BattleSpritePrim *prim;
    s32 alive;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801CAEB4;
    prim->flags = 0;
    for (i = 0; i < D_801CF468_COUNT; i++) {
        if (D_801CF468[i].unk0 & arg0->unkE) {
            prim->frame = D_801CF468[i].unk4;
            func_800C96E4(&D_801CF468[i].unk8, D_801CF468[i].unk6, -(D_801CF468[i].unk6 >> 4));
            D_801CF45C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801CF45C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CF468[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801CF468[i].unk0 = 0;
                } else {
                    alive++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 14) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801CF468_COUNT; j++) {
                if (D_801CF468[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801CF468_COUNT) {
                break;
            }
            D_801CF468[j].unk0 = arg0->unkE;
            D_801CF468[j].unk4 = 0;
            D_801CF468[j].unk6 = rand() % 2304 + 0x300;
            D_801CF468[j].unk8 = arg0->unk10;
            D_801CF468[j].unk8.vx += rand() % 1000 - 500;
            D_801CF468[j].unk8.vy += rand() % 1000 - 500;
            D_801CF468[j].unk8.vz += rand() % 1000 - 500;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A2130(D_801CF448_Node *arg0) {
    D_801CF448_Node *task;
    s32 i;
    s32 slot;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801CF448, func_801A0FF4);
        task->unkC = 0;
        task->unk1A = D_800EF2D0[D_801CE610].flags & BATTLE_SLOT_FLAG_UNK04;
    }
    if (arg0->unkC == 1) {
        func_800B3960(&D_800EF2D0[D_801CE610], 241, 0, &arg0->unk10);
        task = func_800B2A84(&D_801CF448, func_801A1160);
        task->unkC = 0;
        task->unkE = 1;
        task->unk10 = arg0->unk10;
        task->unk18 = 0;
        task = func_800B2A84(&D_801CF448, func_801A1160);
        task->unkC = 0;
        task->unkE = 2;
        task->unk10 = arg0->unk10;
        task->unk18 = 2;
        task = func_800B2A84(&D_801CF448, func_801A1720);
        task->unkC = 0;
        task->unkE = 1;
        task->unk10 = arg0->unk10;
        task->unk18 = 4;
        task = func_800B2A84(&D_801CF448, func_801A1720);
        task->unkC = 0;
        task->unkE = 2;
        task->unk10 = arg0->unk10;
        task->unk18 = 6;
    }
    if (arg0->unkC == 8) {
        task = func_800B2A84(&D_801CF448, func_801A1C54);
        task->unkC = 0;
        task->unk10.vx = -400;
        task->unk10.pad = 10;
        task->unk1C = 0xB00;
        task->unk18 = rand() % 4096;
        task->unk1A = 30;
        task = func_800B2A84(&D_801CF448, func_801A1C54);
        task->unkC = 0;
        task->unk10.vx = -400;
        task->unk10.pad = 6;
        task->unk1C = 0xB00;
        task->unk18 = rand() % 4096;
        task->unk1A = 15;
    }
    if (arg0->unkC == 27) {
        for (i = 0; i < D_801CE608->anims->unk010; i++) {
            slot = D_801CE608->anims->parts[i].half[0].unk0;
            task = func_800B2A84(&D_801CF448, func_801A1E0C);
            task->unkC = 0;
            task->unkE = 4 << i;
            func_800B3960(&D_800EF2D0[slot], 241, 0, &task->unk10);
        }
    }
    if (arg0->unkC == 30) {
        func_800C00D8(D_801CE608->anims->parts, D_801CE608->anims->unk010);
    }
    if (arg0->unkC <= 16) {
        func_800C6DB4(arg0->unkC << 7, 0);
    } else if (arg0->unkC >= 42) {
        func_800C6DB4(0x800 - ((arg0->unkC - 42) << 8), 0);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801CE474, 0, 0x80);
    }
    arg0->unkC++;
    if (arg0->unkC <= 50) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_801A2574(D_801CF448_Node *arg0) {
    s32 done;

    D_801CF45C = (s32)((arg0->unkC & 1) ? D_801CF458 + 0xC000 : D_801CF458);
    done = (func_800B2B68(&D_801CF448) == 0) * 2;
    arg0->unkC++;
    return done;
}
