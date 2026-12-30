/**
 * @file effect_069_3A4C.c
 * @brief Griever Summon
 */
#include "common.h"
#include "effect/effect_069_3A4C.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_func_801A459C.h"
#include "effect/effect_069_2990.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "peripherals/vibration.h"
#include "psxsdk/libc.h"
#include "stage/stage_142.h"

POLY_F4 *func_801A5F54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 unk6[2];
} func_801A3A4C_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A3A4C_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ func_801A3A4C_vertex unk1C[4];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ s16 *unk50;
    /** 0x54 */ u32 *unk54;
    /** 0x58 */ s32 unk58;
    /** 0x5C */ func_801A3A4C_vertex *unk5C;
} func_801A3A4C_arg0;

static s32 func_801A3FD8(EffectMesh *arg0, func_801A3A4C_arg0 *arg1, s32 arg2);

void func_801A4188(func_801A3A4C_arg0 *arg0);

static void *func_801A3A4C(func_801A3A4C_arg0 *arg0, void *arg1);

#define FUNC_801A6104_GTE_FLAGS 0x60000

extern s32 D_801AE67C;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A4534_point;

typedef struct {
    /** 0x00 */ s16 unk0[3][3];
    /** 0x12 */ u8 pad12[2];
} func_801A446C_mtx;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A446C_mtx *unk10;
    /** 0x14 */ func_801A4534_point unk14[4];
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ u16 unk34;
    /** 0x36 */ u16 unk36;
    /** 0x38 */ s32 unk38;
} func_801A4534_shard;

typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ union {
        u16 half;
        u8 byte[2];
    } unk6;
    /** 0x08 */ SVECTOR unk8;
} func_801A4BB4_vertex;

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_801A4BB4_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s32 *unk18;
    /** 0x1C */ func_801A446C_mtx *unk1C;
    /** 0x20 */ func_801A4BB4_vertex unk20[4];
    /** 0x60 */ s32 unk60;
    /** 0x64 */ u8 pad64[0x4];
    /** 0x68 */ s32 unk68;
    /** 0x6C */ u8 pad6C[0x4];
} func_801A4BB4_arg0;

// The faces of these meshes have a colour behind the texture coordinates.
typedef struct {
    /** 0x00 */ u16 unk0[3];
    /** 0x06 */ u16 unk6;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ s32 unk10;
} func_801A4BB4_triangle; /* 0x14 */

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ s32 unk14;
} func_801A4BB4_quad; /* 0x18 */

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ s32 *unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
} func_801A5B24_arg0;

// A BattleTint has an attachment from 0x14 on, of which it names only two fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x14];
    /** 0x14 */ struct EffectAttachment unk14;
} func_801A5A2C_arg0;

typedef struct {
    /** 0x00 */ s32 unk00[2];
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA[0];
} func_801A657C_anim;

typedef struct {
    /** 0x00 */ func_801A657C_anim *unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s8 unkC;
    /** 0x0D */ s8 unkD;
    /** 0x0E */ s8 unkE;
    /** 0x0F */ s8 unkF;
} func_801A6758_ret;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u8 pad14[0x1C - 0x14];
    /** 0x1C */ s32 unk1C[565];
} func_801A6864_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_801A6E00_arg0;

#define D_801AE6A4_SHARD_COUNT 364

typedef struct {
    /** 0x00000 */ func_801A4534_shard unk0[D_801AE6A4_SHARD_COUNT];
    /** 0x05550 */ func_801A446C_mtx unk5550[64];
    /** 0x05A50 */ s32 unk5A50[D_801AE6A4_SHARD_COUNT];
    /** 0x06000 */ union {
        SVECTOR verts[0x404];
        func_801A4BB4_vertex points[0x202];
    } unk6000;
    /** 0x08020 */ union {
        func_801A6758_ret particles[128];
        u8 bytes[0x3F020 - 0x8020];
    } unk8020;
    /** 0x3F020 */ u8 unk3F020[2][0x8000];
} D_801AE6A4_data;

#define FUNC_801A4BB4_MASK_FFF 0xFFF
#define FUNC_801A4BB4_FLAG_200 0x200

extern u8 D_801A70CC[];

extern u8 D_801A70D8[];

extern u8 D_801A71F0[];

extern u8 D_801A73E0[];

extern func_801A657C_anim D_801A75A4;

extern EffectPoseModel D_801A7784;

extern func_801A6758_ret *D_801ADD38;

extern func_801A4534_shard *D_801ADD3C;

extern EffectAnimSet *D_801ADD44;

extern BattleEffectSlot *D_801ADD48;

extern func_800B2A84_List D_801ADD5C;

extern func_800B2A84_List D_801ADD6C;

extern func_801A6E00_arg0 D_801ADD7C;

extern func_801A6864_arg0 D_801ADD8C;

extern D_801AE6A4_data *D_801AE680;

extern MATRIX D_801AE684;

extern D_801AE6A4_data D_801AE6A4;

void *func_801A6104(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3);

void func_801A5854(s16 **arg0, func_801A4BB4_vertex **arg1, func_801A4BB4_arg0 *arg2);

void func_801A5E2C(s16 **arg0, s32 **arg1, func_801A5B24_arg0 *arg2);

void func_801A4394(BattleEffectSlot *arg0, s32 arg1, void *arg2);

static void *func_801A3A4C(func_801A3A4C_arg0 *arg0, void *arg1) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg1;
    POLY_FT4 *ft4;
    func_801A3A4C_vertex *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6[0] | arg0->unk1C[1].unk6[0] | arg0->unk1C[2].unk6[0]) < 0x10 && !(arg0->unk1C[0].unk6[0] & arg0->unk1C[1].unk6[0] & arg0->unk1C[2].unk6[0]) &&
            (arg0->unk1C[0].unk6[1] | arg0->unk1C[1].unk6[1] | arg0->unk1C[2].unk6[1]) == 1) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                u32 code;

                gte_ldsz3(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4);
                gte_avsz3();
                ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);

                code = ((tri->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x24);
                *(u32 *)&ft3->r0 = arg0->unk14 | code;
                *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                *(u32 *)&ft3->u0 = tri->uv0;
                *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft3->u2 = tri->uv2;
                ft3->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                gte_stotz(&arg0->unk44);
                addPrim(&arg0->unk54[arg0->unk44 >> arg0->unk58], ft3);
                ft3++;
            }
        }
        tri++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    while (--arg0->unkA != 0xFFFF) {
        arg0->unk1C[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6[0] | arg0->unk1C[1].unk6[0] | arg0->unk1C[2].unk6[0] | arg0->unk1C[3].unk6[0]) < 0x10 && !(arg0->unk1C[0].unk6[0] & arg0->unk1C[1].unk6[0] & arg0->unk1C[2].unk6[0] & arg0->unk1C[3].unk6[0]) &&
            (arg0->unk1C[0].unk6[1] | arg0->unk1C[1].unk6[1] | arg0->unk1C[2].unk6[1] | arg0->unk1C[3].unk6[1]) == 1) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                u32 code;

                gte_ldsz4(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4, arg0->unk1C[3].unk4);
                gte_avsz4();
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                code = ((quad->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x2C);
                *(u32 *)&ft4->r0 = arg0->unk14 | code;
                *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                ft4->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                gte_stotz(&arg0->unk44);
                addPrim(&arg0->unk54[arg0->unk44 >> arg0->unk58], ft4);
                ft4++;
            }
        }
        quad++;
    }
    return ft4;
}

static s32 func_801A3FD8(EffectMesh *arg0, func_801A3A4C_arg0 *arg1, s32 arg2) {
    EffectJoint *joints = arg0->skeleton->joints;
    u32 *parts = arg0->parts;
    s32 count = *parts++;
    s32 groups;
    s32 mask;
    s32 i;
    s32 j;
    MATRIX *joint;

    for (i = 0; i < count; i++) {
        arg1->unk50 = (s16 *)((u8 *)arg0->parts + *parts++);
        mask = 1 << i;
        if (arg1->unk18 & mask) {
            arg1->unk5C = arg1->unk4;
            groups = *arg1->unk50++;
            for (j = 0; j < groups; j++) {
                joint = &joints[*arg1->unk50++].mtx;
                gte_SetRotMatrix(joint);
                gte_SetTransMatrix(joint);
                func_801A4188(arg1);
            }

            arg1->unk50 = (s16 *)(((s32)arg1->unk50 + 3) & ~3);
            arg1->unk8 = *arg1->unk50++;
            arg1->unkA = *arg1->unk50;
            arg1->unk50 += 5;
            arg1->unk0 = arg1->unk50;
            arg2 = (s32)func_801A3A4C(arg1, (void *)arg2);
        }
    }
    return arg2;
}

#ifdef NON_MATCHING
void func_801A4188(func_801A3A4C_arg0 *arg0) {
    s16 *source = arg0->unk50;
    func_801A3A4C_vertex *vertex = arg0->unk5C;
    s32 count = *source++;
    s32 i;
    s32 kind;

    for (i = count - 1; i != -1; i--) {
        gte_func_801A459C(source);
        gte_rt();
        source += 3;
        gte_stsv((SVECTOR *)vertex++);
    }
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    vertex = arg0->unk5C;
    for (i = count - 1; i != -1; i--) {
        gte_ldv0(vertex);
        gte_rtps();
        kind = 2;
        if (arg0->unk4C >= vertex->unk0.vy) {
            kind = 1;
        }
        gte_stsxy(&arg0->unk1C[0].unk0);
        gte_stszotz(&arg0->unk1C[0].unk4);
        if (arg0->unk1C[0].unk4 == 0) {
            vertex->unk6[0] = 16;
        } else {
            arg0->unk1C[0].unk6[1] = kind;
            if (arg0->unk1C[0].unk0.vx < arg0->unkC) {
                arg0->unk1C[0].unk6[0] |= 1;
            } else if (arg0->unk1C[0].unk0.vx >= arg0->unk10) {
                arg0->unk1C[0].unk6[0] |= 2;
            }
            if (arg0->unk1C[0].unk0.vy < arg0->unkE) {
                arg0->unk1C[0].unk6[0] |= 4;
            } else if (arg0->unk1C[0].unk0.vy >= arg0->unk12) {
                arg0->unk1C[0].unk6[0] |= 8;
            }
            *vertex = arg0->unk1C[0];
        }
        vertex++;
    }
    arg0->unk50 = source;
    arg0->unk5C = vertex;
}
#else
INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A4188);
#endif

#ifdef NON_MATCHING
void func_801A4394(BattleEffectSlot *arg0, s32 arg1, void *arg2) {
    func_801A3A4C_arg0 *work = func_800B3698(sizeof(func_801A3A4C_arg0));
    struct EffectAttachment *attachment = &arg0->unk060;

    work->unk4C = arg1;
    work->unk4 = arg2;
    func_800BD1B4(attachment, &arg0->mtx);
    work->unk10 = 320;
    work->unkC = 0;
    work->unkE = 0;
    work->unk12 = 216;
    work->unk14 = arg0->unk028.word;
    work->unk18 = arg0->unk07C;
    work->unk54 = D_800FA5E8->ot;
    work->unk58 = 0;
    D_800FA5F0 = func_801A3FD8(attachment->mesh, work, D_800FA5F0);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A3A4C_arg0));
}
#else
INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A4394);
#endif

static void func_801A446C(void) {
    SVECTOR turn;
    VECTOR scale;
    func_801A4534_shard *shard;
    func_801A446C_mtx *mtx;
    s32 i;

    // The match needs both counts to go down.
    for (i = D_801AE6A4_SHARD_COUNT, shard = D_801AE680->unk0; i != 0; i--, shard++) {
        shard->unk0.pad = 0;
    }
    for (i = 64, mtx = D_801AE680->unk5550; i != 0; i--, mtx++) {
        turn.vx = (rand() & 0x1FF) - 0x100;
        turn.vy = (rand() & 0x1FF) - 0x100;
        turn.vz = (rand() & 0x1FF) - 0x100;
        RotMatrix(&turn, (MATRIX *)mtx);
        scale.vx = scale.vy = scale.vz = 0xF00 - (rand() & 0x1FF);
        ScaleMatrix((MATRIX *)mtx, &scale);
    }
}

static void func_801A4534(void) {
    SVECTOR *work;
    func_801A4534_shard *shard;
    POLY_FT4 *poly = (POLY_FT4 *)D_800FA5F0;
    POLY_FT4 *p;
    s32 flags;
    s32 i;

    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    work = func_800B3698(sizeof(SVECTOR));
    shard = D_801AE680->unk0;
    // The match needs the count to go down.
    for (i = D_801AE6A4_SHARD_COUNT - 1; i != -1; shard++, i--) {
        p = poly;
        if (shard->unk0.pad == 0) {
            continue;
        }
        work->vx = shard->unk0.vx + shard->unk14[0].unk0;
        work->vy = shard->unk0.vy + shard->unk14[0].unk2;
        work->vz = shard->unk0.vz + shard->unk14[0].unk4;
        gte_ldv0(work);
        work->vx = shard->unk0.vx + shard->unk14[1].unk0;
        work->vy = shard->unk0.vy + shard->unk14[1].unk2;
        work->vz = shard->unk0.vz + shard->unk14[1].unk4;
        gte_ldv1(work);
        work->vx = shard->unk0.vx + shard->unk14[2].unk0;
        work->vy = shard->unk0.vy + shard->unk14[2].unk2;
        work->vz = shard->unk0.vz + shard->unk14[2].unk4;
        gte_ldv2(work);
        gte_rtpt();
        *(s32 *)&poly->u0 = shard->unk2C;
        *(s32 *)&poly->u1 = shard->unk30;
        *(u16 *)&poly->u2 = shard->unk34;
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        flags = 0;
        if ((u16)poly->x0 > 320) {
            flags = 1;
        }
        if ((u16)poly->x1 > 320) {
            flags |= 2;
        }
        if ((u16)poly->x2 > 320) {
            flags |= 4;
        }
        if ((u16)poly->y0 > 216) {
            flags |= 0x10;
        }
        if ((u16)poly->y1 > 216) {
            flags |= 0x20;
        }
        if ((u16)poly->y2 > 216) {
            flags |= 0x40;
        }
        if (shard->unk0.pad == 2) {
            work->vx = shard->unk0.vx + shard->unk14[3].unk0;
            work->vy = shard->unk0.vy + shard->unk14[3].unk2;
            work->vz = shard->unk0.vz + shard->unk14[3].unk4;
            gte_ldv0(work);
            gte_rtps();
            *(u16 *)&poly->u3 = shard->unk36;
            gte_stsxy(&poly->x3);
            gte_avsz4();
            if ((u16)poly->x3 > 320) {
                flags |= 8;
            }
            if ((u16)poly->y3 > 216) {
                flags |= 0x80;
            }
            if ((flags & 0xF) == 0xF || (flags & 0xF0) == 0xF0) {
                continue;
            }
            gte_stotz((s32 *)work);
            if (work->vx <= 0) {
                continue;
            }
            setlen(poly, 9);
            *(u32 *)&poly->r0 = 0x2CF0F0F0;
            poly++;
        } else {
            gte_avsz3();
            if ((flags & 7) == 7 || (flags & 0x70) == 0x70) {
                continue;
            }
            setlen(poly, 7);
            *(u32 *)&poly->r0 = 0x24F0F0F0;
            gte_stotz((s32 *)work);
            if (work->vx <= 0) {
                continue;
            }
            poly = (POLY_FT4 *)((POLY_FT3 *)poly + 1);
        }
        addPrim(&D_800FA5E8->ot[(work->vx >> 2) - 17], p);
    }
    func_800B36B8(sizeof(SVECTOR));
    D_800FA5F0 = (s32)poly;
}

static void func_801A4910(void) {
    func_801A4534_shard *shard;
    s32 i;

    // The match needs the count to go down.
    for (i = D_801AE6A4_SHARD_COUNT, shard = D_801AE680->unk0; i != 0; shard++, i--) {
        if (shard->unk0.pad == 0) {
            continue;
        }
        if (--shard->unkE == 0) {
kill:
            shard->unk0.pad = 0;
            D_801ADD3C = shard;
            continue;
        }
        gte_SetRotMatrix(shard->unk10);
        gte_ldv0(&shard->unk14[0]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&shard->unk14[0]);
        gte_func_801A459C(&shard->unk14[1]);
        gte_mvmva(1, 0, 0, 3, 0);
        if (*(s32 *)&shard->unk14[0] == 0 && shard->unk14[0].unk4 == 0) {
            goto kill;
        }
        gte_stsv(&shard->unk14[1]);
        gte_ldv0(&shard->unk14[2]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&shard->unk14[2]);
        gte_func_801A459C(&shard->unk14[3]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&shard->unk14[3]);
        shard->unk0.vx += shard->unk8;
        shard->unk0.vy += shard->unkA;
        shard->unk0.vz += shard->unkC;
        shard->unkA += 30;
        if (shard->unkA >= -99) {
            shard->unkA = -100;
        }
    }
}

static s32 func_801A4B08(void) {

    D_801AE67C = (D_801AE67C * 128 - D_801AE67C - D_801AE67C - D_801AE67C + 14) & 0x7FFF;
    return D_801AE67C;
}

static func_801A4534_shard *func_801A4B34(void) {
    func_801A4534_shard *entry = D_801ADD3C;
    s32 i;

    // Nothing sets D_801ADD3C before the first call.
    if (PSX_NULLABLE(entry)->unk0.pad == 0) {
found:
        if (entry >= &D_801AE680->unk0[D_801AE6A4_SHARD_COUNT - 1]) {
            D_801ADD3C = D_801AE680->unk0;
        } else {
            D_801ADD3C = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (entry = D_801AE680->unk0, i = D_801AE6A4_SHARD_COUNT; i != 0; i--, entry++) {
        if (entry->unk0.pad == 0) {
            goto found;
        }
    }
    return NULL;
}

static void *func_801A4BB4(func_801A4BB4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A4BB4_triangle *triangle = (func_801A4BB4_triangle *)arg0->unk0;
    func_801A4BB4_quad *quad;
    func_801A4BB4_vertex *verts = arg0->unk4;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A4534_shard *shard;
    s32 distance;

    while (--arg0->unk8 != 0xFFFF) {
        distance = *arg0->unk18++;
        if (distance != -1) {
            arg0->unk20[0] = verts[triangle->unk0[0] & FUNC_801A4BB4_MASK_FFF];
            arg0->unk20[1] = verts[triangle->unk0[1] & FUNC_801A4BB4_MASK_FFF];
            arg0->unk20[2] = verts[triangle->unk0[2] & FUNC_801A4BB4_MASK_FFF];
            if (distance < arg0->unk14) {
                shard = func_801A4B34();
                if (shard != NULL) {
                    s32 x;
                    s32 y;
                    s32 z;

                    x = (arg0->unk20[0].unk8.vx + arg0->unk20[1].unk8.vx + arg0->unk20[2].unk8.vx) / 3;
                    shard->unk0.vx = x;
                    y = (arg0->unk20[0].unk8.vy + arg0->unk20[1].unk8.vy + arg0->unk20[2].unk8.vy) / 3;
                    shard->unk0.vy = y;
                    z = (arg0->unk20[0].unk8.vz + arg0->unk20[1].unk8.vz + arg0->unk20[2].unk8.vz) / 3;
                    shard->unk0.vz = z;
                    shard->unk0.pad = 1;
                    shard->unk14[0].unk0 = arg0->unk20[0].unk8.vx - x;
                    shard->unk14[0].unk2 = arg0->unk20[0].unk8.vy - y;
                    shard->unk14[0].unk4 = arg0->unk20[0].unk8.vz - z;
                    shard->unk14[1].unk0 = arg0->unk20[1].unk8.vx - x;
                    shard->unk14[1].unk2 = arg0->unk20[1].unk8.vy - y;
                    shard->unk14[1].unk4 = arg0->unk20[1].unk8.vz - z;
                    shard->unk14[2].unk0 = arg0->unk20[2].unk8.vx - x;
                    shard->unk14[2].unk2 = arg0->unk20[2].unk8.vy - y;
                    shard->unk14[2].unk4 = arg0->unk20[2].unk8.vz - z;
                    shard->unk8 = (arg0->unk16 & func_801A4B08()) - (arg0->unk16 >> 1);
                    shard->unkC = (arg0->unk16 & func_801A4B08()) - (arg0->unk16 >> 1);
                    shard->unkA = -((arg0->unk16 + (arg0->unk16 & func_801A4B08())) << 2);
                    shard->unkE = (func_801A4B08() & 7) + 12;
                    shard->unk2C = triangle->unk8;
                    shard->unk30 = *(s32 *)&triangle->unkC;
                    shard->unk34 = triangle->unk6;
                    shard->unk38 = triangle->unk10;
                    shard->unk10 = &arg0->unk1C[func_801A4B08() & 0x3F];
                    arg0->unk18[-1] = -1;
                }
            } else if ((arg0->unk20[0].unk6.byte[0] | arg0->unk20[1].unk6.byte[0] | arg0->unk20[2].unk6.byte[0]) < 16 && !(arg0->unk20[0].unk6.byte[0] & arg0->unk20[1].unk6.byte[0] & arg0->unk20[2].unk6.byte[0])) {
                gte_ldsxy3(*(s32 *)&arg0->unk20[0].unk0, *(s32 *)&arg0->unk20[1].unk0, *(s32 *)&arg0->unk20[2].unk0);
                gte_nclip();
                gte_stopz(&arg0->unk60);
                if (arg0->unk60 >= 0) {
                    gte_ldsz3(arg0->unk20[0].unk4, arg0->unk20[1].unk4, arg0->unk20[2].unk4);
                    gte_avsz3();
                    ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                    *(s32 *)&ft3->x0 = *(s32 *)&arg0->unk20[0].unk0;
                    *(s32 *)&ft3->x1 = *(s32 *)&arg0->unk20[1].unk0;
                    *(s32 *)&ft3->x2 = *(s32 *)&arg0->unk20[2].unk0;
                    *(s32 *)&ft3->r0 = triangle->unk10 | ((triangle->unkE & FUNC_801A4BB4_FLAG_200) << 16);
                    *(s32 *)&ft3->u0 = triangle->unk8;
                    *(s32 *)&ft3->u1 = *(s32 *)&triangle->unkC;
                    *(u16 *)&ft3->u2 = triangle->unk6;
                    ft3->tpage &= ~FUNC_801A4BB4_FLAG_200;
                    gte_stotz(&arg0->unk68);
                    addPrim(&arg1[arg0->unk68 >> arg2], ft3);
                    ft3++;
                }
            }
        }
        triangle++;
    }
    quad = (func_801A4BB4_quad *)triangle;
    ft4 = (POLY_FT4 *)ft3;
    while (--arg0->unkA != 0xFFFF) {
        distance = *arg0->unk18++;
        if (distance != -1) {
            arg0->unk20[0] = verts[quad->unk0[0] & FUNC_801A4BB4_MASK_FFF];
            arg0->unk20[1] = verts[quad->unk0[1] & FUNC_801A4BB4_MASK_FFF];
            arg0->unk20[2] = verts[quad->unk0[2] & FUNC_801A4BB4_MASK_FFF];
            arg0->unk20[3] = verts[quad->unk0[3] & FUNC_801A4BB4_MASK_FFF];
            if (distance < arg0->unk14) {
                shard = func_801A4B34();
                if (shard != NULL) {
                    s32 x;
                    s32 y;
                    s32 z;

                    x = (arg0->unk20[0].unk8.vx + arg0->unk20[1].unk8.vx + arg0->unk20[2].unk8.vx + arg0->unk20[3].unk8.vx) / 4;
                    shard->unk0.vx = x;
                    y = (arg0->unk20[0].unk8.vy + arg0->unk20[1].unk8.vy + arg0->unk20[2].unk8.vy + arg0->unk20[3].unk8.vy) / 4;
                    shard->unk0.vy = y;
                    z = (arg0->unk20[0].unk8.vz + arg0->unk20[1].unk8.vz + arg0->unk20[2].unk8.vz + arg0->unk20[3].unk8.vz) / 4;
                    shard->unk0.vz = z;
                    shard->unk0.pad = 2;
                    shard->unk14[0].unk0 = arg0->unk20[0].unk8.vx - x;
                    shard->unk14[0].unk2 = arg0->unk20[0].unk8.vy - y;
                    shard->unk14[0].unk4 = arg0->unk20[0].unk8.vz - z;
                    shard->unk14[1].unk0 = arg0->unk20[1].unk8.vx - x;
                    shard->unk14[1].unk2 = arg0->unk20[1].unk8.vy - y;
                    shard->unk14[1].unk4 = arg0->unk20[1].unk8.vz - z;
                    shard->unk14[2].unk0 = arg0->unk20[2].unk8.vx - x;
                    shard->unk14[2].unk2 = arg0->unk20[2].unk8.vy - y;
                    shard->unk14[2].unk4 = arg0->unk20[2].unk8.vz - z;
                    shard->unk14[3].unk0 = arg0->unk20[3].unk8.vx - x;
                    shard->unk14[3].unk2 = arg0->unk20[3].unk8.vy - y;
                    shard->unk14[3].unk4 = arg0->unk20[3].unk8.vz - z;
                    shard->unk8 = (arg0->unk16 & func_801A4B08()) - (arg0->unk16 >> 1);
                    shard->unkC = (arg0->unk16 & func_801A4B08()) - (arg0->unk16 >> 1);
                    shard->unkA = -((arg0->unk16 + (arg0->unk16 & func_801A4B08())) << 2);
                    shard->unkE = (func_801A4B08() & 7) + 12;
                    shard->unk2C = quad->unk8;
                    shard->unk30 = *(s32 *)&quad->unkC;
                    shard->unk34 = quad->unk10;
                    shard->unk36 = quad->unk12;
                    shard->unk38 = quad->unk14;
                    shard->unk10 = &arg0->unk1C[func_801A4B08() & 0x3F];
                    arg0->unk18[-1] = -1;
                }
            } else if ((arg0->unk20[0].unk6.byte[0] | arg0->unk20[1].unk6.byte[0] | arg0->unk20[2].unk6.byte[0] | arg0->unk20[3].unk6.byte[0]) < 16 && !(arg0->unk20[0].unk6.byte[0] & arg0->unk20[1].unk6.byte[0] & arg0->unk20[2].unk6.byte[0] & arg0->unk20[3].unk6.byte[0])) {
                gte_ldsxy3(*(s32 *)&arg0->unk20[0].unk0, *(s32 *)&arg0->unk20[1].unk0, *(s32 *)&arg0->unk20[2].unk0);
                gte_nclip();
                gte_stopz(&arg0->unk60);
                if (arg0->unk60 >= 0) {
                    gte_ldsz4(arg0->unk20[0].unk4, arg0->unk20[1].unk4, arg0->unk20[2].unk4, arg0->unk20[3].unk4);
                    gte_avsz4();
                    ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                    *(s32 *)&ft4->x0 = *(s32 *)&arg0->unk20[0].unk0;
                    *(s32 *)&ft4->x1 = *(s32 *)&arg0->unk20[1].unk0;
                    *(s32 *)&ft4->x2 = *(s32 *)&arg0->unk20[2].unk0;
                    *(s32 *)&ft4->x3 = *(s32 *)&arg0->unk20[3].unk0;
                    *(s32 *)&ft4->r0 = quad->unk14 | ((quad->unkE & FUNC_801A4BB4_FLAG_200) << 16);
                    *(s32 *)&ft4->u0 = quad->unk8;
                    *(s32 *)&ft4->u1 = *(s32 *)&quad->unkC;
                    *(u16 *)&ft4->u2 = quad->unk10;
                    *(u16 *)&ft4->u3 = quad->unk12;
                    ft4->tpage &= ~FUNC_801A4BB4_FLAG_200;
                    gte_stotz(&arg0->unk68);
                    addPrim(&arg1[arg0->unk68 >> arg2], ft4);
                    ft4++;
                }
            }
        }
        quad++;
    }
    return ft4;
}

static void *func_801A56A4(EffectMesh *arg0, func_801A4BB4_arg0 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A4BB4_vertex *verts;
    u32 *parts = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 count = *parts++;
    s32 groups;
    s32 i;
    s32 j;
    MATRIX *joint;

    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *parts++);
        verts = arg1->unk4;
        groups = *stream++;
        for (j = 0; j < groups; j++) {
            joint = &joints[*stream++].mtx;
            gte_SetRotMatrix(joint);
            gte_SetTransMatrix(joint);
            func_801A5854(&stream, &verts, arg1);
        }
        // The faces start at the next word.
        stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
        stream += 2;
        arg1->unk8 = *stream++;
        arg1->unkA = *stream;
        stream += 3;
        arg1->unk0 = stream;
        arg4 = func_801A4BB4(arg1, arg2, arg3, arg4);
    }
    return arg4;
}

#ifdef NON_MATCHING
void func_801A5854(s16 **arg0, func_801A4BB4_vertex **arg1, func_801A4BB4_arg0 *arg2) {
    s16 *stream = *arg0;
    func_801A4BB4_vertex *vertex = *arg1;
    s32 count = *stream++;
    s32 i;

    // The match needs both counts to go down.
    for (i = count - 1; i != -1; i--) {
        gte_func_801A459C(stream);
        gte_rt();
        stream += 3;
        gte_stsv(&(vertex++)->unk8);
    }
    *arg0 = stream;
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    vertex = *arg1;
    for (i = count - 1; i != -1; i--) {
        gte_ldv0(&vertex->unk8);
        gte_rtps();
        gte_stsxy(&arg2->unk20[0].unk0);
        gte_stszotz(&arg2->unk20[0].unk4);
        if (arg2->unk20[0].unk4 == 0) {
            vertex->unk6.half = 16;
        } else {
            arg2->unk20[0].unk6.half = 0;
            if (arg2->unk20[0].unk0.vx < arg2->unkC) {
                arg2->unk20[0].unk6.half = 1;
            } else if (arg2->unk20[0].unk0.vx >= arg2->unk10) {
                arg2->unk20[0].unk6.half = 2;
            }
            if (arg2->unk20[0].unk0.vy < arg2->unkE) {
                arg2->unk20[0].unk6.half |= 4;
            } else if (arg2->unk20[0].unk0.vy >= arg2->unk12) {
                arg2->unk20[0].unk6.half |= 8;
            }
            *(s32 *)&vertex->unk0 = *(s32 *)&arg2->unk20[0].unk0;
            *(s32 *)&vertex->unk4 = *(s32 *)&arg2->unk20[0].unk4;
        }
        vertex++;
    }
    *arg1 = vertex;
}
#else
INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5854);
#endif

static s32 *func_801A5A2C(func_801A5A2C_arg0 *arg0, s32 *arg1, s32 arg2, s32 arg3, func_801A4BB4_vertex *arg4, u32 *arg5, s32 arg6) {
    func_801A4BB4_arg0 *work = func_800B3698(sizeof(func_801A4BB4_arg0));
    struct EffectAttachment *attachment = &arg0->unk14;

    work->unk18 = arg1;
    work->unk14 = arg2;
    work->unk16 = arg3;
    work->unk1C = D_801AE680->unk5550;
    func_800BC420(attachment);
    work->unk4 = arg4;
    work->unk10 = 320;
    work->unkC = 0;
    work->unkE = 0;
    work->unk12 = 216;
    D_800FA5F0 = (s32)func_801A56A4(attachment->mesh, work, arg5, arg6, (void *)D_800FA5F0);
    arg1 = work->unk18;
    func_800B36B8(sizeof(func_801A4BB4_arg0));
    return arg1;
}

static void func_801A5B24(func_801A5B24_arg0 *arg0) {
    func_801A4BB4_triangle *triangle = (func_801A4BB4_triangle *)arg0->unk0;
    func_801A4BB4_quad *quad;
    s32 *lengths = arg0->unk4;

    while (--arg0->unkC != 0xFFFF) {
        *arg0->unk8++ = (lengths[triangle->unk0[0] & FUNC_801A4BB4_MASK_FFF] + lengths[triangle->unk0[1] & FUNC_801A4BB4_MASK_FFF] +
                       lengths[triangle->unk0[2] & FUNC_801A4BB4_MASK_FFF]) / 3;
        triangle++;
    }
    quad = (func_801A4BB4_quad *)triangle;
    while (--arg0->unkE != 0xFFFF) {
        *arg0->unk8++ = (lengths[quad->unk0[0] & FUNC_801A4BB4_MASK_FFF] + lengths[quad->unk0[1] & FUNC_801A4BB4_MASK_FFF] +
                         lengths[quad->unk0[2] & FUNC_801A4BB4_MASK_FFF] + lengths[quad->unk0[3] & FUNC_801A4BB4_MASK_FFF]) / 4;
        quad++;
    }
}

static void func_801A5CA4(EffectMesh *arg0, func_801A5B24_arg0 *arg1) {
    s16 *stream;
    s32 *lengths;
    u32 *parts = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 count = *parts++;
    s32 groups;
    s32 i;
    s32 j;
    MATRIX *joint;

    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *parts++);
        lengths = arg1->unk4;
        groups = *stream++;
        for (j = 0; j < groups; j++) {
            joint = &joints[*stream++].mtx;
            gte_SetRotMatrix(joint);
            gte_SetTransMatrix(joint);
            func_801A5E2C(&stream, &lengths, arg1);
        }
        // The faces start at the next word.
        stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
        stream += 2;
        arg1->unkC = *stream++;
        arg1->unkE = *stream;
        stream += 3;
        arg1->unk0 = stream;
        func_801A5B24(arg1);
    }
}

#ifdef NON_MATCHING
void func_801A5E2C(s16 **arg0, s32 **arg1, func_801A5B24_arg0 *arg2) {
    s16 *stream = *arg0;
    s32 *length = *arg1;
    s32 count = *stream++;
    VECTOR squares;

    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rt();
        stream += 3;
        gte_SQR(1);
        gte_stlvnl(&squares);
        *length++ = squares.vx + squares.vy + squares.vz;
    }
    *arg0 = stream;
    *arg1 = length;
}
#else
INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5E2C);
#endif

static s32 *func_801A5EC0(func_801A5A2C_arg0 *arg0, MATRIX *arg1, s32 *arg2) {
    func_801A5B24_arg0 *work = func_800B3698(sizeof(func_801A5B24_arg0));
    struct EffectAttachment *attachment = &arg0->unk14;

    func_800BC420(attachment);
    func_800BD1B4(attachment, arg1);
    work->unk8 = arg2;
    work->unk4 = (s32 *)D_800F085C;
    func_801A5CA4(attachment->mesh, work);
    arg2 = work->unk8;
    func_800B36B8(sizeof(func_801A5B24_arg0));
    return arg2;
}

POLY_F4 *func_801A5F54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

static POLY_F4 *func_801A6010(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, POLY_F4 *arg7) {
    if (arg0 < arg4) {
        return func_801A5F54(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg7);
    }
    if (arg0 >= arg5 + arg4) {
        return func_801A5F54(arg1, arg2, arg3, ONE - ((arg0 + 1 - (arg5 + arg4)) << 12) / arg6, arg7);
    }
    return func_801A5F54(arg1, arg2, arg3, ONE, arg7);
}

static void func_801A60C4(void) {
    func_801A6758_ret *entry;
    s32 i;

    // The match needs the count to go down.
    for (i = 128, entry = D_801AE680->unk8020.particles; i != 0; i--, entry++) {
        entry->unkF = 0;
    }
    D_801ADD38 = D_801AE680->unk8020.particles;
}

void *func_801A6104(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    POLY_FT4 *p = arg3;
    POLY_FT4 *next;
    BattleSprite *sprite = arg0->sprites;
    s32 count = arg0->spriteCount;
    DR_TPAGE *tpage;
    s32 i;
    s32 flags;
    s32 w;
    s32 h;
    s32 uv;

    for (i = 0; i < count; i++, sprite++) {
        arg0->m.m[2][1] = 0;
        arg0->m.m[2][0] = 0;
        arg0->m.m[1][2] = 0;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][2] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[2][2] = ONE;
        flags = sprite->flags;
        arg0->m.m[0][0] = sprite->scaleX;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[1][1] = sprite->scaleY;
        w = sprite->w;
        h = sprite->h;
        arg0->corners[2].vx = -(w << 3);
        arg0->corners[0].vx = -(w << 3);
        arg0->corners[3].vx = w << 3;
        arg0->corners[1].vx = w << 3;
        arg0->corners[1].vy = -(h << 3);
        arg0->corners[0].vy = -(h << 3);
        arg0->corners[3].vy = h << 3;
        arg0->corners[2].vy = h << 3;
        arg0->m.t[0] = (sprite->x << 4) + (w << 3);
        arg0->m.t[1] = (sprite->y << 4) + (h << 3);
        arg0->m.t[2] = 0;
        gte_SetRotMatrix(&arg0->mtx);
        gte_ldclmv(&arg0->m.m[0][0]);
        gte_rtir();
        setlen(p, 9);
        p->r0 = sprite->shade;
        p->g0 = sprite->shade;
        p->b0 = sprite->shade;
        setcode(p, sprite->code);
        gte_stclmv(&arg0->m.m[0][0]);
        gte_ldclmv(&arg0->m.m[0][1]);
        gte_rtir();
        *(u32 *)&p->u0 = *(u32 *)&sprite->u;
        gte_stclmv(&arg0->m.m[0][1]);
        gte_ldclmv(&arg0->m.m[0][2]);
        gte_rtir();
        p->u2 = sprite->u;
        gte_stclmv(&arg0->m.m[0][2]);
        gte_SetTransMatrix(&arg0->mtx);
        gte_ldlv0(arg0->m.t);
        gte_rt();
        p->v1 = sprite->v;
        gte_stlvnl(arg0->m.t);
        gte_SetRotMatrix(&arg0->m);
        gte_SetTransMatrix(&arg0->m);
        gte_ldv3(&arg0->corners[0], &arg0->corners[1], &arg0->corners[2]);
        gte_rtpt();
        uv = sprite->u + w;
        if (uv > 0xFF) {
            uv = 0xFF;
        }
        p->u3 = uv;
        p->u1 = uv;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & FUNC_801A6104_GTE_FLAGS)) {
            p->tpage = flags & BATTLE_SPRITE_TPAGE_MASK;
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            gte_ldv0(&arg0->corners[3]);
            gte_rtps();
            uv = sprite->v + h;
            if (uv > 0xFF) {
                uv = 0xFF;
            }
            p->v3 = uv;
            p->v2 = uv;
            gte_stsxy(&p->x3);
            if (arg0->flags & BATTLE_SPRITE_FLAG_ADDITIVE) {
                next = p + 1;
                setlen(next, 1);
                tpage = (DR_TPAGE *)next;
                next = (POLY_FT4 *)(tpage + 1);
                tpage->code[0] = _get_mode(0, 1, getTPage(0, 1, 0, 0));
                addPrim(&arg1[arg2], tpage);
                addPrim(&arg1[arg2], p);
                p = next;
            } else {
                addPrim(&arg1[arg2], p);
                p++;
            }
        }
    }
    return p;
}

static void func_801A657C(void) {
    BattleSpritePrim *work;
    func_801A6758_ret *entry;
    func_801A657C_anim *anim;
    s32 *word;
    s32 offset;
    s32 frame;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(BattleSpritePrim));
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    entry = D_801AE680->unk8020.particles;
    // The match needs both counts to go down.
    for (i = 128; i != 0; entry++, i--) {
        if (entry->unkF != 0) {
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldv0(&entry->unk4);
            gte_rt();
            gte_stlvnl(work->mtx.t);
            word = (s32 *)&work->mtx;
            for (j = 5; j != 0; j--) {
                *word++ = 0;
            }
            work->mtx.m[0][0] = work->mtx.m[1][1] = work->mtx.m[2][2] = entry->unkA;
            anim = entry->unk0;
            work->anim = (BattleSpriteAnim *)anim;
            frame = (entry->unkF - 1) % anim->unk8 + 1;
            // The match needs a byte offset added to the address as a number.
            offset = (anim->unk8 - frame) * sizeof(s16);
            work->sprites = (BattleSprite *)((u8 *)anim + ((func_801A657C_anim *)((intrptr_t)anim + offset))->unkA[0]);
            work->spriteCount = *(s32 *)work->sprites;
            if (work->spriteCount < 0) {
                work->spriteCount &= 0x7FFFFFFF;
                work->flags |= BATTLE_SPRITE_FLAG_ADDITIVE;
            }
            work->sprites = (BattleSprite *)((s32 *)work->sprites + 1);
            D_800FA5F0 = (s32)func_801A6104(work, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static func_801A6758_ret *func_801A6758(void) {
    func_801A6758_ret *entry = D_801ADD38;
    s32 i;

    if (entry->unkF == 0) {
found:
        if (entry >= &D_801AE680->unk8020.particles[127]) {
            D_801ADD38 = D_801AE680->unk8020.particles;
        } else {
            D_801ADD38 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (i = 128, entry = D_801AE680->unk8020.particles; i != 0; i--, entry++) {
        if (entry->unkF == 0) {
            goto found;
        }
    }
    return NULL;
}

static void func_801A67E0(void) {
    func_801A6758_ret *entry = D_801AE680->unk8020.particles;
    s32 i;

    // The match needs the count to go down.
    for (i = 128; i != 0; i--, entry++) {
        if (entry->unkF != 0) {
            entry->unkF--;
            entry->unk4 += entry->unkC << 2;
            entry->unk6 += entry->unkD << 2;
            entry->unk8 += entry->unkE << 2;
        }
    }
}

static s32 func_801A6864(func_801A6864_arg0 *arg0) {
    func_801A2BB8_arg2 req;
    func_801A6758_ret *particle;
    s32 *distances;
    s32 level;
    s32 angle;
    s32 radius;
    s32 frame;
    s32 i;
    s32 j;

    frame = arg0->unkC;
    if ((u32)frame < 92) {
        if (frame == 0) {
            effectPoseInit(&D_801A7784, arg0->unk1C, sizeof(arg0->unk1C));
        }
        req.unk0.vx = D_801ADD48->pos.vx;
        req.unk0.vy = 0;
        req.unk0.vz = D_801ADD48->pos.vz;
        req.unk8 = D_801A70CC;
        req.unkC = -0x80;
        req.unk10 = D_801AE680->unk6000.verts;
        req.unkE = frame << 4;
        effectPoseWalk(arg0->unk1C, func_801A2BB8, (EffectDrawRequest *)&req);
    }
    frame = arg0->unkC - 55;
    if (frame == 0) {
        D_801ADD48->flags &= ~BATTLE_SLOT_FLAG_UNK08;
    }
    if ((u32)frame < 30) {
        func_801A4394(D_801ADD48, 0, D_800F085C);
        D_801ADD48->flags |= BATTLE_SLOT_FLAG_UNK04;
    } else if (frame == 30) {
        D_801ADD48->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    }
    frame = arg0->unkC - 73;
    if ((u32)frame < 35) {
        level = frame * 560;
        if (level > 6000) {
            level = 6000;
        }
        level = level * level >> 12;
        distances = func_801A5A2C((func_801A5A2C_arg0 *)&D_800EF738[1], D_801AE680->unk5A50, level, 63, D_801AE680->unk6000.points, &D_800FA5E8->unk4064[1], 16);
        func_801A5A2C((func_801A5A2C_arg0 *)&D_800EF738[2], distances, level, 63, D_801AE680->unk6000.points, D_800FA5E8->ot, 0);
        D_800EF738[1].unk001_1 = 0;
        D_800EF738[2].unk001_1 = 0;
    } else {
        D_800EF738[1].unk001_1 = 1;
        D_800EF738[2].unk001_1 = 1;
    }
    if (arg0->unkC < 48) {
        func_801A657C();
    }
    func_801A4534();
    frame = arg0->unkC - 94;
    if ((u32)frame < 32) {
        D_801ADD40 = func_801A6010(frame, 255, 255, 255, 14, 4, 14, D_801ADD40);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801A73E0, 0, 0x80);
    }
    if (arg0->unkC == 122) {
        stopVibration(arg0->unk10);
    }
    if (arg0->unkC < 47) {
        func_801A67E0();
    }
    func_801A4910();
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        if (D_800EEC5C & BATTLE_STATE_UNK001) {
            return 0;
        }
        if (func_800C5490() < 0) {
            return 0;
        }
    }
    if (arg0->unkC == 50) {
        func_8013ECA8(0, D_801AE680->unk8020.bytes);
    } else if (arg0->unkC == 110) {
        if (func_800C5490() < 0) {
            return 0;
        }
        func_8013ECDC(0, D_801AE680->unk8020.bytes);
        D_801ADD48->flags |= BATTLE_SLOT_FLAG_UNK20;
        for (j = 0; j < D_800EF2D0_COUNT; j++) {
            D_800EF2D0[j].unk02C.cv = D_800E3E80;
        }
    }
    frame = arg0->unkC - 94;
    if ((u32)frame < 32) {
        D_801ADD48->mtx.t[2] = D_801ADD48->pos.vz = frame * -1400 / 31 - 2000;
    }
    frame = arg0->unkC;
    if ((u32)frame < 30) {
        angle = rand();
        // The match needs the count to go down.
        for (i = 4; i != 0; i--) {
            particle = func_801A6758();
            if (particle == NULL) {
                break;
            }
            radius = rand() & 0x7FF;
            particle->unk4 = D_801ADD48->pos.vx + rsin(angle) * radius / ONE;
            particle->unk8 = D_801ADD48->pos.vz + rcos(angle) * radius / ONE;
            angle += 0x400;
            particle->unk6 = 0;
            particle->unk0 = &D_801A75A4;
            particle->unkC = (rand() & 3) - 2;
            particle->unkE = (rand() & 3) - 2;
            particle->unkD = -(rand() & 0x1F) - 16;
            particle->unkA = 0x800;
            particle->unkF = 18;
        }
    }
    if (arg0->unkC >= 126) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A6E00(func_801A6E00_arg0 *arg0) {
    MATRIX m;
    func_801A6864_arg0 *task;
    s32 running;

    if (arg0->unkE != 0) {
        D_801ADD40 = D_801AE680->unk3F020[0];
        arg0->unkE = 0;
    } else {
        D_801ADD40 = D_801AE680->unk3F020[1];
        arg0->unkE = 1;
    }
    // Two ifs: joined with &&, gcc tests both fields as one word.
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_801A60C4();
            func_801A446C();
            func_800B2A00(&D_801ADD5C, &D_801ADD8C, sizeof(D_801ADD8C), 1);
            task = func_800B2A84(&D_801ADD5C, func_801A6864);
            effectFillWords((s32 *)&task->unkC, 0, 0x239);
            task->unk10 = startVibration(D_801A70D8, 1, 0x80);
            m.m[0][0] = m.m[2][2] = 0x400;
            m.m[1][1] = 0x800;
            m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][2] = m.m[2][0] = m.m[2][1] = 0;
            m.t[0] = -D_801ADD48->pos.vx / 4;
            m.t[1] = 0;
            m.t[2] = -D_801ADD48->pos.vz / 4;
            func_801A5EC0((func_801A5A2C_arg0 *)&D_800EF738[2], &m, func_801A5EC0((func_801A5A2C_arg0 *)&D_800EF738[1], &m, D_801AE680->unk5A50));
        }
    }
    if (arg0->unkF != 0) {
        func_801A2990(&D_800F02C8, &D_801AE684);
        running = func_800B2B68(&D_801ADD5C);
    }
    if (arg0->unkF != 0 && running == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A7000(EffectAnimSet *arg0) {
    func_801A6E00_arg0 *task;

    D_801AE680 = &D_801AE6A4;
    D_801ADD44 = arg0;
    D_801ADD48 = &D_800EF2D0[arg0->slot];
    D_801ADD48->pos.vz = -2000;
    D_801ADD48->flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
    func_800B2A00(&D_801ADD6C, &D_801ADD7C, sizeof(D_801ADD7C), 1);
    task = func_800B2A84(&D_801ADD6C, func_801A6E00);
    effectFillWords((s32 *)&task->unkC, 0, 1); // clears unkC to unkF as one word
    func_800C3BE0(D_801A71F0);
    return &D_801ADD6C;
}
