/**
 * @file effect_113.c
 * @brief Bad Breath
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect.h"
#include "effect/gte_func_801A459C.h"
#include "effect/effect_113_1B90.h"
#include "effect/effect_113.h"

#define FUNC_801A07E4_FLAG_1 0x1
#define FUNC_801A07E4_FLAG_2 0x2
#define FUNC_801A07E4_FLAG_4 0x4
#define FUNC_801A07E4_FLAG_8 0x8
#define FUNC_801A07E4_FLAG_10 0x10

// A projected vertex: its screen position, its depth and which screen edges it is outside of.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 unk6[2];
} func_801A07E4_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A07E4_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u8 padC[0x8];
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ CVECTOR unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ func_801A07E4_vertex unk24[4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ u8 pad50[0xC];
    /** 0x5C */ s16 unk5C;
    /** 0x5E */ u8 pad5E[0x6];
    /** 0x64 */ s16 unk64;
    /** 0x66 */ s16 unk66;
    /** 0x68 */ s32 unk68;
} func_801A0624_arg1;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A0624_arg1 unk20;
} func_801A09B8_work;

extern EffectAnimSet *D_801CA928;

extern s16 D_801A3CF8[];

extern SVECTOR D_801A5CF8;

void *func_801A00F0(func_801A0624_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A0624(EffectMesh *arg0, func_801A0624_arg1 *arg1, u32 *arg2, s32 arg3, void *arg4);
void func_801A07E4(s16 **arg0, func_801A07E4_vertex **arg1, func_801A0624_arg1 *arg2);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A277C(arg0);
}

void func_801A0020(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801CA928->anims->unk010; i++) {
        if (D_801CA928->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801CA928->anims->parts[i]);
        }
    }
}

void *func_801A00F0(func_801A0624_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A07E4_vertex *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk24[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk24[0].unk6[0] | arg0->unk24[1].unk6[0] | arg0->unk24[2].unk6[0]) < 0x10 && !(arg0->unk24[0].unk6[0] & arg0->unk24[1].unk6[0] & arg0->unk24[2].unk6[0])) {
            gte_ldsxy3(*(s32 *)&arg0->unk24[0].unk0, *(s32 *)&arg0->unk24[1].unk0, *(s32 *)&arg0->unk24[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk44);
            if (arg0->unk44 >= 0) {
                u32 code;

                gte_ldsz3(arg0->unk24[0].unk4, arg0->unk24[1].unk4, arg0->unk24[2].unk4);
                gte_avsz3();
                ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                // The match needs the code in a local first.
                code = ((tri->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x24);
                *(u32 *)&ft3->r0 = *(u32 *)&arg0->unk1C | code;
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
                u32 code;

                gte_ldsz4(arg0->unk24[0].unk4, arg0->unk24[1].unk4, arg0->unk24[2].unk4, arg0->unk24[3].unk4);
                gte_avsz4();
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                code = ((quad->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x2C);
                *(u32 *)&ft4->r0 = *(u32 *)&arg0->unk1C | code;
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

void *func_801A0624(EffectMesh *arg0, func_801A0624_arg1 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A07E4_vertex *verts;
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
                func_801A07E4(&stream, &verts, arg1);
            }
            // The faces start at the next word.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream;
            arg1->unk0 = stream + 5;
            arg4 = func_801A00F0(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

void func_801A07E4(s16 **arg0, func_801A07E4_vertex **arg1, func_801A0624_arg1 *arg2) {
    func_801A07E4_vertex *out = *arg1;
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
            *(s16 *)out->unk6 = FUNC_801A07E4_FLAG_10;
        } else {
            gte_stsv(&arg2->unk24[1]);
            wave = (D_801A3CF8[(((s16)arg2->unk24[1].unk0.vy * 4) + arg2->unk64) & 0xFFF] * arg2->unk66) >> 12;
            arg2->unk24[0].unk0.vx += ((arg2->unk24[0].unk0.vx - arg2->unk5C) * wave) >> 11;
            if (arg2->unk24[0].unk0.vx < arg2->unk14) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A07E4_FLAG_1;
            } else if (arg2->unk24[0].unk0.vx >= arg2->unk18) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A07E4_FLAG_2;
            }
            if (arg2->unk24[0].unk0.vy < arg2->unk16) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A07E4_FLAG_4;
            } else if (arg2->unk24[0].unk0.vy >= arg2->unk1A) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A07E4_FLAG_8;
            }
            *out = arg2->unk24[0];
        }
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}

void func_801A09B8(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    struct EffectAttachment *attach;
    struct EffectAttachment *second;
    func_801A09B8_work *work;

    work = func_800B3698(sizeof(func_801A09B8_work));
    work->unk20.unk66 = arg1 >> 2;
    attach = &arg0->unk060;
    work->unk20.unk64 = arg2;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    SetRotMatrix(&work->unk0);
    SetTransMatrix(&work->unk0);
    gte_ldv0(&D_801A5CF8);
    gte_rtps();
    gte_stsxy(&work->unk20.unk5C);
    gte_stszotz(&work->unk20.unk68);
    if (work->unk20.unk68 > 0) {
        D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 0x10, D_800FA5F0);
        func_800BD1B4(attach, &work->unk0);
        work->unk20.unk14 = 0;
        work->unk20.unk16 = 0;
        work->unk20.unk18 = 320;
        work->unk20.unk1A = 216;
        work->unk20.unk4 = (func_801A07E4_vertex *)D_800F085C;
        *(u32 *)&work->unk20.unk1C = arg0->unk028.word;
        work->unk20.unk20 = arg0->unk07C;
        D_800FA5F0 = (s32)func_801A0624(attach->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
        func_800BC420(attach);
        second = arg0->unk078;
        if (second != NULL) {
            work->unk20.unk20 = -1;
            func_800BD1B4(second, &work->unk0);
            D_800FA5F0 = (s32)func_801A0624(second->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
            func_800BC420(second);
        }
        func_800B36B8(sizeof(func_801A09B8_work));
    }
}
