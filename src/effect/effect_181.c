/**
 * @file effect_181.c
 * @brief Kamikaze
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_801A2144.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "effect/effect_181.h"

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ u8 pad30[0x34 - 0x30];
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ u8 pad3C[0x5C - 0x3C];
    /** 0x5C */ u32 unk5C;
    /** 0x60 */ MATRIX unk60;
} func_801A07DC_arg0;

static s32 func_801A0590(EffectMesh *arg0, func_801A07DC_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);

static void *func_801A010C(func_801A07DC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

#define D_801A349C_HALF 0xC000
#define D_801CEEF4_COUNT 100
#define D_801CFD24_COUNT 100

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801CEED4_Node;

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
} D_801CEEF4_Node;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801CFD24_Entry;

#define D_801CFD24_UNK0_FLAG_1 0x1
#define D_801CFD24_UNK0_FLAG_2 0x2
#define D_801CFD24_UNK0_FLAG_4 0x4
#define D_801CFD24_UNK0_FLAG_8 0x8

typedef struct {
    /** 0x00 */ u8 pad00[0x08 - 0x00];
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ VECTOR unk58;
    /** 0x68 */ VECTOR unk68;
    /** 0x78 */ VECTOR unk78;
} func_801A0AA8_work; /* 0x88 */

extern u8 D_801A2698[];
extern u8 D_801A349C[];
extern BattleSpriteAnim D_801CBB1C;
extern BattleSpriteAnim D_801CBCC8;
extern BattleSpriteAnim D_801CBE28;
extern s32 D_801CBEEC[];
extern s32 D_801CDC54[];
extern s32 D_801CDF24[];
extern u8 D_801CECCC[];
extern EffectAnimSet *D_801CEEC4;
extern s32 D_801CEEC8;
extern s32 D_801CEECC;
extern D_801CEED4_Node D_801CEED4[1];
extern func_800B2A84_List D_801CEEE4;
extern D_801CEEF4_Node D_801CEEF4[D_801CEEF4_COUNT];
extern func_800B2A84_List D_801CFD04;
extern u8 *D_801CFD14;
extern void *D_801CFD18;
extern D_801CFD24_Entry D_801CFD24[D_801CFD24_COUNT];

static s32 func_801A1F68(D_801CEEF4_Node *arg0);
static s32 func_801A2070(D_801CEEF4_Node *arg0);
static s32 func_801A262C(D_801CEED4_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801CEED4_Node *root;
    D_801CEEF4_Node *task;
    s32 i;

    D_801CFD14 = D_801A349C;
    D_801CEEC4 = arg0;
    D_801CEEC8 = arg0->anims->parts->half[0].unk0;
    D_801CEECC = arg0->slot;
    func_800B2A00(&D_801CEEE4, D_801CEED4, sizeof(D_801CEED4[0]), 1);
    root = func_800B2A84(&D_801CEEE4, func_801A262C);
    root->unkC = 0;
    func_800B2A00(&D_801CFD04, D_801CEEF4, sizeof(D_801CEEF4[0]), D_801CEEF4_COUNT);
    task = func_800B2A84(&D_801CFD04, func_801A2070);
    task->unkC = 0;
    task->unkE = 5;
    for (i = 0; i < D_801CFD24_COUNT; i++) {
        D_801CFD24[i].unk0 = 0;
    }
    func_800C3BE0(D_801A2698);
    func_800BB084(D_801A349C);
    return &D_801CEEE4;
}

static void *func_801A010C(func_801A07DC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    POLY_F3 *f3;
    POLY_F4 *f4;
    u32 uv1;
    u32 code;
    s32 depth;
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; i++, tri++) {
        gte_ldv3(&verts[tri->idx0 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx1 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
        uv1 = *(u32 *)&tri->uv1;
        code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x24);
        *(u32 *)&ft3->r0 = arg0->unk0.unk1C.word | code;
        *(u32 *)&ft3->u0 = tri->uv0;
        *(u32 *)&ft3->u1 = uv1 & 0x1FFFFFF;
        gte_stflg(&arg0->unk38);
        if (arg0->unk38 & EFFECT_GTE_OUT_OF_RANGE) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk2C);
        if (arg0->unk2C <= 0) {
            continue;
        }
        gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
        gte_avsz3();

        *(s32 *)&ft3->u2 = *(s32 *)&tri->idx2 >> 16;
        gte_stotz(&arg0->unk34);
        depth = arg0->unk34 >> arg2;
        addPrim(&arg1[depth], ft3);
        if (depth > 0) {
            depth--;
        }
        f3 = (POLY_F3 *)(ft3 + 1);
        f3->tag = EFFECT_PRIM_TAG(POLY_F3);
        *(u32 *)&f3->r0 = arg0->unk5C | EFFECT_PRIM_CODE(0x22);
        *(s32 *)&f3->x0 = *(s32 *)&ft3->x0;
        *(s32 *)&f3->x1 = *(s32 *)&ft3->x1;
        *(s32 *)&f3->x2 = *(s32 *)&ft3->x2;
        addPrim(&arg1[depth], f3);
        ft3 = (POLY_FT3 *)(f3 + 1);
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unk0.unk0A; i++, quad++) {
        gte_ldv3(&verts[quad->idx0 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx1 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
        uv1 = *(u32 *)&quad->uv1;
        code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x2C);
        *(u32 *)&ft4->r0 = arg0->unk0.unk1C.word | code;
        *(u32 *)&ft4->u0 = quad->uv0;
        *(u32 *)&ft4->u1 = uv1 & 0x1FFFFFF;
        gte_stflg(&arg0->unk38);
        if (arg0->unk38 & EFFECT_GTE_OUT_OF_RANGE) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk2C);
        if (arg0->unk2C <= 0) {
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
        gte_stotz(&arg0->unk34);
        depth = arg0->unk34 >> arg2;
        addPrim(&arg1[depth], ft4);
        if (depth > 0) {
            depth--;
        }
        f4 = (POLY_F4 *)(ft4 + 1);
        f4->tag = EFFECT_PRIM_TAG(POLY_F4);
        *(u32 *)&f4->r0 = arg0->unk5C | EFFECT_PRIM_CODE(0x2A);
        *(s32 *)&f4->x0 = *(s32 *)&ft4->x0;
        *(s32 *)&f4->x1 = *(s32 *)&ft4->x1;
        *(s32 *)&f4->x2 = *(s32 *)&ft4->x2;
        *(s32 *)&f4->x3 = *(s32 *)&ft4->x3;
        addPrim(&arg1[depth], f4);
        ft4 = (POLY_FT4 *)(f4 + 1);
    }
    return ft4;
}

static s32 func_801A0590(EffectMesh *arg0, func_801A07DC_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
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

            arg4 = (s32)func_801A010C(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}

static void func_801A07DC(func_801A07DC_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 0x10, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unk60);
    func_800BD1B4(attach, &arg1->mtx);

    arg0->unk0.unk04 = (func_800BB368_out *)D_800F085C;
    arg0->unk0.unk28 = arg0->unk0.unk29 = arg0->unk0.unk2A = arg1->unk7;
    arg0->unk0.unk18 = 320;
    arg0->unk0.unk14 = 0;
    arg0->unk0.unk16 = 0;
    arg0->unk0.unk1A = 216;
    arg0->unk0.unk10 = D_800FA4FC;
    arg0->unk0.unk1C.word = arg1->unk028.word;
    arg0->unk0.unk20 = arg1->unk07C;
    arg0->unk0.unk28 = arg0->unk0.unk29 = arg0->unk0.unk2A = arg1->unk7;
    arg0->unk0.unk10 = D_800FA4FC;
    D_800FA5F0 = func_801A0590(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg1->mtx);
        D_800FA5F0 = func_801A0590(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800BC420(attach);
    }
}

static s32 func_801A0984(D_801CEEF4_Node *arg0) {
    func_801A07DC_arg0 *work;
    s32 fade;

    if (arg0->unkC < 15) {
        if (arg0->unkC < 14) {
            fade = arg0->unkC * 292;
        } else {
            fade = ONE;
        }
        work = func_800B3698(sizeof(func_801A07DC_arg0));
        work->unk5C = 0;
        gte_SetFarColor(240, 96, 96);
        gte_ldrgb(&work->unk5C);
        gte_lddp(fade);
        gte_dpcs();
        gte_strgb(&work->unk5C);
        D_800EF2D0[D_801CEECC].flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK800;
        func_801A07DC(work, &D_800EF2D0[D_801CEECC]);
        func_800B36B8(sizeof(func_801A07DC_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 15) * 2;
}

static s32 func_801A0AA8(D_801CEEF4_Node *arg0) {
    BattleEffectPrim *prim;
    func_801A0AA8_work *work;
    VECTOR dir;
    s32 active;
    s32 amount;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    work = func_800B3698(sizeof(func_801A0AA8_work));
    active = 0;
    prim->dispatch = D_801CDC54;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    work->unk58.vx = 0;
    work->unk58.vy = -ONE;
    work->unk58.vz = 0;
    work->unk28 = D_800F02C8;
    for (i = 0; i < D_801CFD24_COUNT; i++) {
        if (D_801CFD24[i].unk0 & D_801CFD24_UNK0_FLAG_1) {
            work->unk8.t[0] = D_801CFD24[i].unk8.vx;
            work->unk8.t[1] = D_801CFD24[i].unk8.vy;
            work->unk8.t[2] = D_801CFD24[i].unk8.vz;
            work->unk68.vx = D_801CFD24[i].unk10.vx;
            work->unk68.vy = D_801CFD24[i].unk10.vy;
            work->unk68.vz = D_801CFD24[i].unk10.vz;
            VectorNormal(&work->unk68, &work->unk68);
            func_800C6F88(func_800C6EAC(&work->unk58, &work->unk68, &work->unk78), &work->unk8, &work->unk78);
            work->unk48.vx = work->unk48.vz = ONE;
            work->unk48.vy = D_801CFD24[i].unk6;
            ScaleMatrix(&work->unk8, &work->unk48);
            CompMatrix(&work->unk28, &work->unk8, &work->unk8);
            SetRotMatrix(&work->unk8);
            SetTransMatrix(&work->unk8);
            if (D_801CFD24[i].unk4 >= 2) {
                prim->depth = (D_801CFD24[i].unk4 - 2) << 10;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_801CFD18 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CFD18);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CFD24[i].unk4++;
                if (D_801CFD24[i].unk4 < 6) {
                    active++;
                    D_801CFD24[i].unk6 -= D_801CFD24[i].unk6 >> 4;
                    D_801CFD24[i].unk8.vx += D_801CFD24[i].unk10.vx;
                    D_801CFD24[i].unk8.vy += D_801CFD24[i].unk10.vy;
                    D_801CFD24[i].unk8.vz += D_801CFD24[i].unk10.vz;
                    D_801CFD24[i].unk10.vx -= D_801CFD24[i].unk10.vx >> 2;
                    D_801CFD24[i].unk10.vy -= D_801CFD24[i].unk10.vy >> 2;
                    D_801CFD24[i].unk10.vz -= D_801CFD24[i].unk10.vz >> 2;
                } else {
                    D_801CFD24[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A0AA8_work));
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 5) {
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801CFD24_COUNT; j++) {
                if (D_801CFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801CFD24_COUNT) {
                break;
            }
            D_801CFD24[j].unk0 = D_801CFD24_UNK0_FLAG_1;
            D_801CFD24[j].unk4 = 0;
            D_801CFD24[j].unk6 = rand() % 1536 + 0xE00;
            D_801CFD24[j].unk8 = arg0->unk10;
            dir.vx = rand() % 4096 - 0x800;
            dir.vy = rand() % 4096 - 0x800;
            dir.vz = rand() % 4096 - 0x800;
            VectorNormal(&dir, &dir);
            amount = rand() % 2000 + 1200;
            D_801CFD24[j].unk8.vx += amount * dir.vx >> 12;
            D_801CFD24[j].unk8.vy += amount * dir.vy >> 12;
            D_801CFD24[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 240 + 400;
            D_801CFD24[j].unk10.vx = -amount * dir.vx >> 12;
            D_801CFD24[j].unk10.vy = -amount * dir.vy >> 12;
            D_801CFD24[j].unk10.vz = -amount * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 6 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A106C(D_801CEEF4_Node *arg0) {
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
    prim->dispatch = D_801CBEEC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801CFD18 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CFD18);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A >> 4;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 7;
    arg0->unkC++;
    return (arg0->unkC > 15) * 2;
}

static s32 func_801A1228(D_801CEEF4_Node *arg0) {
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
    prim->dispatch = D_801CDF24;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 10) {
        prim->depth = (arg0->unkC - 10) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801CFD18 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CFD18);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 7;
    arg0->unkC++;
    return (arg0->unkC > 17) * 2;
}

static s32 func_801A13C0(D_801CEEF4_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CBCC8;
    prim->flags = 0;
    for (i = 0; i < D_801CFD24_COUNT; i++) {
        if (D_801CFD24[i].unk0 & D_801CFD24_UNK0_FLAG_2) {
            prim->frame = D_801CFD24[i].unk4;
            func_800C96E4(&D_801CFD24[i].unk8, D_801CFD24[i].unk6, -(D_801CFD24[i].unk6 >> 4));
            D_801CFD18 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CFD18);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CFD24[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801CFD24[i].unk0 = 0;
                } else {
                    active++;
                    D_801CFD24[i].unk8.vx += D_801CFD24[i].unk10.vx;
                    D_801CFD24[i].unk8.vy += D_801CFD24[i].unk10.vy;
                    D_801CFD24[i].unk8.vz += D_801CFD24[i].unk10.vz;
                    D_801CFD24[i].unk10.vx -= D_801CFD24[i].unk10.vx >> 2;
                    D_801CFD24[i].unk10.vy -= D_801CFD24[i].unk10.vy >> 2;
                    D_801CFD24[i].unk10.vz -= D_801CFD24[i].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 8) {
        for (i = 0; i < 7; i++) {
            for (j = 0; j < D_801CFD24_COUNT; j++) {
                if (D_801CFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801CFD24_COUNT) {
                break;
            }
            D_801CFD24[j].unk0 = D_801CFD24_UNK0_FLAG_2;
            D_801CFD24[j].unk4 = 0;
            D_801CFD24[j].unk6 = rand() % 4096 + 0x800;
            D_801CFD24[j].unk8 = arg0->unk10;
            dir.vx = rand() % 4096 - 0x800;
            dir.vy = rand() % 4096 - 0x800;
            dir.vz = rand() % 4096 - 0x800;
            VectorNormal(&dir, &dir);
            amount = rand() % 600 + 400;
            D_801CFD24[j].unk8.vx += amount * dir.vx >> 12;
            D_801CFD24[j].unk8.vy += amount * dir.vy >> 12;
            D_801CFD24[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 250 + 290;
            D_801CFD24[j].unk10.vx = amount * dir.vx >> 12;
            D_801CFD24[j].unk10.vy = amount * dir.vy >> 12;
            D_801CFD24[j].unk10.vz = amount * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1814(D_801CEEF4_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CBB1C;
    prim->flags = 0;
    for (i = 0; i < D_801CFD24_COUNT; i++) {
        if (D_801CFD24[i].unk0 & D_801CFD24_UNK0_FLAG_4) {
            prim->frame = D_801CFD24[i].unk4;
            func_800C96E4(&D_801CFD24[i].unk8, D_801CFD24[i].unk6, -(D_801CFD24[i].unk6 >> 4));
            D_801CFD18 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CFD18);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CFD24[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801CFD24[i].unk0 = 0;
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
    if (arg0->unkC >= 0 && arg0->unkC < 14) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801CFD24_COUNT; j++) {
                if (D_801CFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801CFD24_COUNT) {
                break;
            }
            D_801CFD24[j].unk0 = D_801CFD24_UNK0_FLAG_4;
            D_801CFD24[j].unk4 = 0;
            D_801CFD24[j].unk6 = rand() % 3840 + 0xA00;
            D_801CFD24[j].unk8 = arg0->unk10;
            D_801CFD24[j].unk8.vx += rand() % 1200 - 600;
            D_801CFD24[j].unk8.vy += rand() % 1200 - 600;
            D_801CFD24[j].unk8.vz += rand() % 1200 - 600;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1B38(D_801CEEF4_Node *arg0) {
    BattleSpritePrim *prim;
    s32 joints;
    s32 joint;
    s32 along;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CBCC8;
    prim->flags = 0;
    prim->scale.vz = ONE;
    for (i = 0; i < D_801CFD24_COUNT; i++) {
        if (D_801CFD24[i].unk0 & D_801CFD24_UNK0_FLAG_8) {
            prim->frame = D_801CFD24[i].unk4;
            prim->scale.vx = D_801CFD24[i].unk10.vx;
            prim->scale.vy = D_801CFD24[i].unk10.vy;
            func_800C96E4(&D_801CFD24[i].unk8, D_801CFD24[i].unk6, -(D_801CFD24[i].unk6 >> 4));
            D_801CFD18 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CFD18);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CFD24[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801CFD24[i].unk0 = 0;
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
    if (arg0->unkC >= 0 && arg0->unkC < 13) {
        joints = D_800EF2D0[D_801CEECC].unk060.mesh->skeleton->count;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801CFD24_COUNT; j++) {
                if (D_801CFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801CFD24_COUNT) {
                break;
            }
            D_801CFD24[j].unk0 = D_801CFD24_UNK0_FLAG_8;
            D_801CFD24[j].unk4 = 0;
            // The match needs the cast, or gcc adds the 0x500 to the random number first.
            D_801CFD24[j].unk6 = rand() % 1280 + (s16)((arg0->unkC << 3) + 0x500);
            joint = rand() % joints;
            along = rand() % 4096;
            func_800B3960(&D_800EF2D0[D_801CEECC], joint, along, &D_801CFD24[j].unk8);
            D_801CFD24[j].unk8.vx += rand() % 200 - 100;
            D_801CFD24[j].unk8.vy += rand() % 200 - 100;
            D_801CFD24[j].unk8.vz += rand() % 200 - 100;
            D_801CFD24[j].unk10.vx = (D_801CFD24[j].unk8.vx & 1) ? ONE : -ONE;
            D_801CFD24[j].unk10.vy = (D_801CFD24[j].unk8.vy & 1) ? ONE : -ONE;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1F68(D_801CEEF4_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801CFD18;
    prim->anim = &D_801CBE28;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vx += arg0->unk18;
    arg0->unk10.vz += arg0->unk1A;
    arg0->unk10.vy += 2;
    arg0->unkC++;
    // Masking after the shift is needed for the match.
    return (prim->nextOffset >> 14) & (BATTLE_SPRITE_NEXT_UNK8000 >> 14);
}

static s32 func_801A2070(D_801CEEF4_Node *arg0) {
    VECTOR dir;
    SVECTOR pos;
    D_801CEEF4_Node *node;
    s32 speed;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800B3960(&D_800EF2D0[D_801CEECC], 0xF0, 0xA00, &arg0->unk10);
    }
    if (arg0->unkC == 1) {
        node = func_800B2A84(&D_801CFD04, func_801A0984);
        node->unkC = 0;
    }
    if (arg0->unkC == 4 || arg0->unkC == 5) {
        func_800B3960(&D_800EF2D0[D_801CEECC], 0xF0, 0xA00, &pos);
        dir.vx = D_800EF2D0[D_801CEECC].pos.vx - pos.vx;
        dir.vy = 0;
        dir.vz = D_800EF2D0[D_801CEECC].pos.vz - pos.vz;
        VectorNormal(&dir, &dir);
        for (i = 0; i < arg0->unkE; i++) {
            node = func_800B2A84(&D_801CFD04, func_801A1F68);
            node->unkC = 0;
            node->unk10.vx = pos.vx;
            node->unk10.vy = arg0->unk10.vy + (rand() % 10 - 5);
            node->unk10.vz = pos.vz;
            speed = rand() % 75 + 25;
            node->unk18 = speed * dir.vx >> 12;
            node->unk1A = speed * dir.vz >> 12;
            node->unk1C = rand() % 256 + 0x800;
        }
        arg0->unkE--;
    }
    if (arg0->unkC == 16) {
        node = func_800B2A84(&D_801CFD04, func_801A106C);
        node->unkC = 0;
        node->unkE = 0;
        node->unk10 = arg0->unk10;
        node->unk18 = rand() % 4096;
        node->unk1A = rand() % 110 + 60;
        node->unk1C = node->unk1E = 460;
        node = func_800B2A84(&D_801CFD04, func_801A106C);
        node->unkC = 0;
        node->unkE = 0;
        node->unk10 = arg0->unk10;
        node->unk18 = rand() % 4096;
        node->unk1A = -(rand() % 130 + 80);
        node->unk1C = node->unk1E = 870;
    }
    if (arg0->unkC == 14) {
        func_800C6D3C(0, 1, 4, 0xFF);
    }
    if (arg0->unkC == 15) {
        func_800C6DEC(&D_800EF2D0[D_801CEECC], &arg0->unk10);
        node = func_800B2A84(&D_801CFD04, func_801A1228);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk18 = rand() % 4096;
        node->unk1C = node->unk1E = 1408;
    }
    if (arg0->unkC == 15) {
        node = func_800B2A84(&D_801CFD04, func_801A13C0);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 16) {
        node = func_800B2A84(&D_801CFD04, func_801A1814);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 38) {
        func_800BFE1C(D_801CEEC4->anims->parts);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801CECCC, 0, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC > 50) * 2;
}

static s32 func_801A262C(D_801CEED4_Node *arg0) {
    s32 done;

    D_801CFD18 = (arg0->unkC & 1) ? D_801CFD14 + D_801A349C_HALF : D_801CFD14;
    done = (func_800B2B68(&D_801CFD04) == 0) ? 2 : 0;
    arg0->unkC++;
    return done;
}
