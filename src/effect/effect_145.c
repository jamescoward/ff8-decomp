/**
 * @file effect_145.c
 * @brief Sleep
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_801A0138.h"
#include "effect/gte_func_801A119C.h"
#include "effect/gte_func_801A187C.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

#define D_801CD880_COUNT 3
#define D_801CD880_ENTRIES 3
#define D_801CD8F0_ROWS 6
#define D_801CDB80_COUNT 40

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u16 unkC;
} func_801A32DC_arg0;

#define FUNC_801A32DC_ARG0_UNKC_FLAG_1 0x1

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_801A296C_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
} D_801CDB80_entry;

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ u8 pad2C[0x48 - 0x2C];
    /** 0x48 */ s32 unk48;
    /** 0x4C */ u8 pad4C[0x50 - 0x4C];
    /** 0x50 */ s32 unk50;
    /** 0x54 */ u8 pad54[0x58 - 0x54];
    /** 0x58 */ SVECTOR unk58[4];
    /** 0x78 */ VECTOR unk78;
    /** 0x88 */ VECTOR unk88;
    /** 0x98 */ u8 pad98[0xA8 - 0x98];
    /** 0xA8 */ VECTOR unkA8;
    /** 0xB8 */ CVECTOR unkB8;
    /** 0xBC */ MATRIX unkBC;
} func_801A1440_arg0; /* 0xDC */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} D_801CD880_Entry;

extern u8 *D_800F085C; // bc_object10.h declares battle's own func_801A0000, which clashes with the function here
extern u8 D_801A3358[];
extern u8 D_801A3B94[];
extern BattleSpriteAnim D_801BBFB4;
extern BattleSpriteAnim D_801BC0D8;
extern EffectAnimSet *D_801BCA20;
extern s32 D_801BCA24;
extern s32 D_801BCA28;
extern func_801A32DC_arg0 D_801BCA30;
extern func_800B2A84_List D_801BCA40;
extern func_801A296C_arg0 D_801BCA50[100];
extern func_800B2A84_List D_801BD860;
extern u8 D_801BD870[2][0x8000];
extern void *D_801CD870;
extern D_801CD880_Entry D_801CD880[D_801CD880_COUNT][D_801CD880_ENTRIES];
extern D_801CD880_Entry D_801CD8F0[D_801CD880_COUNT][D_801CD8F0_ROWS][D_801CD880_ENTRIES];
extern D_801CDB80_entry D_801CDB80[D_801CDB80_COUNT];
extern s32 D_801BC430[];
extern u8 D_801BC8C8[];

s32 func_801A119C(EffectMesh *arg0, func_801A1440_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
s32 func_801A296C(func_801A296C_arg0 *arg0);

static void *func_801A0000(EffectAnimSet *arg0);
static void func_801A1440(func_801A1440_arg0 *arg0, BattleEffectSlot *arg1);
static s32 func_801A15D4(func_801A296C_arg0 *arg0);
static void func_801A31AC(void);
static s32 func_801A32DC(func_801A32DC_arg0 *arg0);

static void *func_801A0000(EffectAnimSet *arg0) {
    func_801A32DC_arg0 *task;
    func_801A296C_arg0 *child;
    s32 i;

    D_801BCA20 = arg0;
    D_801BCA24 = arg0->anims->parts->half[0].unk0;
    D_801BCA28 = arg0->slot;
    func_800B2A00(&D_801BCA40, &D_801BCA30, sizeof(D_801BCA30), 1);
    task = func_800B2A84(&D_801BCA40, func_801A32DC);
    task->unkC = 0;
    func_800B2A00(&D_801BD860, D_801BCA50, sizeof(D_801BCA50[0]), 100);
    child = func_800B2A84(&D_801BD860, func_801A296C);
    child->unkC = 0;
    child->unkE = 0;
    child->unk20 = D_801BCA20->anims->parts->half[0].unk0;
    for (i = 0; i < D_801CDB80_COUNT; i++) {
        D_801CDB80[i].unk0 = -1;
    }
    if (!(D_801BCA20->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A3358);
        func_800BB084(D_801A3B94);
    }
    return &D_801BCA40;
}

static void *func_801A0138(func_801A1440_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    POLY_G3 *g3;
    POLY_G4 *g4;
    u32 *ot;
    u32 *quadOt;
    u32 uv1;
    u32 code;
    s32 depth;
    s32 near;
    s32 x;
    s32 y;
    s32 z;
    s32 dot;
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; i++, tri++) {
        arg0->unk58[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk58[0], &arg0->unk58[1], &arg0->unk58[2]);
        gte_rtpt();
        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
        uv1 = *(u32 *)&tri->uv1;
        code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x24);
        *(u32 *)&ft3->r0 = arg0->unk0.unk1C.word | code;
        *(u32 *)&ft3->u0 = tri->uv0;
        *(u32 *)&ft3->u1 = uv1 & 0x1FFFFFF;
        gte_nclip();
        gte_stopz(&arg0->unk48);
        if (arg0->unk48 <= 0) {
            continue;
        }
        gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
        gte_avsz3();
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        *(s32 *)&ft3->u2 = *(s32 *)&tri->idx2 >> 16;
        gte_stotz(&arg0->unk50);
        depth = arg0->unk50 >> arg2;
        // Added as words: the match needs the offset first. Pointers are 32 bits wide here.
        ot = (u32 *)((u32)(depth * 4) + (u32)arg1);
        addPrim(ot, ft3);
        gte_func_801A0138_nt(&arg0->unk58[0], &arg0->unk58[1], &arg0->unk58[2], &arg0->unkA8);
        gte_mvmva(1, 1, 3, 3, 0);
        ft3++;
        // From here on depth holds a bit for each corner that is near enough to be lit.
        depth = 0;
        gte_stlvnl(&arg0->unk78);
        gte_func_801A0138_stbk(&arg0->unk88);
        near = (arg0->unk78.vx >> 8) + arg0->unk88.vx;
        if (near < arg0->unkA8.pad) {
            depth = 1;
            arg0->unk58[0].pad = ONE - near * ONE / arg0->unkA8.pad;
        }
        near = (arg0->unk78.vy >> 8) + arg0->unk88.vy;
        if (near < arg0->unkA8.pad) {
            depth |= 2;
            arg0->unk58[1].pad = ONE - near * ONE / arg0->unkA8.pad;
        }
        near = (arg0->unk78.vz >> 8) + arg0->unk88.vz;
        if (near < arg0->unkA8.pad) {
            depth |= 4;
            arg0->unk58[2].pad = ONE - near * ONE / arg0->unkA8.pad;
        }
        gte_func_801A0138_ldrot();
        if (depth != 0) {
            g3 = (POLY_G3 *)ft3;
            g3->tag = EFFECT_PRIM_TAG(POLY_G3);
            *(u32 *)&g3->r0 = EFFECT_PRIM_CODE(0x32);
            gte_stsxy3(&g3->x0, &g3->x1, &g3->x2);
            gte_ldrgb(&g3->r0);
            gte_func_801A187C(&arg0->unk58[0].pad);
            gte_dpcs();
            gte_strgb(&g3->r0);
            gte_func_801A187C(&arg0->unk58[1].pad);
            gte_dpcs();
            gte_strgb(&g3->r1);
            gte_func_801A187C(&arg0->unk58[2].pad);
            gte_dpcs();
            gte_strgb(&g3->r2);
            addPrim(ot - 1, g3);
            ft3 = (POLY_FT3 *)(g3 + 1);
        }
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unk0.unk0A; i++, quad++) {
        arg0->unk58[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk58[0], &arg0->unk58[1], &arg0->unk58[2]);
        gte_rtpt();
        arg0->unk58[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
        uv1 = *(u32 *)&quad->uv1;
        code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x2C);
        *(u32 *)&ft4->r0 = arg0->unk0.unk1C.word | code;
        *(u32 *)&ft4->u0 = quad->uv0;
        *(u32 *)&ft4->u1 = uv1 & 0x1FFFFFF;
        gte_nclip();
        gte_stopz(&arg0->unk48);
        if (arg0->unk48 <= 0) {
            continue;
        }
        gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
        gte_ldv0(&arg0->unk58[3]);
        gte_rtps();
        near = *(s32 *)&quad->uv2;
        *(s32 *)&ft4->u2 = near;
        *(s32 *)&ft4->u3 = near >> 16;
        gte_stsxy(&ft4->x3);
        gte_avsz4();
        gte_stotz(&arg0->unk50);
        depth = arg0->unk50 >> arg2;
        quadOt = (u32 *)((u32)(depth * 4) + (u32)arg1);
        addPrim(quadOt, ft4);
        gte_func_801A0138_nq(&arg0->unk58[0], &arg0->unk58[1], &arg0->unk58[2], &arg0->unkA8);
        gte_mvmva(1, 1, 3, 3, 0);
        arg0->unk58[3].vx -= arg0->unkA8.vx;
        arg0->unk58[3].vy -= arg0->unkA8.vy;
        arg0->unk58[3].vz -= arg0->unkA8.vz;
        depth = 0;
        gte_stlvnl(&arg0->unk78);
        gte_func_801A0138_stbk(&arg0->unk88);
        near = (arg0->unk78.vx >> 8) + arg0->unk88.vx;
        if (near < arg0->unkA8.pad) {
            depth = 1;
            arg0->unk58[0].pad = ONE - near * ONE / arg0->unkA8.pad;
        }
        near = (arg0->unk78.vy >> 8) + arg0->unk88.vy;
        if (near < arg0->unkA8.pad) {
            depth |= 2;
            arg0->unk58[1].pad = ONE - near * ONE / arg0->unkA8.pad;
        }
        near = (arg0->unk78.vz >> 8) + arg0->unk88.vz;
        if (near < arg0->unkA8.pad) {
            depth |= 4;
            arg0->unk58[2].pad = ONE - near * ONE / arg0->unkA8.pad;
        }
        x = arg0->unk58[3].vx * arg0->unk58[0].vx;
        y = arg0->unk58[3].vy * arg0->unk58[0].vy;
        z = arg0->unk58[3].vz * arg0->unk58[0].vz;
        dot = (x + y + z) >> 8;
        near = arg0->unk58[3].vx * arg0->unk58[3].vx + arg0->unk58[3].vy * arg0->unk58[3].vy + arg0->unk58[3].vz * arg0->unk58[3].vz + dot;
        if (near < arg0->unkA8.pad) {
            depth |= 8;
            arg0->unk58[3].pad = ONE - near * ONE / arg0->unkA8.pad;
        }
        gte_func_801A0138_ldrot();
        if (depth != 0) {
            g4 = (POLY_G4 *)(ft4 + 1);
            g4->tag = EFFECT_PRIM_TAG(POLY_G4);
            *(u32 *)&g4->r0 = EFFECT_PRIM_CODE(0x3A);
            *(s32 *)&g4->x0 = *(s32 *)&ft4->x0;
            gte_stsxy3(&g4->x1, &g4->x2, &g4->x3);
            gte_ldrgb(&g4->r0);
            gte_func_801A187C(&arg0->unk58[0].pad);
            gte_dpcs();
            gte_strgb(&g4->r0);
            gte_func_801A187C(&arg0->unk58[1].pad);
            gte_dpcs();
            gte_strgb(&g4->r1);
            gte_func_801A187C(&arg0->unk58[2].pad);
            gte_dpcs();
            gte_strgb(&g4->r2);
            gte_func_801A187C(&arg0->unk58[3].pad);
            gte_dpcs();
            gte_strgb(&g4->r3);
            addPrim(quadOt - 1, g4);
            g4++;
            ft4 = (POLY_FT4 *)g4;
        } else {
            ft4++;
        }
    }
    return ft4;
}

void *func_801A0ED0(func_801A1440_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        gte_stotz(&arg0->unk50);
        addPrim(&arg1[arg0->unk50 >> arg2], ft3);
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
        gte_stotz(&arg0->unk50);
        addPrim(&arg1[arg0->unk50 >> arg2], ft4);
        ft4++;
    }
    return ft4;
}

s32 func_801A119C(EffectMesh *arg0, func_801A1440_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    u32 *offsets;
    EffectJoint *joints;
    MATRIX *mtx;
    s32 count;
    s16 *stream;
    SVECTOR *out;
    s32 i;
    s32 j;
    s32 jointCount;

    gte_func_801A119C_ldcm(&D_800F02C8);
    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    count = *offsets++;
    gte_SetFarColor(arg1->unkB8.r, arg1->unkB8.g, arg1->unkB8.b);
    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk0.unk20 & (1 << i)) {
            jointCount = *stream++;
            // The buffer func_800BB1B4 fills with screen points holds rotated vertices here.
            out = (SVECTOR *)arg1->unk0.unk04;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                gte_func_801A119C_rt(stream, out);
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk0.unk08 = *stream++;
            arg1->unk0.unk0A = *stream++;
            arg1->unk0.unk0C = *stream++;
            arg1->unk0.unk0E = *stream++;
            stream += 2;
            arg1->unk0.unk00 = stream;
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_801A0138(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}

static void func_801A1440(func_801A1440_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 0x10, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unkBC);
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
    D_800FA5F0 = func_801A119C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg0->unkBC);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &arg0->unk0, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(attach);
    }
}

static s32 func_801A15D4(func_801A296C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk20, -(arg0->unk20 >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801CD870;
    prim->anim = &D_801BBFB4;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk10.vx += arg0->unk18.vx;
        arg0->unk18.vx -= arg0->unk18.vx >> 5;
        arg0->unk10.vy += arg0->unk18.vy;
        arg0->unk18.vy -= arg0->unk18.vy >> 5;
        arg0->unk10.vz += arg0->unk18.vz;
        arg0->unk18.vz -= arg0->unk18.vz >> 5;
        arg0->unk20 -= 48;
        return ++arg0->unkC > 8 ? 2 : 0;
    }
    return 0;
}

static s32 func_801A174C(func_801A296C_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR pos;
    MATRIX m;
    MATRIX m2;
    VECTOR scale;
    BattleEffectPrim *prim;
    func_801A296C_arg0 *puff;
    s32 i;
    s32 k;

    rot.vx = 0;
    rot.vy = arg0->unk22;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    pos.vx = m.t[0];
    pos.vy = m.t[1];
    pos.vz = m.t[2];
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801BC430;
    prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
    prim->flags = 0;
    if (arg0->unkC >= 14) {
        prim->depth = (arg0->unkC - 14) << 10;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801CD870 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CD870);
    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    k = arg0->unkC - 1;
    if (k < 0) {
        k = 0;
    } else {
        k %= D_801CD880_ENTRIES;
    }
    for (i = 0; i < D_801CD880_ENTRIES; i++) {
        if (D_801CD8F0[arg0->unkE][arg0->unk10.pad][k].unk0 == 0) {
            break;
        }
        rot.vx = 0;
        rot.vy = D_801CD8F0[arg0->unkE][arg0->unk10.pad][k].unk4.pad;
        rot.vz = 0;
        RotMatrix(&rot, &m);
        m.t[0] = D_801CD8F0[arg0->unkE][arg0->unk10.pad][k].unk4.vx;
        m.t[1] = D_801CD8F0[arg0->unkE][arg0->unk10.pad][k].unk4.vy;
        m.t[2] = D_801CD8F0[arg0->unkE][arg0->unk10.pad][k].unk4.vz;
        k--;
        scale.vx = scale.vy = scale.vz = arg0->unk20;
        ScaleMatrix(&m, &scale);
        CompMatrix(&D_800F02C8, &m, &m2);
        SetRotMatrix(&m2);
        SetTransMatrix(&m2);
        prim->depth = (i << 9) + 0x580;
        D_801CD870 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CD870);
        if (k < 0) {
            k = D_801CD880_ENTRIES - 1;
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    k = arg0->unkC % D_801CD880_ENTRIES;
    D_801CD8F0[arg0->unkE][arg0->unk10.pad][k].unk0 = 1;
    D_801CD8F0[arg0->unkE][arg0->unk10.pad][k].unk4 = pos;
    D_801CD8F0[arg0->unkE][arg0->unk10.pad][k].unk4.pad = arg0->unk22;
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk18.vx -= arg0->unk18.vx >> 6;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk18.vy += arg0->unk18.pad;
    arg0->unk18.pad += arg0->unk18.pad >> 5;
    if (arg0->unk10.vy > 0) {
        arg0->unk10.vy = 0;
        arg0->unk18.vy = -(rand() % 80 + 130);
        arg0->unk18.pad = rand() % 60 + 50;
        arg0->unk22 += rand() % 2048;
    }
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unk18.vz -= arg0->unk18.vz >> 6;
    if (arg0->unkC >= 2 && arg0->unkC < 19) {
        for (k = 0; k < 1; k++) {
            puff = func_800B2A84(&D_801BD860, func_801A15D4);
            puff->unkC = 0;
            puff->unkE = k + rand() % 3;
            puff->unk10 = pos;
            puff->unk10.vx += rand() % 280 - 140;
            puff->unk10.vy += rand() % 280 - 93;
            puff->unk10.vz += rand() % 280 - 140;
            puff->unk18.vx = rand() % 100 - 50;
            puff->unk18.vy = rand() % 60 - 10;
            puff->unk18.vz = rand() % 100 - 50;
            puff->unk20 = rand() % 1536 + 0xA00;
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 17) * 2;
}

static s32 func_801A1FCC(func_801A296C_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR dir;
    SVECTOR pos;
    MATRIX m;
    MATRIX m2;
    VECTOR scale;
    BattleEffectPrim *prim;
    BattleEffectSlot *slot;
    func_801A1440_arg0 *work;
    func_801A296C_arg0 *puff;
    s32 depth;
    s32 target;
    s32 i;
    s32 k;

    target = D_801BCA20->anims[arg0->unkE].parts->half[0].unk0;
    dir.vx = 0;
    dir.vy = 0;
    dir.vz = -arg0->unk20;
    rot.vx = 0;
    rot.vy = arg0->unk18.vz;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    ApplyMatrixSV(&m, &dir, &dir);
    rot.vx = 0;
    rot.vy = arg0->unk18.vx;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx + dir.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz + dir.vz;
    scale.vx = scale.vy = scale.vz = 864;
    ScaleMatrix(&m, &scale);
    pos.vx = m.t[0];
    pos.vy = m.t[1];
    pos.vz = m.t[2];
    CompMatrix(&D_800F02C8, &m, &m2);
    SetRotMatrix(&m2);
    SetTransMatrix(&m2);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801BC430;
    prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
    prim->depth = 0;
    prim->flags = 0;
    if (arg0->unkC < 8) {
        prim->depth = ONE - (arg0->unkC << 9);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    pos.pad = prim->depth;
    D_801CD870 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CD870);
    m.m[0][1] = m.m[1][1] = m.m[2][1] = 0;
    m.t[1] = 0;
    CompMatrix(&D_800F02C8, &m, &m2);
    SetRotMatrix(&m2);
    SetTransMatrix(&m2);
    if (prim->depth == 0) {
        k = arg0->unk10.vy;
        if (k < -2000) {
            k = -2000;
        }
        k = k * ONE / -2000;
        prim->depth = k * ONE >> 12;
    }
    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    depth = prim->depth;
    D_801CD870 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CD870);
    k = arg0->unkC - 1;
    if (k < 0) {
        k = 0;
    } else {
        k %= D_801CD880_ENTRIES;
    }
    for (i = 0; i < D_801CD880_ENTRIES; i++) {
        if (D_801CD880[arg0->unkE][k].unk0 == 0) {
            break;
        }
        rot.vx = 0;
        rot.vy = D_801CD880[arg0->unkE][k].unk4.pad;
        rot.vz = 0;
        RotMatrix(&rot, &m);
        m.t[0] = D_801CD880[arg0->unkE][k].unk4.vx;
        m.t[1] = D_801CD880[arg0->unkE][k].unk4.vy;
        m.t[2] = D_801CD880[arg0->unkE][k].unk4.vz;
        k--;
        scale.vx = scale.vy = scale.vz = 864;
        ScaleMatrix(&m, &scale);
        CompMatrix(&D_800F02C8, &m, &m2);
        SetRotMatrix(&m2);
        SetTransMatrix(&m2);
        prim->depth = (i << 9) + 0x580;
        D_801CD870 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CD870);
        m.m[0][1] = m.m[1][1] = m.m[2][1] = 0;
        m.t[1] = 0;
        CompMatrix(&D_800F02C8, &m, &m2);
        SetRotMatrix(&m2);
        SetTransMatrix(&m2);
        prim->depth = depth;
        D_801CD870 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CD870);
        if (k < 0) {
            k = D_801CD880_ENTRIES - 1;
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    if (arg0->unkC < 26) {
        slot = &D_800EF2D0[target];
        slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        work = func_800B3698(sizeof(func_801A1440_arg0));
        work->unkA8.vx = pos.vx;
        work->unkA8.vy = pos.vy;
        work->unkA8.vz = pos.vz;
        work->unkA8.pad = 490000;
        work->unkB8.r = 160;
        work->unkB8.g = 176;
        work->unkB8.b = 8;
        SetFarColor(0, 0, 0);
        gte_ldrgb(&work->unkB8);
        gte_lddp(&pos.pad);
        gte_dpcs();
        gte_strgb(&work->unkB8);
        func_801A1440(work, slot);
        func_800B36B8(sizeof(func_801A1440_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    k = arg0->unkC % D_801CD880_ENTRIES;
    D_801CD880[arg0->unkE][k].unk0 = 1;
    D_801CD880[arg0->unkE][k].unk4 = pos;
    D_801CD880[arg0->unkE][k].unk4.pad = arg0->unk18.vx;
    if (arg0->unkC < 18) {
        arg0->unk10.vy += arg0->unk10.pad;
        arg0->unk20 -= arg0->unk22;
    }
    arg0->unk18.vx += arg0->unk18.vy;
    arg0->unk18.vy += arg0->unk18.vy >> 4;
    arg0->unk18.vz += arg0->unk18.pad;
    if (arg0->unkC >= 4 && arg0->unkC < 21) {
        for (k = 0; k < 3; k++) {
            puff = func_800B2A84(&D_801BD860, func_801A15D4);
            puff->unkC = 0;
            puff->unkE = k + rand() % 4;
            puff->unk10 = pos;
            puff->unk10.vx += rand() % 280 - 140;
            puff->unk10.vy += rand() % 280 - 93;
            puff->unk10.vz += rand() % 280 - 140;
            puff->unk18.vx = rand() % 100 - 50;
            puff->unk18.vy = rand() % 60 - 10;
            puff->unk18.vz = rand() % 100 - 50;
            puff->unk20 = rand() % 1792 + 0xA00;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 27) {
        return 0;
    }
    if (arg0->unkE >= 0) {
        D_800EF2D0[target].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    }
    return 2;
}

s32 func_801A296C(func_801A296C_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR pos;
    SVECTOR out;
    MATRIX m;
    func_801A296C_arg0 *wave;
    func_801A296C_arg0 *node;
    func_801A296C_arg0 *last;
    s32 angle;
    s32 i;
    s32 j;
    s32 k;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &arg0->unk10);
        arg0->unk10.vy = D_800EF2D0[arg0->unk20].unk024;
        func_800B3960(&D_800EF2D0[arg0->unk20], 0xF0, 0, &pos);
        arg0->unk10.pad = pos.vy;
    }
    if (arg0->unkC == 1) {
        i = D_800EF2D0[arg0->unk20].unk026 * 625 >> 9;
        if (i > 1400) {
            i = 1400;
        }
        wave = func_800B2A84(&D_801BD860, func_801A1FCC);
        wave->unkC = 0;
        wave->unkE = arg0->unkE;
        wave->unk10 = arg0->unk10;
        wave->unk10.vy -= 200;
        wave->unk10.pad = (arg0->unk10.pad - 500 - wave->unk10.vy) / 18;
        wave->unk18.vx = rand() % 4096;
        wave->unk18.vy = rand() % 50 + 70;
        wave->unk18.vz = rand() % 4096;
        wave->unk18.pad = rand() % 100 + 400;
        wave->unk20 = i;
        wave->unk22 = i / 18;
        for (i = 0; i < D_801CD880_ENTRIES; i++) {
            D_801CD880[arg0->unkE][i].unk0 = 0;
        }
    }
    if (arg0->unkC == 26) {
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = -ONE;
        angle = rand() % 4096;
        for (i = 0; i < D_801CD8F0_ROWS; i++) {
            rot.vx = 0;
            rot.vy = angle + i * 682;
            rot.vz = 0;
            RotMatrix(&rot, &m);
            ApplyMatrixSV(&m, &pos, &out);
            node = func_800B2A84(&D_801BD860, func_801A174C);
            node->unkC = 0;
            node->unkE = arg0->unkE;
            node->unk10.vx = arg0->unk10.vx;
            node->unk10.vy = arg0->unk10.pad - 500;
            node->unk10.vz = arg0->unk10.vz;
            node->unk10.pad = i;
            j = rand() % 30 + 100;
            node->unk18.vx = j * out.vx >> 12;
            node->unk18.vy = -(rand() % 40 + 130);
            node->unk18.vz = j * out.vz >> 12;
            node->unk18.pad = rand() % 60 + 50;
            node->unk20 = rand() % 128 + 0x180;
            node->unk22 = rand() % 4096;
            for (k = 0; k < D_801CD880_ENTRIES; k++) {
                D_801CD8F0[arg0->unkE][i][k].unk0 = 0;
            }
        }
    }
    if (arg0->unkC >= 3 && arg0->unkC < 31 && (arg0->unkC & 1)) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &pos);
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801CDB80_COUNT; j++) {
                if (D_801CDB80[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= D_801CDB80_COUNT) {
                break;
            }
            D_801CDB80[j].unk0 = 0;
            D_801CDB80[j].unk2 = rand() % 1792 + 0xA00;
            D_801CDB80[j].unk4.vx = pos.vx + (rand() % 1400 - 700);
            D_801CDB80[j].unk4.vy = pos.vy + (rand() % 1400 - 700);
            D_801CDB80[j].unk4.vz = pos.vz + (rand() % 1400 - 700);
            D_801CDB80[j].unk4.pad = rand() % 4 << 8;
        }
    }
    if (arg0->unkC == 30) {
        func_800BFE1C(D_801BCA20->anims[arg0->unkE].parts);
    }
    if (arg0->unkC == 45) {
        j = arg0->unkE + 1;
        if (D_801BCA20->anims->unk011 >= j) {
            last = func_800B2A84(&D_801BD860, func_801A296C);
            last->unkC = 0;
            last->unkE = j;
            last->unk20 = D_801BCA20->anims[j].parts->half[0].unk0;
        }
    }
    if (arg0->unkC == 1) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &pos);
        func_800C4784(D_801BC8C8, 0, &pos);
    }
    arg0->unkC++;
    return (arg0->unkC > 60) * 2;
}

static void func_801A31AC(void) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));
    s32 i;

    prim->anim = &D_801BC0D8;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE;
    for (i = 0; i < D_801CDB80_COUNT; i++) {
        if (D_801CDB80[i].unk0 >= 0) {
            prim->frame = D_801CDB80[i].unk0;
            prim->angle = D_801CDB80[i].unk4.pad * 4;
            func_800C96E4(&D_801CDB80[i].unk4, D_801CDB80[i].unk2, -(D_801CDB80[i].unk2 >> 3));
            D_801CD870 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CD870);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CDB80[i].unk0++;
                if (D_801CDB80[i].unk0 >= 16) {
                    D_801CDB80[i].unk0 = -1;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static s32 func_801A32DC(func_801A32DC_arg0 *arg0) {
    s32 running;

    D_801CD870 = (arg0->unkC & FUNC_801A32DC_ARG0_UNKC_FLAG_1) ? D_801BD870[1] : D_801BD870[0];
    running = func_800B2B68(&D_801BD860);
    func_801A31AC();
    arg0->unkC++;
    return running == 0 ? 2 : 0;
}
