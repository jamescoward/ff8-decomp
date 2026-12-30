/**
 * @file effect_172.c
 * @brief Morph
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_172.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_801A0138.h"
#include "effect/gte_func_801A119C.h"
#include "effect/gte_func_801A187C.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "effect/gte_func_8019A970.h"
#include "effect/gte_func_801A0774.h"
#include "effect/gte_func_801A2144.h"
#include "effect/gte_func_801ABBD8.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"

#define D_801D86A4_COUNT 100

#define D_801C63F4_COUNT 100

#define D_801C63D4_COUNT 1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D86A4_Entry; /* 0x18 */

#define D_801D86A4_UNK0_FLAG_1 0x1

#define D_801C3608_COUNT 261
#define D_801D9004_COUNT 64

extern BattleSpriteAnim D_801C2BF0;
extern s32 D_801C2D50[];
extern SVECTOR D_801C3400[];
extern s32 D_801C3600[];
extern SVECTOR D_801C3608[D_801C3608_COUNT];
extern u8 D_801C6240[];
extern s32 D_801C6374[20];
extern s32 D_801D7224[D_801C3608_COUNT];
extern SVECTOR D_801D7644[D_801C3608_COUNT];
extern SVECTOR D_801D7E74[D_801C3608_COUNT];
extern SVECTOR D_801D9004[D_801D9004_COUNT];

extern D_801D86A4_Entry D_801D86A4[D_801D86A4_COUNT];

extern func_800B2A84_List D_801C7204;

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
} D_801C63F4_Node;

extern D_801C63F4_Node D_801C63F4[D_801C63F4_COUNT];

extern func_800B2A84_List D_801C63E4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801C63D4_Node;

extern D_801C63D4_Node D_801C63D4[D_801C63D4_COUNT];

extern s32 D_801C63CC;

extern s32 D_801C63C8;

extern EffectAnimSet *D_801C63C4;

extern u8 D_801A25D0[];

extern u8 D_801A246C[];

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
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801B94C0_Node; /* 0x10 */

#define D_801C7214_HALF 0x8000
extern u8 D_801C7214[];
extern void *D_801D7214;

static s32 func_801A2400(D_801B94C0_Node *arg0);

s32 func_801A21EC(D_801C63F4_Node *arg0);

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ u8 pad2C[0x48 - 0x2C];
    /** 0x48 */ s32 unk48;
    /** 0x4C */ u8 pad4C[0x50 - 0x4C];
    /** 0x50 */ s32 unk50;
    /** 0x54 */ u8 pad54[0x58 - 0x54];
    /** 0x58 */ SVECTOR unk58[4];
    /** 0x78 */ u8 pad78[0xA8 - 0x78];
    /** 0xA8 */ s32 unkA8;
    /** 0xAC */ s32 unkAC;
    /** 0xB0 */ s32 unkB0;
    /** 0xB4 */ s32 unkB4;
    /** 0xB8 */ CVECTOR unkB8;
    /** 0xBC */ MATRIX unkBC;
} func_801A1234_arg0;

s32 func_801A0FB0(EffectMesh *arg0, func_801A1234_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);

static void *func_801A00F4(func_801A1234_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void func_801A13C8(void);

static void func_801A144C(s32 arg0);

static void func_801A1578(s32 arg0);

static s32 func_801A16A4(D_801C63F4_Node *arg0);

static s32 func_801A1814(D_801C63F4_Node *arg0);

static s32 func_801A1988(D_801C63F4_Node *arg0);

static s32 func_801A1DC0(D_801C63F4_Node *arg0);

static s32 func_801A1FEC(D_801C63F4_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801C63D4_Node *task;
    D_801C63F4_Node *node;
    s32 i;

    D_801C63C4 = arg0;
    D_801C63C8 = arg0->anims->parts->half[0].unk0;
    D_801C63CC = arg0->slot;
    func_800B2A00(&D_801C63E4, D_801C63D4, sizeof(D_801C63D4_Node), D_801C63D4_COUNT);
    task = func_800B2A84(&D_801C63E4, func_801A2400);
    task->unkC = 0;
    func_800B2A00(&D_801C7204, D_801C63F4, sizeof(D_801C63F4_Node), D_801C63F4_COUNT);
    node = func_800B2A84(&D_801C7204, func_801A21EC);
    node->unkC = 0;
    for (i = 0; i < D_801D86A4_COUNT; i++) {
        D_801D86A4[i].unk0 = 0;
    }
    func_800C3BE0(D_801A246C);
    func_800BB084(D_801A25D0);
    return &D_801C63E4;
}

static void *func_801A00F4(func_801A1234_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    POLY_G3 *g3;
    POLY_G4 *g4;
    u32 *ot;
    u32 *quadOt;
    s32 near;
    s32 dist; // the match needs this to hold the last two pairs of u and v as well
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; i++, tri++) {
        arg0->unk58[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk58[0], &arg0->unk58[1], &arg0->unk58[2]);
        gte_rtpt();
        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
        *(u32 *)&ft3->r0 = arg0->unk0.unk1C.word | EFFECT_PRIM_CODE(0x24);
        *(u32 *)&ft3->u0 = tri->uv0;
        *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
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
        // The address is added up as an integer, which the match needs.
        ot = (u32 *)((arg0->unk50 >> arg2) * 4 + (u32)arg1);
        addPrim(ot, ft3);
        ft3++;
        near = 0;
        arg0->unk58[0].vx -= arg0->unkA8;
        arg0->unk58[0].vy -= arg0->unkAC;
        arg0->unk58[0].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[0].vx * arg0->unk58[0].vx + arg0->unk58[0].vy * arg0->unk58[0].vy + arg0->unk58[0].vz * arg0->unk58[0].vz);
        if (dist < arg0->unkB4) {
            dist <<= 12;
            dist /= arg0->unkB4;
            near |= 1;
            arg0->unk58[0].pad = ONE - dist;
        }
        arg0->unk58[1].vx -= arg0->unkA8;
        arg0->unk58[1].vy -= arg0->unkAC;
        arg0->unk58[1].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[1].vx * arg0->unk58[1].vx + arg0->unk58[1].vy * arg0->unk58[1].vy + arg0->unk58[1].vz * arg0->unk58[1].vz);
        if (dist < arg0->unkB4) {
            dist <<= 12;
            dist /= arg0->unkB4;
            near |= 2;
            arg0->unk58[1].pad = ONE - dist;
        }
        arg0->unk58[2].vx -= arg0->unkA8;
        arg0->unk58[2].vy -= arg0->unkAC;
        arg0->unk58[2].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[2].vx * arg0->unk58[2].vx + arg0->unk58[2].vy * arg0->unk58[2].vy + arg0->unk58[2].vz * arg0->unk58[2].vz);
        if (dist < arg0->unkB4) {
            dist <<= 12;
            dist /= arg0->unkB4;
            near |= 4;
            arg0->unk58[2].pad = ONE - dist;
        }
        if (near) {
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
        *(u32 *)&ft4->r0 = arg0->unk0.unk1C.word | EFFECT_PRIM_CODE(0x2C);
        *(u32 *)&ft4->u0 = quad->uv0;
        *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
        gte_nclip();
        gte_stopz(&arg0->unk48);
        if (arg0->unk48 <= 0) {
            continue;
        }
        gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
        gte_ldv0(&arg0->unk58[3]);
        gte_rtps();
        dist = *(s32 *)&quad->uv2;
        *(s32 *)&ft4->u2 = dist;
        *(s32 *)&ft4->u3 = dist >> 16;
        gte_stsxy(&ft4->x3);
        gte_avsz4();
        gte_stotz(&arg0->unk50);
        quadOt = (u32 *)((arg0->unk50 >> arg2) * 4 + (u32)arg1);
        addPrim(quadOt, ft4);
        near = 0;
        arg0->unk58[0].vx -= arg0->unkA8;
        arg0->unk58[0].vy -= arg0->unkAC;
        arg0->unk58[0].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[0].vx * arg0->unk58[0].vx + arg0->unk58[0].vy * arg0->unk58[0].vy + arg0->unk58[0].vz * arg0->unk58[0].vz);
        if (dist < arg0->unkB4) {
            near |= 1;
            arg0->unk58[0].pad = ONE - (dist << 12) / arg0->unkB4;
        }
        arg0->unk58[1].vx -= arg0->unkA8;
        arg0->unk58[1].vy -= arg0->unkAC;
        arg0->unk58[1].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[1].vx * arg0->unk58[1].vx + arg0->unk58[1].vy * arg0->unk58[1].vy + arg0->unk58[1].vz * arg0->unk58[1].vz);
        if (dist < arg0->unkB4) {
            near |= 2;
            arg0->unk58[1].pad = ONE - (dist << 12) / arg0->unkB4;
        }
        arg0->unk58[2].vx -= arg0->unkA8;
        arg0->unk58[2].vy -= arg0->unkAC;
        arg0->unk58[2].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[2].vx * arg0->unk58[2].vx + arg0->unk58[2].vy * arg0->unk58[2].vy + arg0->unk58[2].vz * arg0->unk58[2].vz);
        if (dist < arg0->unkB4) {
            near |= 4;
            arg0->unk58[2].pad = ONE - (dist << 12) / arg0->unkB4;
        }
        arg0->unk58[3].vx -= arg0->unkA8;
        arg0->unk58[3].vy -= arg0->unkAC;
        arg0->unk58[3].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[3].vx * arg0->unk58[3].vx + arg0->unk58[3].vy * arg0->unk58[3].vy + arg0->unk58[3].vz * arg0->unk58[3].vz);
        if (dist < arg0->unkB4) {
            near |= 8;
            arg0->unk58[3].pad = ONE - (dist << 12) / arg0->unkB4;
        }
        if (near) {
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
            // The match needs g4 to be stepped by itself.
            g4++;
            ft4 = (POLY_FT4 *)g4;
        } else {
            ft4++;
        }
    }
    return ft4;
}

void *func_801A0CE4(func_801A1440_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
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

#ifdef NON_MATCHING
s32 func_801A0FB0(EffectMesh *arg0, func_801A1234_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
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

    gte_SetFarColor(arg1->unkB8.r, arg1->unkB8.g, arg1->unkB8.b);
    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    count = *offsets++;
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
            arg4 = (s32)func_801A00F4(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A0FB0);
#endif

static void func_801A1234(func_801A1234_arg0 *arg0, BattleEffectSlot *arg1) {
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

    arg0->unk0.unk04 = (func_800BB368_out *)D_800F085C;
    arg0->unk0.unk1C.word = arg1->unk028.word;
    arg0->unk0.unk20 = arg1->unk07C;
    arg0->unk0.unk28 = arg0->unk0.unk29 = arg0->unk0.unk2A = arg1->unk7;
    arg0->unk0.unk10 = D_800FA4FC;
    D_800FA5F0 = func_801A0FB0(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg0->unkBC);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &arg0->unk0, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(attach);
    }
}

static void func_801A13C8(void) {
    SVECTOR *vert = D_801C3608;
    s32 i;

    for (i = 0; i < D_801C3608_COUNT; i++, vert++) {
        D_801D7224[i] = SquareRoot0(vert->vx * vert->vx + vert->vy * vert->vy);
    }
}

static void func_801A144C(s32 arg0) {
    SVECTOR *from = D_801C3608;
    s32 angle;
    s32 c;
    s32 s;
    s32 i;

    for (i = 0; i < D_801C3608_COUNT; from++, i++) {
        angle = (arg0 * rsin(D_801D7224[i] * 3)) >> 12;
        c = rcos(angle);
        s = rsin(angle);
        D_801D7644[i].vx = ((from->vx * c) >> 12) + ((from->vy * s) >> 12);
        D_801D7644[i].vy = ((from->vx * -s) >> 12) + ((from->vy * c) >> 12);
        D_801D7644[i].vz = from->vz;
    }
}

static void func_801A1578(s32 arg0) {
    SVECTOR *from = D_801C3608;
    s32 angle;
    s32 c;
    s32 s;
    s32 i;

    for (i = 0; i < D_801C3608_COUNT; from++, i++) {
        angle = (arg0 * rsin(D_801D7224[i] * 3)) >> 12;
        c = rcos(angle);
        s = rsin(angle);
        D_801D7E74[i].vx = ((from->vx * c) >> 12) + ((from->vy * s) >> 12);
        D_801D7E74[i].vy = ((from->vx * -s) >> 12) + ((from->vy * c) >> 12);
        D_801D7E74[i].vz = from->vz;
    }
}

static s32 func_801A16A4(D_801C63F4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR unused; // the original's stack frame has room for it
    MATRIX *view;
    BattleEffectPrim *prim;

    view = func_800C96E4(&arg0->unk10, arg0->unk1C, arg0->unk1C >> 3);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -(arg0->unk18 * 2);
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(view, &m);
    SetRotMatrix(&m);
    func_801A144C(0);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801C3600;
    prim->unk04 = (s32 *)D_801D7644;
    prim->unk08.word = 0;
    prim->depth = 0xC00;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    if (arg0->unkC < 8) {
        prim->depth = ONE - arg0->unkC * 128;
    } else if (arg0->unkC >= 48) {
        prim->depth = (arg0->unkC - 48) * 128 + 0xC00;
    }
    D_801D7214 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D7214);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    return ++arg0->unkC > 55 ? 2 : 0;
}

static s32 func_801A1814(D_801C63F4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR unused; // the original's stack frame has room for it
    MATRIX *view;
    BattleEffectPrim *prim;

    view = func_800C96E4(&arg0->unk10, arg0->unk1C, arg0->unk1C >> 3);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -(arg0->unk18 * 3);
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(view, &m);
    SetRotMatrix(&m);
    func_801A1578(0);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801C3600;
    prim->unk04 = (s32 *)D_801D7E74;
    prim->unk08.word = 0;
    prim->depth = 0xC00;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    if (arg0->unkC < 8) {
        prim->depth = ONE - arg0->unkC * 128;
    } else if (arg0->unkC >= 48) {
        prim->depth = (arg0->unkC - 48) * 128 + 0xC00;
    }
    D_801D7214 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D7214);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    return ++arg0->unkC > 55 ? 2 : 0;
}

static s32 func_801A1988(D_801C63F4_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 joints;
    s32 joint;
    s32 along;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801C2BF0;
    prim->flags = BATTLE_SPRITE_FLAG_SCALE;
    prim->scale.vz = ONE;
    for (i = 0; i < D_801D86A4_COUNT; i++) {
        if (D_801D86A4[i].unk0 & D_801D86A4_UNK0_FLAG_1) {
            prim->frame = D_801D86A4[i].unk4;
            prim->scale.vx = D_801D86A4[i].unk10.vx;
            prim->scale.vy = D_801D86A4[i].unk10.vy;
            func_800C96E4(&D_801D86A4[i].unk8, D_801D86A4[i].unk6, -(D_801D86A4[i].unk6 >> 4));
            D_801D7214 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D7214);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D86A4[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D86A4[i].unk0 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 43) {
        joints = D_800EF2D0[D_801C63CC].unk060.mesh->skeleton->count;
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801D86A4_COUNT; j++) {
                if (D_801D86A4[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D86A4_COUNT) {
                break;
            }
            D_801D86A4[j].unk0 = D_801D86A4_UNK0_FLAG_1;
            D_801D86A4[j].unk4 = 0;
            D_801D86A4[j].unk6 = rand() % 1664 + 0x140;
            joint = rand() % joints;
            along = rand() % 4096;
            func_800B3960(&D_800EF2D0[D_801C63CC], joint, along, &D_801D86A4[j].unk8);
            D_801D86A4[j].unk8.vx += rand() % 360 - 180;
            D_801D86A4[j].unk8.vy += rand() % 360 - 180;
            D_801D86A4[j].unk8.vz += rand() % 360 - 180;
            D_801D86A4[j].unk10.vx = (D_801D86A4[j].unk8.vx & 1) ? ONE : -ONE;
            D_801D86A4[j].unk10.vy = (D_801D86A4[j].unk8.vy & 1) ? ONE : -ONE;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1DC0(D_801C63F4_Node *arg0) {
    SVECTOR unused; // these three are never used, but the stack frame only matches the original with them
    MATRIX unused2;
    VECTOR unused3;
    BattleEffectPrim *prim;
    SVECTOR *from;
    SVECTOR *to;
    s32 amount;
    s32 i;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 4));
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801C2D50;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) << 10;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    amount = rsin((arg0->unkC << 10) / 12);
    from = (SVECTOR *)&D_801C2D50[2]; // the vertices follow the two words at the start
    to = D_801C3400;
    for (i = 0; i < D_801D9004_COUNT; i++, from++, to++) {
        D_801D9004[i].vx = from->vx + ((to->vx - from->vx) * amount >> 12);
        D_801D9004[i].vy = from->vy + ((to->vy - from->vy) * amount >> 12);
        D_801D9004[i].vz = from->vz + ((to->vz - from->vz) * amount >> 12);
    }
    prim->unk04 = (s32 *)D_801D9004;
    D_801D7214 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D7214);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 6;
    return ++arg0->unkC > 11 ? 2 : 0;
}

static s32 func_801A1FEC(D_801C63F4_Node *arg0) {
    func_801A1234_arg0 *work;
    s32 fade;

    if (arg0->unkC < 56) {
        if (arg0->unkC < 8) {
            fade = ONE - arg0->unkC * (ONE / 8);
        } else if (arg0->unkC >= 48) {
            fade = (arg0->unkC - 48) * (ONE / 8);
        } else {
            fade = 0;
        }
        D_800EF2D0[D_801C63CC].flags |= BATTLE_SLOT_FLAG_UNK04;
        work = func_800B3698(sizeof(func_801A1234_arg0));
        work->unkA8 = arg0->unk10.vx;
        work->unkAC = arg0->unk10.vy;
        work->unkB0 = arg0->unk10.vz;
        work->unkB4 = 1000;
        *(s32 *)&work->unkB8 = D_801C6374[arg0->unkC % 20];
        SetFarColor(0, 0, 0);
        gte_ldrgb(&work->unkB8);
        gte_lddp(fade);
        gte_dpcs();
        gte_strgb(&work->unkB8);
        func_801A1234(work, &D_800EF2D0[D_801C63CC]);
        func_800B36B8(sizeof(func_801A1234_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 56) {
        return 0;
    }
    D_800EF2D0[D_801C63CC].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    return 2;
}

s32 func_801A21EC(D_801C63F4_Node *arg0) {
    SVECTOR pos;
    D_801C63F4_Node *node;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[D_801C63CC], &arg0->unk10);
    }
    if (arg0->unkC == 1) {
        node = func_800B2A84(&D_801C7204, func_801A16A4);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk18 = 0;
        node->unk1A = -10;
        node->unk1C = 0xC00;
        node = func_800B2A84(&D_801C7204, func_801A1814);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk18 = 0;
        node->unk1A = -10;
        node->unk1C = 0x1600;
        func_801A13C8();
    }
    if (arg0->unkC == 1) {
        node = func_800B2A84(&D_801C7204, func_801A1988);
        node->unkC = 0;
    }
    if (arg0->unkC == 8) {
        node = func_800B2A84(&D_801C7204, func_801A1FEC);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 1) {
        func_800C6DEC(&D_800EF2D0[D_801C63CC], &pos);
        func_800C4784(D_801C6240, 0, &pos);
    }
    return ++arg0->unkC > 60 ? 2 : 0;
}

static s32 func_801A2400(D_801B94C0_Node *arg0) {
    s32 active;

    D_801D7214 = (arg0->unkC & 1) ? D_801C7214 + D_801C7214_HALF : D_801C7214;
    active = func_800B2B68(&D_801C7204);
    arg0->unkC++;
    return (active == 0) * 2;
}
