/**
 * @file effect_114_3144.c
 * @brief Zombie
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/pose.h"
#include "effect/effect_114_20E0.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libgpu.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_114_3144.h"
#include "effect/gte_func_801A459C.h"

#define FUNC_801A3D74_FLAG_1 0x1
#define FUNC_801A3D74_FLAG_2 0x2
#define FUNC_801A3D74_FLAG_4 0x4
#define FUNC_801A3D74_FLAG_8 0x8
#define FUNC_801A3D74_FLAG_10 0x10

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4400_arg0;

// A projected vertex: its screen position, its depth and which screen edges it is outside of.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 unk6[2];
} func_801A3D74_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A3D74_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u8 padC[0x8];
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ func_801A3D74_vertex unk24[4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ u8 pad50[0xC];
    /** 0x5C */ s16 unk5C;
    /** 0x5E */ u8 pad5E[0x6];
    /** 0x64 */ s16 unk64;
    /** 0x66 */ s16 unk66;
    /** 0x68 */ s32 unk68;
} func_801A3BB4_arg1;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A3BB4_arg1 unk20;
} func_801A3F74_work;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ s32 unk1C[445];
} func_801A4188_arg0;

typedef struct {
    /** 0x0000 */ func_801A4188_arg0 unk0[3];
    /** 0x1530 */ SVECTOR unk1530[26];
    /** 0x1600 */ u8 unk1600[2][0x18000];
} D_801A86F8_Struct;

extern EffectPoseModel D_801A46C4;
extern u8 D_801A7C90[];
extern u8 D_801A85EC[];
extern func_800B2A84_List D_801A86D8;
extern func_800B2A84_List D_801A86E8;
extern D_801A86F8_Struct D_801A86F8;
extern s16 D_801D9CF8[];
extern SVECTOR D_801DBCF8;
extern CVECTOR D_801DBD00;
extern EffectAnimSet *D_801DBD04;
extern func_801A4400_arg0 D_801DBD14;
extern D_801A86F8_Struct *D_801DBD2C;

EffectTri *func_801A3144(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
void *func_801A36A0(func_801A3BB4_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A3BB4(EffectMesh *arg0, func_801A3BB4_arg1 *arg1, u32 *arg2, s32 arg3, void *arg4);
void func_801A3D74(s16 **arg0, func_801A3D74_vertex **arg1, func_801A3BB4_arg1 *arg2);
void func_801A3F48(s32 *arg0, s32 *arg1, s32 arg2);
void func_801A3F74(BattleEffectSlot *arg0, SVECTOR *arg1, CVECTOR *arg2, s32 arg3, s32 arg4, s32 arg5);
s32 func_801A4188(func_801A4188_arg0 *arg0);
s32 func_801A4400(func_801A4400_arg0 *arg0);

#define FUNC_801A3144_SCREEN_HEIGHT 216

#define FUNC_801A3144_SCREEN_WIDTH 320

#define FUNC_801A3144_GTE_FLAG_40000 0x40000

#define FUNC_801A3144_GTE_FLAG_20000 0x20000

#define FUNC_801A3144_FLAG_80 0x80

#define FUNC_801A3144_FLAG_40 0x40

#define FUNC_801A3144_FLAG_20 0x20

#define FUNC_801A3144_FLAG_10 0x10

#define FUNC_801A3144_FLAG_8 0x8

#define FUNC_801A3144_FLAG_4 0x4

#define FUNC_801A3144_FLAG_2 0x2

#define FUNC_801A3144_FLAG_1 0x1

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
} func_801A3144_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
    /** 0x28 */ u32 unk28;
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ u32 unk30;
} func_801A3144_packet;

EffectTri *func_801A3144(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A3144_rec *rec;
    func_801A3144_packet *p;
    func_801A3144_packet *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 *verts;
    s32 *data;

    data = arg0->cursor;
    count = *data;
    verts = (s32 *)arg0->verts;
    arg0->cursor = data + 1;
    rec = (func_801A3144_rec *)(data + 1);
    p = (func_801A3144_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 12);
        p->unk4 = rec->unk0;
        p->unkC = rec->unkC;
        p->unk18 = rec->unk10;
        uv = rec->unk14;
        p->unk24 = uv;
        p->unk30 = uv >> 16;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & (FUNC_801A3144_GTE_FLAG_20000 | FUNC_801A3144_GTE_FLAG_40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            if (p->unk8 > FUNC_801A3144_SCREEN_WIDTH) {
                clip = FUNC_801A3144_FLAG_1;
            }
            if (p->unk14 > FUNC_801A3144_SCREEN_WIDTH) {
                clip |= FUNC_801A3144_FLAG_2;
            }
            if (p->unk20 > FUNC_801A3144_SCREEN_WIDTH) {
                clip |= FUNC_801A3144_FLAG_4;
            }
            if (p->unkA > FUNC_801A3144_SCREEN_HEIGHT) {
                clip |= FUNC_801A3144_FLAG_10;
            }
            if (p->unk16 > FUNC_801A3144_SCREEN_HEIGHT) {
                clip |= FUNC_801A3144_FLAG_20;
            }
            if (p->unk22 > FUNC_801A3144_SCREEN_HEIGHT) {
                clip |= FUNC_801A3144_FLAG_40;
            }
            gte_stsxy(&p->unk2C);
            gte_avsz4();
            if (p->unk2C > FUNC_801A3144_SCREEN_WIDTH) {
                clip |= FUNC_801A3144_FLAG_8;
            }
            if (p->unk2E > FUNC_801A3144_SCREEN_HEIGHT) {
                clip |= FUNC_801A3144_FLAG_80;
            }
            if ((clip & (FUNC_801A3144_FLAG_1 | FUNC_801A3144_FLAG_2 | FUNC_801A3144_FLAG_4 | FUNC_801A3144_FLAG_8)) != (FUNC_801A3144_FLAG_1 | FUNC_801A3144_FLAG_2 | FUNC_801A3144_FLAG_4 | FUNC_801A3144_FLAG_8) &&
                (clip & (FUNC_801A3144_FLAG_10 | FUNC_801A3144_FLAG_20 | FUNC_801A3144_FLAG_40 | FUNC_801A3144_FLAG_80)) != (FUNC_801A3144_FLAG_10 | FUNC_801A3144_FLAG_20 | FUNC_801A3144_FLAG_40 | FUNC_801A3144_FLAG_80)) {
                gte_stotz(&arg0->otz);
                if (arg0->depth != 0) {
                    gte_ldfcb(arg0->color.r, arg0->color.g, arg0->color.b);
                    gte_ldrgb3(&rec->unk18, &rec->unk1C, &rec->unk20);
                    gte_lddp(arg0->depth);
                    gte_dpct();
                    gte_strgb3(&p->unk10, &p->unk1C, &p->unk28);
                    gte_ldrgb(&p->unk4);
                    gte_dpcs();
                    gte_strgb(&p->unk4);
                } else {
                    p->unk10 = rec->unk18;
                    p->unk1C = rec->unk1C;
                    p->unk28 = rec->unk20;
                }
                arg0->otz += arg0->unk018;
                if (arg0->otz < 0) {
                    arg0->otz = 0;
                }
                poly = p;
                p++;
                tpage = (DR_TPAGE *)p;
                p = (func_801A3144_packet *)(tpage + 1);
                ot = &arg1[arg0->otz >> arg2];
                setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                addPrim(ot, tpage);
                addPrim(ot, poly);
            }
        }
    }
    arg0->cursor = (s32 *)rec;
    return (EffectTri *)p;
}

EffectTri *func_801A3508(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    s32 *data;
    s32 *entry;
    s32 first;
    s32 count;

    data = arg0->stream;
    data = (s32 *)((u8 *)data + *data);
    arg0->cursor = data;
    first = *data;
    arg0->cursor = first == 0 ? data + 1 : (s32 *)((u8 *)data + (first * 12 + 4));
    entry = arg0->cursor;
    count = *entry;
    arg0->cursor = count == 0 ? entry + 1 : (s32 *)((u8 *)entry + (count * 12 + 4));
    entry = arg0->cursor;
    count = *entry;
    arg0->cursor = count == 0 ? entry + 1 : (s32 *)((u8 *)entry + (count * 20 + 4));
    entry = arg0->cursor;
    count = *entry;
    arg0->cursor = count == 0 ? entry + 1 : (s32 *)((u8 *)entry + (count * 24 + 4));
    entry = arg0->cursor;
    count = *entry;
    arg0->cursor = count == 0 ? entry + 1 : (s32 *)((u8 *)entry + (count * 20 + 4));
    entry = arg0->cursor;
    count = *entry;
    arg0->cursor = count == 0 ? entry + 1 : (s32 *)((u8 *)entry + (count * 24 + 4));
    entry = arg0->cursor;
    count = *entry;
    arg0->cursor = count == 0 ? entry + 1 : (s32 *)((u8 *)entry + (count * 28 + 4));
    return func_801A3144(arg0, arg1, arg2, arg3);
}

void *func_801A36A0(func_801A3BB4_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A3D74_vertex *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk24[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk24[0].unk6[0] | arg0->unk24[1].unk6[0] | arg0->unk24[2].unk6[0]) < 0x10 && !(arg0->unk24[0].unk6[0] & arg0->unk24[1].unk6[0] & arg0->unk24[2].unk6[0])) {
            gte_ldsxy3(*(s32 *)&arg0->unk24[0].unk0, *(s32 *)&arg0->unk24[1].unk0, *(s32 *)&arg0->unk24[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk44);
            if (arg0->unk44 >= 0) {
                gte_ldsz3(arg0->unk24[0].unk4, arg0->unk24[1].unk4, arg0->unk24[2].unk4);
                gte_avsz3();
                ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                *(u32 *)&ft3->r0 = arg0->unk1C | EFFECT_PRIM_CODE(0x26);
                *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk24[0].unk0;
                *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk24[1].unk0;
                *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk24[2].unk0;
                *(u32 *)&ft3->u0 = tri->uv0;
                *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft3->u2 = tri->uv2;
                ft3->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                gte_stotz(&arg0->unk4C);
                addPrim(&arg1[arg0->unk4C >> arg2], ft3);
                ft3++;
            }
        }
        tri++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    while (--arg0->unkA != 0xFFFF) {
        arg0->unk24[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk24[0].unk6[0] | arg0->unk24[1].unk6[0] | arg0->unk24[2].unk6[0] | arg0->unk24[3].unk6[0]) < 0x10 && !(arg0->unk24[0].unk6[0] & arg0->unk24[1].unk6[0] & arg0->unk24[2].unk6[0] & arg0->unk24[3].unk6[0])) {
            gte_ldsxy3(*(s32 *)&arg0->unk24[0].unk0, *(s32 *)&arg0->unk24[1].unk0, *(s32 *)&arg0->unk24[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk44);
            if (arg0->unk44 >= 0) {
                gte_ldsz4(arg0->unk24[0].unk4, arg0->unk24[1].unk4, arg0->unk24[2].unk4, arg0->unk24[3].unk4);
                gte_avsz4();
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&ft4->r0 = arg0->unk1C | EFFECT_PRIM_CODE(0x2E);
                *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk24[0].unk0;
                *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk24[1].unk0;
                *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk24[2].unk0;
                *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk24[3].unk0;
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                ft4->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                gte_stotz(&arg0->unk4C);
                addPrim(&arg1[arg0->unk4C >> arg2], ft4);
                ft4++;
            }
        }
        quad++;
    }
    return ft4;
}

void *func_801A3BB4(EffectMesh *arg0, func_801A3BB4_arg1 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A3D74_vertex *verts;
    u32 *parts = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 count = *parts++;
    s32 groups;
    s32 mask;
    s32 i;
    s32 j;
    MATRIX *joint;

    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *parts);
        parts++;
        mask = 1 << i;
        if (arg1->unk20 & mask) {
            verts = arg1->unk4;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                joint = &joints[*stream++].mtx;
                gte_SetRotMatrix(joint);
                gte_SetTransMatrix(joint);
                func_801A3D74(&stream, &verts, arg1);
            }
            // The faces start at the next word.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream;
            arg1->unk0 = stream + 5;
            arg4 = func_801A36A0(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

void func_801A3D74(s16 **arg0, func_801A3D74_vertex **arg1, func_801A3BB4_arg1 *arg2) {
    func_801A3D74_vertex *out = *arg1;
    s16 *stream = *arg0;
    s32 count;
    s32 wave;

    count = *stream++;
    // The match needs the loop to count down.
    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rtps();
        stream += 3;
        gte_stsxy(&arg2->unk24[0].unk0);
        gte_stszotz(&arg2->unk24[0].unk4);
        if (arg2->unk24[0].unk4 == 0) {
            // Both bytes of unk6 are stored as one halfword.
            *(s16 *)out->unk6 = FUNC_801A3D74_FLAG_10;
        } else {
            gte_stsv(&arg2->unk24[1]);
            wave = (D_801D9CF8[(((s16)arg2->unk24[1].unk0.vy * 4) + arg2->unk64) & 0xFFF] * arg2->unk66) >> 12;
            arg2->unk24[0].unk0.vx += ((arg2->unk24[0].unk0.vx - arg2->unk5C) * wave) >> 11;
            if (arg2->unk24[0].unk0.vx < arg2->unk14) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A3D74_FLAG_1;
            } else if (arg2->unk24[0].unk0.vx >= arg2->unk18) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A3D74_FLAG_2;
            }
            if (arg2->unk24[0].unk0.vy < arg2->unk16) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A3D74_FLAG_4;
            } else if (arg2->unk24[0].unk0.vy >= arg2->unk1A) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A3D74_FLAG_8;
            }
            *out = arg2->unk24[0];
        }
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}

void func_801A3F48(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i = arg2 - 1;

    if (arg2 != 0) {
        do {
            *arg0++ = *arg1++;
            i--;
        } while (i != -1);
    }
}

void func_801A3F74(BattleEffectSlot *arg0, SVECTOR *arg1, CVECTOR *arg2, s32 arg3, s32 arg4, s32 arg5) {
    struct EffectAttachment *attach;
    struct EffectAttachment *second;
    func_801A3F74_work *work;

    work = func_800B3698(sizeof(func_801A3F74_work));
    work->unk20.unk66 = arg4 >> 2;
    attach = &arg0->unk060;
    work->unk20.unk64 = arg5;
    func_801A3F48((s32 *)&work->unk0, (s32 *)&arg0->mtx, sizeof(MATRIX) / sizeof(s32));
    work->unk0.t[0] += arg1->vx;
    work->unk0.t[1] += arg1->vy;
    work->unk0.t[2] += arg1->vz;
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    SetRotMatrix(&work->unk0);
    SetTransMatrix(&work->unk0);
    gte_ldv0(&D_801DBCF8);
    gte_rtps();
    gte_stsxy(&work->unk20.unk5C);
    gte_stszotz(&work->unk20.unk68);
    if (work->unk20.unk68 > 0) {
        func_800BD1B4(attach, &work->unk0);
        work->unk20.unk14 = 0;
        work->unk20.unk16 = 0;
        work->unk20.unk18 = 320;
        work->unk20.unk1A = 216;
        work->unk20.unk4 = (func_801A3D74_vertex *)D_800F085C;
        LoadAverageCol((u8 *)arg2, (u8 *)&arg0->unk028, arg3, ONE - arg3, (u8 *)&work->unk20.unk1C);
        *((u8 *)&work->unk20.unk1C + 3) = 0;
        work->unk20.unk20 = arg0->unk07C;
        D_801DBD28 = func_801A3BB4(attach->mesh, &work->unk20, D_800FA5E8->ot, 0, D_801DBD28);
        func_800BC420(attach);
        second = arg0->unk078;
        if (second != NULL) {
            work->unk20.unk20 = -1;
            func_800BD1B4(second, &work->unk0);
            D_801DBD28 = func_801A3BB4(second->mesh, &work->unk20, D_800FA5E8->ot, 0, D_801DBD28);
            func_800BC420(second);
        }
        func_800B36B8(sizeof(func_801A3F74_work));
    }
}

#ifdef NON_MATCHING
s32 func_801A4188(func_801A4188_arg0 *arg0) {
    func_801A2274_arg2 req;
    MATRIX unused; // the original reserves this stack space
    SVECTOR offset;
    SVECTOR pos;
    BattleEffectSlot *slot;
    u32 time;
    u32 weight;
    s32 wave;

    if (arg0->unkC >= 30) {
        slot = arg0->unk10;
        do {
            slot->flags |= BATTLE_SLOT_FLAG_UNK08;
            slot = slot->unk08C;
        } while (slot != NULL && slot != arg0->unk10);
    }
    func_800C6DEC(arg0->unk10, &arg0->unk14);
    req.unk0 = arg0->unk14;
    req.unk8.pad = 1;
    req.unk8.vy = req.unk8.vz = req.unk8.vx = (arg0->unk10->unk026 >> 1) + 0x800;
    req.unk18 = -(arg0->unk10->unk026 + 0x800) >> 3;
    req.unk1C = D_801DBD2C->unk1530;
    effectPoseWalk(arg0->unk1C, func_801A2274, (EffectDrawRequest *)&req);
    time = arg0->unkC - 30;
    if (time < 30 && !(D_801DBD04->flags & 2)) {
        weight = (time << 12) / 30;
        wave = rsin(weight >> 2);
        offset.vx = offset.vz = 0;
        offset.vy = -(wave * req.unk8.vx) >> 13;
        func_801A3F74(arg0->unk10, &offset, &D_801DBD00, wave, weight * 2 + 0x200, time * 8);
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(arg0->unk10, &pos);
        func_800C4784(D_801A85EC, 0x101, &pos);
    }
    if (arg0->unkC == 54) {
        func_800BFE1C(D_801DBD04->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 60) {
        slot = arg0->unk10;
        do {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
            slot = slot->unk08C;
        } while (slot != NULL && slot != arg0->unk10);
        return 2;
    }
    arg0->unkC++;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_114/nonmatchings/effect_114_3144", func_801A4188);
#endif

s32 func_801A4400(func_801A4400_arg0 *arg0) {
    EffectAnim *anims;
    BattleEffectSlot *slot;
    func_801A4188_arg0 *task;
    s32 running;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801DBD28 = D_801DBD2C->unk1600[0];
    } else {
        arg0->unk10 = 1;
        D_801DBD28 = D_801DBD2C->unk1600[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A86D8, D_801DBD2C->unk0, sizeof(D_801DBD2C->unk0[0]), 3);
        }
        anims = D_801DBD04->anims;
        if (arg0->unkE <= anims->unk011) {
            slot = &D_800EF2D0[anims[arg0->unkE].parts->half[0].unk0];
            for (i = 0, task = D_801DBD2C->unk0; i < 3; i++, task++) {
                if ((task->node.unk0 & FUNC_800B2A38_FLAG_1) && task->unkC < 41) {
                    arg0->unkC = 0;
                    goto run;
                }
            }
            task = func_800B2A84(&D_801A86D8, func_801A4188);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A4188_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unkE = arg0->unkE;
                task->unk10 = slot;
                effectPoseInit(&D_801A46C4, task->unk1C, sizeof(task->unk1C));
                arg0->unkE++;
            }
        }
    }
run:
    running = func_800B2B68(&D_801A86D8);
    if (arg0->unkF != 0 && running == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A460C(EffectAnimSet *arg0) {
    func_801A4400_arg0 *task;

    D_801DBD2C = &D_801A86F8;
    D_801DBD04 = arg0;
    func_800B2A00(&D_801A86E8, &D_801DBD14, sizeof(D_801DBD14), 1);
    task = func_800B2A84(&D_801A86E8, func_801A4400);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A7C90);
        func_800BB084(&D_801A86F8);
    }
    return &D_801A86E8;
}
