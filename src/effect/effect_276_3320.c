/**
 * @file effect_276_3320.c
 * @brief X-ATM092 Death
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/pose.h"
#include "effect/effect_276_20E0.h"
#include "effect/gte_func_801A459C.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_276_3320.h"

#define FUNC_801A3A78_FLAG_1 0x1
#define FUNC_801A3A78_FLAG_2 0x2
#define FUNC_801A3A78_FLAG_4 0x4
#define FUNC_801A3A78_FLAG_8 0x8
#define FUNC_801A3A78_FLAG_10 0x10

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A70CC_arg0;

// A projected vertex: its screen position, its depth and which screen edges it is outside of.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 unk6[2];
} func_801A3A78_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A3A78_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ func_801A3A78_vertex unk1C[4];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x4];
    /** 0x44 */ s32 unk44;
} func_801A3320_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ SVECTOR unkE;
    /** 0x16 */ u8 pad16[0x2];
    /** 0x18 */ s32 unk18[1];
} func_801A3F4C_arg0;

typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A4460_arg0;

typedef struct {
    /** 0x0000 */ u8 pad0[0x4084];
    /** 0x4084 */ SVECTOR unk4084[1];
} D_801AE304_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_801A54F8_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x6];
    /** 0x06 */ s16 unk6;
    /** 0x08 */ u8 pad8[0x40];
} func_801A596C_ret;

typedef struct {
    /** 0x00 */ u8 pad0[0x50];
    /** 0x50 */ func_801A596C_ret *unk50;
    /** 0x54 */ func_801A596C_ret unk54[128];
} func_801A596C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
} func_801A3E54_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ SVECTOR unk10;
} func_801A41CC_arg0;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A4C90_arg0_unk1C;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ SVECTOR *unk10;
    /** 0x14 */ SVECTOR *unk14;
    /** 0x18 */ EffectMesh *unk18;
    /** 0x1C */ func_801A4C90_arg0_unk1C unk1C[8];
} func_801A4C90_arg0;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u8 padC[0x4];
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u8 pad14[0x4];
    /** 0x18 */ s32 unk18;
} func_801A5A00_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A3320_arg0 unk20;
    /** 0x68 */ u8 pad68[0x4];
} func_801A3BC0_work;

// The halfword behind a joint's rotation, which MATRIX doesn't use, says how the joint is drawn.
typedef union {
    MATRIX mtx;
    s16 halves[16];
} func_801A3854_matrix;

#define FUNC_801A3854_MATRIX_MARK 9

extern BattleSpriteAnim D_801A7490;
extern BattleSpriteAnim D_801A763C;
extern BattleSpriteAnim D_801A77B4;
extern func_800B2A84_List D_801A96EC;
extern func_800B2A84_List D_801A96FC;
extern func_800B2A84_List D_801A971C;
extern func_800B2A84_List D_801A972C;
extern u8 D_801AA184[][128];
extern u8 D_801A9068[];
extern func_800B2A84_List D_801A974C;
extern D_801AE304_Struct D_801AE304;
extern EffectAnimSet *D_801D6B24;
extern BattleEffectSlot *D_801D6B28;
extern func_801A70CC_arg0 D_801D6B34;
extern s32 D_801D6B4C;
extern D_801AE304_Struct *D_801D6B50;

void *func_801A3854(EffectMesh *arg0, func_801A3320_arg0 *arg1, u32 *arg2, s32 arg3, void *arg4);
void func_801A3A78(s16 **arg0, func_801A3A78_vertex **arg1, func_801A3320_arg0 *arg2);
s32 func_801A4C90(func_801A4C90_arg0 *arg0);
void func_801A5A00(func_801A5A00_arg0 *arg0);
void func_801A6590(s16 **arg0, SVECTOR **arg1, func_801A5A00_arg0 *arg2);
void func_801A407C(BattleEffectSlot *arg0, s32 arg1, s32 arg2, SVECTOR *arg3);
s32 func_801A4C64(void);
s32 func_801A54F8(func_801A54F8_arg0 *arg0);
s32 func_801A70CC(func_801A70CC_arg0 *arg0);
void func_801A6384(EffectMesh *arg0, func_801A5A00_arg0 *arg1);
s32 func_801A5240(EffectMesh *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_801A3BC0(BattleEffectSlot *arg0, u8 *arg1);

void *func_801A3320(func_801A3320_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A3A78_vertex *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6[0] | arg0->unk1C[1].unk6[0] | arg0->unk1C[2].unk6[0]) < 0x10 && !(arg0->unk1C[0].unk6[0] & arg0->unk1C[1].unk6[0] & arg0->unk1C[2].unk6[0])) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                u32 code;

                gte_ldsz3(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4);
                gte_avsz3();
                ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                // The match needs the code in a local first.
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
                addPrim(&arg1[arg0->unk44 >> arg2], ft3);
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
        if ((arg0->unk1C[0].unk6[0] | arg0->unk1C[1].unk6[0] | arg0->unk1C[2].unk6[0] | arg0->unk1C[3].unk6[0]) < 0x10 && !(arg0->unk1C[0].unk6[0] & arg0->unk1C[1].unk6[0] & arg0->unk1C[2].unk6[0] & arg0->unk1C[3].unk6[0])) {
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
                addPrim(&arg1[arg0->unk44 >> arg2], ft4);
                ft4++;
            }
        }
        quad++;
    }
    return ft4;
}

void *func_801A3854(EffectMesh *arg0, func_801A3320_arg0 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A3A78_vertex *out;
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    func_801A3854_matrix *matrix;
    s32 parts = *part++;
    s32 groups;
    s32 count;
    s32 bit;
    s32 i;
    s32 j;

    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        bit = 1 << i;
        if (arg1->unk18 & bit) {
            out = arg1->unk4;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                matrix = (func_801A3854_matrix *)&joints[*stream++].mtx;
                if (matrix->halves[FUNC_801A3854_MATRIX_MARK] == 0) {
                    gte_SetRotMatrix(matrix);
                    gte_SetTransMatrix(matrix);
                    func_801A3A78(&stream, &out, arg1);
                } else {
                    count = *stream++;
                    stream += count * 3;
                    // The match needs the loop to count down.
                    while (--count != -1) {
                        *(s16 *)out->unk6 = FUNC_801A3A78_FLAG_10;
                        out++;
                    }
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            stream += 4;
            arg1->unk0 = stream;
            arg4 = func_801A3320(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

void func_801A3A78(s16 **arg0, func_801A3A78_vertex **arg1, func_801A3320_arg0 *arg2) {
    func_801A3A78_vertex *out = *arg1;
    s16 *stream = *arg0;
    s32 count;

    count = *stream++;
    // The match needs the loop to count down.
    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rtps();
        stream += 3;
        gte_stsxy(&arg2->unk1C[0].unk0);
        gte_stszotz(&arg2->unk1C[0].unk4);
        if (arg2->unk1C[0].unk4 == 0) {
            // Both bytes of unk6 are stored as one halfword.
            *(s16 *)out->unk6 = FUNC_801A3A78_FLAG_10;
        } else {
            *(u16 *)arg2->unk1C[0].unk6 = 0;
            if (arg2->unk1C[0].unk0.vx < arg2->unkC) {
                *(u16 *)arg2->unk1C[0].unk6 = FUNC_801A3A78_FLAG_1;
            } else if (arg2->unk1C[0].unk0.vx >= arg2->unk10) {
                *(u16 *)arg2->unk1C[0].unk6 = FUNC_801A3A78_FLAG_2;
            }
            if (arg2->unk1C[0].unk0.vy < arg2->unkE) {
                *(u16 *)arg2->unk1C[0].unk6 |= FUNC_801A3A78_FLAG_4;
            } else if (arg2->unk1C[0].unk0.vy >= arg2->unk12) {
                *(u16 *)arg2->unk1C[0].unk6 |= FUNC_801A3A78_FLAG_8;
            }
            *out = arg2->unk1C[0];
        }
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}

void func_801A3BC0(BattleEffectSlot *arg0, u8 *arg1) {
    struct EffectAttachment *attach;
    func_801A3BC0_work *work = func_800B3698(sizeof(func_801A3BC0_work));
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    s32 count;
    u8 id;

    attach = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 16, D_800FA5F0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unkC = 0;
    work->unk20.unkE = 0;
    work->unk20.unk10 = 320;
    work->unk20.unk12 = 216;
    work->unk20.unk4 = (func_801A3A78_vertex *)D_800F085C;
    work->unk20.unk14 = arg0->unk028.word;
    work->unk20.unk18 = arg0->unk07C;
    skeleton = attach->mesh->skeleton;
    joint = skeleton->joints;
    // The match needs both loops to count down.
    count = skeleton->count;
    while (--count != -1) {
        ((func_801A3854_matrix *)&joint->mtx)->halves[FUNC_801A3854_MATRIX_MARK] = 0;
        joint++;
    }
    joint = skeleton->joints;
    count = skeleton->count;
    while (--count != -1) {
        id = *arg1++;
        if (id != 0xFF) {
            ((func_801A3854_matrix *)&joint[id].mtx)->halves[FUNC_801A3854_MATRIX_MARK] = 1;
        }
    }
    D_800FA5F0 = (s32)func_801A3854(attach->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
    func_800BC420(attach);
    func_800B36B8(sizeof(func_801A3BC0_work));
}

s32 func_801A3D5C(func_801A3E54_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, arg0->unk1A, -(arg0->unk1A >> 2));
    head = &D_801D6B48;
    prim->anim = &D_801A7490;
    prim->frame = arg0->unkC.pad >> 1;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk16;
    arg0->unkC.vz += arg0->unk18;
    arg0->unk16 += 16;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

s32 func_801A3E54(func_801A3E54_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, arg0->unk1A, -(arg0->unk1A >> 2));
    head = &D_801D6B48;
    prim->anim = &D_801A763C;
    prim->frame = arg0->unkC.pad >> 1;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk16;
    arg0->unkC.vz += arg0->unk18;
    arg0->unk16 -= 5;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 28 ? 2 : 0;
}

s32 func_801A3F4C(func_801A3F4C_arg0 *arg0) {
    func_801A2398_arg2 req;

    req.unk0 = arg0->unkE;
    req.unk8.vx = req.unk8.vy = req.unk8.vz = arg0->unkE.pad;
    req.unk18 = -0x80;
    req.unk1C = D_801D6B50->unk4084;
    effectPoseWalk(arg0->unk18, func_801A2398, (EffectDrawRequest *)&req);
    arg0->unkC++;
    return arg0->unkC >= 16 ? 2 : 0;
}

s32 func_801A3FE8(BattleEffectSlot *arg0, s32 arg1) {
    EffectMesh *mesh = arg0->unk060.mesh;
    u32 *parts = mesh->parts;
    s32 count = *parts++;
    s16 *stream;
    s32 groups;
    s32 joint;
    s32 points;
    s32 total = 0;
    s32 i;
    s32 j;

    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *parts);
        parts++;
        groups = *stream++;
        for (j = 0; j < groups; j++) {
            joint = *stream++;
            points = *stream++;
            if (joint == arg1) {
                total += points;
            }
            stream += points * 3;
        }
    }
    return total;
}

void func_801A407C(BattleEffectSlot *arg0, s32 arg1, s32 arg2, SVECTOR *arg3) {
    EffectMesh *mesh = arg0->unk060.mesh;
    EffectJoint *joints = mesh->skeleton->joints;
    u32 *offset = mesh->parts;
    s32 partCount = *offset++;
    s32 groupCount;
    s32 vertexCount;
    s32 i;
    s32 j;
    s32 index;
    s16 *stream;
    MATRIX *matrix;

    for (i = 0; i < partCount; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *offset++);
        groupCount = *stream++;
        for (j = 0; j < groupCount; j++) {
            index = *stream++;
            vertexCount = *stream++;
            if (index == arg1) {
                if (arg2 < vertexCount) {
                    matrix = &joints[arg1].mtx;
                    gte_SetRotMatrix(matrix);
                    gte_SetTransMatrix(matrix);
                    stream += arg2 * 3;
                    gte_func_801A459C(stream);
                    gte_rt();
                    gte_stsv(arg3);
                    return;
                }
                arg2 -= vertexCount;
            }
            stream += vertexCount * 3;
        }
    }
}

s32 func_801A41CC(func_801A41CC_arg0 *arg0) {
    BattleSpritePrim *prim;
    func_801A3E54_arg0 *part;
    void **head;
    s32 count;
    s32 frame;
    u32 offset;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D6B48;
    prim->anim = &D_801A77B4;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (arg0->unkC == 5) {
        count = arg0->unkF & 0xF;
        frame = arg0->unkF >> 4;
        while (--count != -1) {
            part = func_800B2A84(&D_801A96EC, func_801A3E54);
            if (part != NULL) {
                part->unkC = arg0->unk10;
                offset = func_801A4C64() & 0xFF;
                part->unkC.vy = part->unkC.vy - 0x80 - offset;
                part->unkC.pad = frame;
                part->unk14 = (func_801A4C64() & 0x7F) - 0x40;
                part->unk18 = (func_801A4C64() & 0x7F) - 0x40;
                part->unk16 = -50;
                part->unk1A = (func_801A4C64() & 0x7FF) + 0x1000;
            }
        }
    }
    arg0->unkC += arg0->unkE;
    return arg0->unkC >= 14 ? 2 : 0;
}

void func_801A4368(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_801A41CC_arg0 *part;
    s32 total = func_801A3FE8(D_801D6B28, arg0);

    while (--arg4 != -1) {
        part = func_800B2A84(&D_801A96FC, func_801A41CC);
        if (part == NULL) {
            break;
        }
        func_801A407C(D_801D6B28, arg0, func_801A4C64() * total >> 15, &part->unk10);
        part->unk10.pad = arg2 << 6;
        part->unkC = 0;
        part->unkE = arg3;
        part->unkF = arg5;
    }
}

void func_801A4460(func_801A4460_arg0 *arg0, func_801A4460_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 dx;
    s32 dy;
    s32 absY;
    s32 absX;
    s32 stepX;
    s32 stepY;
    s32 length;
    s32 push;

    if (arg0->unk4 < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk4 < 0) {
            return;
        }
        dy = arg1->unk0.vx - arg0->unk0.vx;
        absY = dy < 0 ? -dy : dy;
        if (absY >= 128) {
            absY = 127;
        }
        dx = arg0->unk0.vy - arg1->unk0.vy;
        absX = dx < 0 ? -dx : dx;
        if (absX >= 128) {
            absX = 127;
        }
        length = D_801AA184[absX][absY];
        if (arg2 != NULL) {
            if (length == 0) {
                dx = arg3->vx = arg2->vx;
                dy = arg3->vy = arg2->vy;
            } else {
                stepX = (dx << 12) / length;
                stepY = (dy << 12) / length;
                dx = stepX + arg2->vx;
                dy = stepY + arg2->vy;
                arg3->vx = stepX;
                arg3->vy = stepY;
                if (dx == 0 && dy == 0) {
                    dx = stepX * 2;
                    dy = stepY * 2;
                }
                length = (dx * dx + dy * dy) >> 13;
                length = 0x4000 - length;
                dx = (dx * length) >> 13;
                dy = (dy * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk4 = -1;
                return;
            }
            dx = (dx << 12) / length;
            dy = (dy << 12) / length;
            arg3->vx = dx;
            arg3->vy = dy;
        }
        push = (arg1->unk6 << 5) / (arg0->unk4 + 0x400);
        dx = (dx * push) >> 12;
        dy = (dy * push) >> 12;
    } else {
        dx = dy = 0;
    }
    arg0->unk8.vx = arg0->unk0.vx + dx;
    arg0->unk0.vx -= dx;
    arg0->unk8.vy = arg0->unk0.vy + dy;
    arg0->unk0.vy -= dy;
}

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A4674);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A48BC);

s32 func_801A4C64(void) {

    return D_801D6B4C = (D_801D6B4C * 128 - D_801D6B4C - D_801D6B4C - D_801D6B4C + 14) & 0x7FFF;
}

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A4C90);

s32 func_801A5240(EffectMesh *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    SVECTOR *from = &arg1[arg2 * 3];
    SVECTOR *to = &arg1[arg3 * 3];
    func_801A4C90_arg0 *task;
    func_801A4C90_arg0_unk1C *entry;
    s32 dx = from[0].vx + from[1].vx + from[2].vx;
    s32 dy = from[0].vy + from[1].vy + from[2].vy;
    s32 dz = from[0].vz + from[1].vz + from[2].vz;
    s32 x;
    s32 y;
    s32 z;
    s32 i;

    x = to[0].vx + to[1].vx + to[2].vx;
    y = to[0].vy + to[1].vy + to[2].vy;
    z = to[0].vz + to[1].vz + to[2].vz;
    dx -= x;
    if (dx < 0) {
        dx = -dx;
    }
    dy -= y;
    if (dy < 0) {
        dy = -dy;
    }
    dz -= z;
    if (dz < 0) {
        dz = -dz;
    }
    if (dx < 256 && dy < 256 && dz < 256) {
        return 0;
    }
    task = func_800B2A84(&D_801A971C, func_801A4C90);
    if (task != NULL) {
        entry = task->unk1C;
        task->unkC = 0;
        task->unkE = arg4;
        task->unkF = arg5;
        task->unk10 = from;
        task->unk14 = to;
        task->unk18 = arg0;
        for (i = 0; i < 8; i++, entry++) {
            entry->unk0 = (u32)(rsin(i * 2048 / 7) * 65) >> 10;
            entry->unk2 = 128;
            entry->unk4 = 0;
        }
    }
    return 1;
}

void func_801A5420(s32 arg0, s32 arg1, SVECTOR *arg2) {
    SVECTOR pos;
    EffectJoint *parent;
    EffectJoint *joints = D_801D6B28->unk060.mesh->skeleton->joints;
    EffectJoint *joint = &joints[arg0];

    *(s32 *)&pos = 0; // vx and vy
    if (joint->unk000 >= 0) {
        parent = joints + joint->unk000;
        pos.vz = parent->unk002 * arg1 >> 12;
    } else {
        pos.vz = 0;
    }
    SetRotMatrix(&joint->mtx);
    SetTransMatrix(&joint->mtx);
    gte_ldv0(&pos);
    gte_rt();
    gte_stsv(arg2);
}

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A54F8);

void func_801A5924(s32 arg0) {
    func_801A54F8_arg0 *task = func_800B2A84(&D_801A972C, func_801A54F8);

    if (task != NULL) {
        task->unkC = 0;
        task->unk10 = arg0;
    }
}

func_801A596C_ret *func_801A596C(func_801A596C_arg0 *arg0) {
    func_801A596C_ret *entry = arg0->unk50;
    s32 i;

    if (entry->unk6 == 0) {
found:
        if (entry >= &arg0->unk54[127]) {
            arg0->unk50 = arg0->unk54;
        } else {
            arg0->unk50 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (entry = arg0->unk54, i = 128; i != 0; i--, entry++) {
        if (entry->unk6 == 0) {
            goto found;
        }
    }
    return NULL;
}

s32 func_801A59D4(void) {

    return D_801D6B4C = (D_801D6B4C * 128 - D_801D6B4C - D_801D6B4C - D_801D6B4C + 14) & 0x7FFF;
}

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A5A00);

void func_801A6384(EffectMesh *arg0, func_801A5A00_arg0 *arg1) {
    s16 *stream;
    SVECTOR *out;
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    func_801A3854_matrix *matrix;
    s32 parts = *part++;
    s32 groups;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        if (arg1->unk10 & (1 << i)) {
            out = arg1->unk4;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                matrix = (func_801A3854_matrix *)&joints[*stream++].mtx;
                if (matrix->halves[FUNC_801A3854_MATRIX_MARK] != 0) {
                    gte_SetRotMatrix(matrix);
                    gte_SetTransMatrix(matrix);
                    func_801A6590(&stream, &out, arg1);
                } else {
                    count = *stream++;
                    stream += count * 3;
                    // The match needs the loop to count down.
                    while (--count != -1) {
                        out->pad = 1;
                        out++;
                    }
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            stream += 4;
            arg1->unk0 = stream;
            func_801A5A00(arg1);
            if (arg1->unk18 <= 0) {
                return;
            }
        }
    }
}

#ifdef NON_MATCHING
void func_801A6590(s16 **arg0, SVECTOR **arg1, func_801A5A00_arg0 *arg2) {
    s16 *stream = *arg0;
    SVECTOR *out = *arg1;
    s32 count;
    s32 i;

    count = *stream++;
    for (i = 0; i < count; i++) {
        gte_func_801A459C(stream);
        gte_rt();
        stream += 3;
        out->pad = 0;
        gte_stsv(out);
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}
#else
INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A6590);
#endif

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A6618);

POLY_F4 *func_801A6880(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A693C);

INCLUDE_ASM("asm/ovl/effect_276/nonmatchings/effect_276_3320", func_801A70CC);

func_800B2A84_List *func_801A73AC(EffectAnimSet *arg0) {
    func_801A70CC_arg0 *task;

    func_800BB084(&D_801AE304);
    D_801D6B50 = &D_801AE304;
    D_801D6B4C = 0;
    D_801D6B24 = arg0;
    D_801D6B28 = &D_800EF2D0[arg0->slot];
    D_801D6B28->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    func_800B2A00(&D_801A974C, &D_801D6B34, sizeof(D_801D6B34), 1);
    task = func_800B2A84(&D_801A974C, func_801A70CC);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A9068);
    return &D_801A974C;
}
