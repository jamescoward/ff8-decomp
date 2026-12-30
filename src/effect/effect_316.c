#include "common.h"
#include "effect.h"
#include "effect/effect_316_1FDC.h"
#include "psxsdk/inline_c.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"
#include "battle/bc_object11.h"
#include "effect/gte_func_801A459C.h"

#include "effect/effect_316.h"

extern s32 D_801A347C;

typedef struct {
    /** 0x0 */ DVECTOR unk0;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ u8 unk6;
    /** 0x7 */ u8 unk7;
} func_801A0020_vertex;

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_801A0020_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ func_801A0020_vertex unk1C[4];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ s16 unk4E;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ u8 pad52[0x2];
    /** 0x54 */ s16 *unk54;
    /** 0x58 */ func_801A0020_vertex *unk58;
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ void *unk60;
} func_801A0020_arg0; /* 0x64 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A0020_arg0 unk20;
} func_801A0D40_work; /* 0x84 */

void func_801A0020(func_801A0020_arg0 *arg0, u32 *arg1, s32 arg2);
static void func_801A09F0(EffectMesh *arg0, func_801A0020_arg0 *arg1, u32 *arg2, s32 arg3);
void func_801A0BA0(func_801A0020_arg0 *arg0);
void func_801A0D40(BattleEffectSlot *arg0, s16 arg1, s16 arg2, s16 arg3);
extern void *D_801A3478;

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_801A0F94_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ func_801A0F94_vertex unk1C[4];
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ u8 pad60[0x4];
    /** 0x64 */ s32 unk64;
    /** 0x68 */ u8 pad68[0x4];
    /** 0x6C */ s16 unk6C;
    /** 0x6E */ s16 unk6E;
    /** 0x70 */ s16 unk70;
    /** 0x72 */ u8 pad72[0x2];
    /** 0x74 */ s16 *unk74;
    /** 0x78 */ func_801A0F94_vertex *unk78;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ func_801A2694_arg0 *unk84;
    /** 0x88 */ s32 unk88;
    /** 0x8C */ void *unk8C;
} func_801A0F94_arg0; /* 0x90 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A0F94_arg0 unk20;
} func_801A1E74_work; /* 0xB0 */

void func_801A0F94(func_801A0F94_arg0 *arg0, u32 *arg1, s32 arg2);
void func_801A1CE4(func_801A0F94_arg0 *arg0);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A2D80(arg0);
}

#ifdef NON_MATCHING
void func_801A0020(func_801A0020_arg0 *arg0, u32 *arg1, s32 arg2) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = (POLY_FT3 *)arg0->unk5C;
    POLY_FT4 *ft4;
    POLY_GT3 *gt3;
    POLY_GT4 *gt4;
    POLY_GT3 *shadow3;
    POLY_GT4 *shadow4;
    func_801A0020_vertex *verts = arg0->unk4;
    u32 *ot;
    u32 level;
    s32 i;

    for (i = 0; i < arg0->unk8; i++, tri++) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((s16)(arg0->unk1C[0].unk4 | arg0->unk1C[1].unk4 | arg0->unk1C[2].unk4) > 0) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                gte_ldsz3((s32)arg0->unk1C[0].unk4, (s32)arg0->unk1C[1].unk4, (s32)arg0->unk1C[2].unk4);
                gte_avsz3();
                gte_stotz(&arg0->unk44);
                ot = &arg1[arg0->unk44 >> arg2];
                if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6) == 0) {
                    ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                    *(u32 *)&ft3->r0 = arg0->unk14 | EFFECT_PRIM_CODE(0x24);
                    *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&ft3->u0 = tri->uv0;
                    *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                    *(u16 *)&ft3->u2 = tri->uv2;
                    addPrim(ot, ft3);
                    ft3++;
                } else if ((arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6) == 0x80) {
                    ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                    *(u32 *)&ft3->r0 = arg0->unk14 | EFFECT_PRIM_CODE(0x24);
                    *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&ft3->u0 = tri->uv0;
                    *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                    *(u16 *)&ft3->u2 = tri->uv2;
                    ft3->tpage += arg0->unk4E;
                    ft3->clut += arg0->unk50;
                    addPrim(ot, ft3);
                    ft3++;
                } else {
                    gt3 = (POLY_GT3 *)ft3;
                    ft3 = (POLY_FT3 *)(gt3 + 1);
                    shadow3 = arg0->unk60;
                    arg0->unk60 = shadow3 + 1;
                    gt3->tag = shadow3->tag = EFFECT_PRIM_TAG(POLY_GT3);
                    *(u32 *)&gt3->x0 = *(u32 *)&shadow3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&gt3->x1 = *(u32 *)&shadow3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&gt3->x2 = *(u32 *)&shadow3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&gt3->u0 = *(u32 *)&shadow3->u0 = tri->uv0;
                    *(u32 *)&gt3->u1 = *(u32 *)&shadow3->u1 = *(u32 *)&tri->uv1;
                    *(u16 *)&gt3->u2 = *(u16 *)&shadow3->u2 = tri->uv2;
                    level = arg0->unk1C[0].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt3->r0 = level | EFFECT_PRIM_CODE(0x34);
                    *(u32 *)&shadow3->r0 = 0x36808080 - level;
                    level = arg0->unk1C[1].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt3->r1 = level;
                    *(u32 *)&shadow3->r1 = 0x808080 - level;
                    level = arg0->unk1C[2].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt3->r2 = level;
                    *(u32 *)&shadow3->r2 = 0x808080 - level;
                    addPrim(ot, shadow3);
                    gt3->tpage += arg0->unk4E;
                    gt3->clut += arg0->unk50;
                    addPrim(ot, gt3);
                }
            }
        }
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        arg0->unk1C[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((s16)(arg0->unk1C[0].unk4 | arg0->unk1C[1].unk4 | arg0->unk1C[2].unk4 | arg0->unk1C[3].unk4) > 0) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                gte_ldsz4((s32)arg0->unk1C[0].unk4, (s32)arg0->unk1C[1].unk4, (s32)arg0->unk1C[2].unk4, (s32)arg0->unk1C[3].unk4);
                gte_avsz4();
                gte_stotz(&arg0->unk44);
                ot = &arg1[arg0->unk44 >> arg2];
                if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6) == 0) {
                    ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                    *(u32 *)&ft4->r0 = arg0->unk14 | EFFECT_PRIM_CODE(0x2C);
                    *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                    *(u32 *)&ft4->u0 = quad->uv0;
                    *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                    *(u16 *)&ft4->u2 = quad->uv2;
                    *(u16 *)&ft4->u3 = quad->uv3;
                    addPrim(ot, ft4);
                    ft4++;
                } else if ((arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6) == 0x80) {
                    ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                    *(u32 *)&ft4->r0 = arg0->unk14 | EFFECT_PRIM_CODE(0x2C);
                    *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                    *(u32 *)&ft4->u0 = quad->uv0;
                    *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                    *(u16 *)&ft4->u2 = quad->uv2;
                    *(u16 *)&ft4->u3 = quad->uv3;
                    ft4->tpage += arg0->unk4E;
                    ft4->clut += arg0->unk50;
                    addPrim(ot, ft4);
                    ft4++;
                } else {
                    gt4 = (POLY_GT4 *)ft4;
                    ft4 = (POLY_FT4 *)(gt4 + 1);
                    shadow4 = arg0->unk60;
                    arg0->unk60 = shadow4 + 1;
                    gt4->tag = shadow4->tag = EFFECT_PRIM_TAG(POLY_GT4);
                    *(u32 *)&gt4->x0 = *(u32 *)&shadow4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&gt4->x1 = *(u32 *)&shadow4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&gt4->x2 = *(u32 *)&shadow4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&gt4->x3 = *(u32 *)&shadow4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                    *(u32 *)&gt4->u0 = *(u32 *)&shadow4->u0 = quad->uv0;
                    *(u32 *)&gt4->u1 = *(u32 *)&shadow4->u1 = *(u32 *)&quad->uv1;
                    *(u16 *)&gt4->u2 = *(u16 *)&shadow4->u2 = quad->uv2;
                    *(u16 *)&gt4->u3 = *(u16 *)&shadow4->u3 = quad->uv3;
                    level = arg0->unk1C[0].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt4->r0 = level | EFFECT_PRIM_CODE(0x3C);
                    *(u32 *)&shadow4->r0 = 0x3E808080 - level;
                    level = arg0->unk1C[1].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt4->r1 = level;
                    *(u32 *)&shadow4->r1 = 0x808080 - level;
                    level = arg0->unk1C[2].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt4->r2 = level;
                    *(u32 *)&shadow4->r2 = 0x808080 - level;
                    level = arg0->unk1C[3].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt4->r3 = level;
                    *(u32 *)&shadow4->r3 = 0x808080 - level;
                    addPrim(ot, shadow4);
                    gt4->tpage += arg0->unk4E;
                    gt4->clut += arg0->unk50;
                    addPrim(ot, gt4);
                }
            }
        }
    }
    arg0->unk5C = (s32)ft4;
}
#else
INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A0020);
#endif

static void func_801A09F0(EffectMesh *arg0, func_801A0020_arg0 *arg1, u32 *arg2, s32 arg3) {
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 parts = *part++;
    s32 i;
    s32 j;
    s32 count;
    s32 bit;
    MATRIX *mtx;

    for (i = 0; i < parts; i++) {
        arg1->unk54 = (s16 *)((u8 *)arg0->parts + *part++);
        bit = 1 << i;
        if (arg1->unk18 & bit) {
            arg1->unk58 = arg1->unk4;
            count = *arg1->unk54++;
            for (j = 0; j < count; j++) {
                mtx = &joints[*arg1->unk54++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                func_801A0BA0(arg1);
            }
            arg1->unk54 = (s16 *)(((intrptr_t)arg1->unk54 + 3) & ~3); // round the address up to a word
            arg1->unk8 = *arg1->unk54++;
            arg1->unkA = *arg1->unk54;
            arg1->unk54 += 5;
            arg1->unk0 = arg1->unk54;
            func_801A0020(arg1, arg2, arg3);
        }
    }
}

#ifdef NON_MATCHING
void func_801A0BA0(func_801A0020_arg0 *arg0) {
    s16 *source = arg0->unk54;
    func_801A0020_vertex *vertex = arg0->unk58;
    s32 count = *source++;
    s32 level;
    s32 i;

    for (i = count - 1; i != -1; i--) {
        gte_func_801A459C(source);
        gte_rt();
        source += 3;
        vertex++;
        gte_stsv(vertex - 1);
    }
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    vertex = arg0->unk58;
    for (i = count - 1; i != -1; i--) {
        gte_ldv0(vertex);
        gte_rtps();
        level = ((vertex->unk0.vy - arg0->unk4C) >> 2) + 0x40;
        if (level < 0) {
            level = 0;
        } else if (level > 0x80) {
            level = 0x80;
        }
        gte_stsxy(&arg0->unk1C[0].unk0);
        gte_stszotz((s32 *)&arg0->unk1C[0].unk4);
        arg0->unk1C[0].unk6 = level;
        if (arg0->unk1C[0].unk4 > 0) {
            *vertex = arg0->unk1C[0];
        } else {
            vertex->unk4 = 0;
        }
        vertex++;
    }
    arg0->unk54 = source;
    arg0->unk58 = vertex;
}
#else
INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A0BA0);
#endif

void func_801A0D40(BattleEffectSlot *arg0, s16 arg1, s16 arg2, s16 arg3) {
    func_801A0D40_work *work;
    struct EffectAttachment *attachment;

    D_800FA5F0 = func_800BC060(arg0, &D_800FA5E8->ot[4095], 16, D_800FA5F0);
    work = func_800B3698(sizeof(func_801A0D40_work));
    attachment = &arg0->unk060;
    work->unk20.unk4C = arg1;
    work->unk20.unk4E = arg2;
    work->unk20.unk50 = arg3;
    func_800BD1B4(attachment, &arg0->mtx);
    work->unk20.unkC = 0;
    work->unk20.unkE = 0;
    work->unk20.unk10 = 320;
    work->unk20.unk12 = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk20.unk4 = (func_801A0020_vertex *)D_800F085C;
    work->unk20.unk14 = arg0->unk028.word;
    work->unk20.unk18 = arg0->unk07C;
    work->unk20.unk5C = D_800FA5F0;
    work->unk20.unk60 = D_801A3478;
    func_801A09F0(attachment->mesh, &work->unk20, D_800FA5E8->ot, 0);
    D_800FA5F0 = work->unk20.unk5C;
    D_801A3478 = work->unk20.unk60;
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A0D40_work));
}

static s32 func_801A0E70(void) {

    D_801A347C = (D_801A347C * 128 - D_801A347C - D_801A347C - D_801A347C + 14) & 0x7FFF;
    return D_801A347C;
}

static void func_801A0E9C(func_801A0F94_arg0 *arg0) {
    func_801A2694_arg0 *node = arg0->unk84;
    func_801A2694_spark *spark = node->unk818;
    s32 i;

    if (spark->unk0.pad == 0) {
found:
        if (spark >= &node->unk18[FUNC_801A2694_SPARK_COUNT - 1]) {
            node->unk818 = node->unk18;
        } else {
            node->unk818 = spark + 1;
        }
        goto set;
    }
    // The match needs the count to go down.
    for (spark = node->unk18, i = FUNC_801A2694_SPARK_COUNT; i != 0; i--, spark++) {
        if (spark->unk0.pad == 0) {
            goto found;
        }
    }
    return;
set:
    spark->unk0 = arg0->unk7C;
    spark->unk0.pad = 11;
    spark->unk8 = (func_801A0E70() >> 12) + 0x400;
    spark->unkC = (func_801A0E70() >> 13) - 2;
    spark->unkD = -(func_801A0E70() >> 11) - 3;
    spark->unkE = (func_801A0E70() >> 13) - 2;
}

#ifdef NON_MATCHING
void func_801A0F94(func_801A0F94_arg0 *arg0, u32 *arg1, s32 arg2) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = (POLY_FT3 *)arg0->unk88;
    POLY_FT4 *ft4;
    POLY_GT3 *gt3;
    POLY_GT4 *gt4;
    POLY_G3 *g3;
    POLY_G4 *g4;
    DR_TPAGE *mode;
    func_801A0F94_vertex *verts = arg0->unk4;
    u32 *ot;
    s32 i;

    for (i = 0; i < arg0->unk8; i++, tri++) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((s16)(arg0->unk1C[0].unk4 | arg0->unk1C[1].unk4 | arg0->unk1C[2].unk4) > 0 && (arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6) != 0) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk5C);
            if (arg0->unk5C >= 0) {
                gte_ldsz3((s32)arg0->unk1C[0].unk4, (s32)arg0->unk1C[1].unk4, (s32)arg0->unk1C[2].unk4);
                gte_avsz3();
                gte_stotz(&arg0->unk64);
                ot = &arg1[arg0->unk64 >> arg2];
                if ((arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6) == 0x80) {
                    ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                    *(u32 *)&ft3->r0 = arg0->unk14 | EFFECT_PRIM_CODE(0x24);
                    *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&ft3->u0 = tri->uv0;
                    *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                    *(u16 *)&ft3->u2 = tri->uv2;
                    ft3->tpage += arg0->unk6E;
                    ft3->clut += arg0->unk70;
                    addPrim(ot, ft3);
                    ft3++;
                } else {
                    u32 level;

                    gt3 = (POLY_GT3 *)ft3;
                    ft3 = (POLY_FT3 *)(gt3 + 1);
                    g3 = arg0->unk8C;
                    arg0->unk8C = g3 + 1;
                    gt3->tag = EFFECT_PRIM_TAG(POLY_GT3);
                    g3->tag = EFFECT_PRIM_TAG(POLY_G3);
                    *(u32 *)&gt3->x0 = *(u32 *)&g3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&gt3->x1 = *(u32 *)&g3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&gt3->x2 = *(u32 *)&g3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&gt3->u0 = tri->uv0;
                    *(u32 *)&gt3->u1 = *(u32 *)&tri->uv1;
                    *(u16 *)&gt3->u2 = tri->uv2;
                    level = arg0->unk1C[0].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt3->r0 = level | EFFECT_PRIM_CODE(0x36);
                    *(u32 *)&g3->r0 = level | EFFECT_PRIM_CODE(0x32);
                    level = arg0->unk1C[1].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt3->r1 = *(u32 *)&g3->r1 = level;
                    level = arg0->unk1C[2].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt3->r2 = *(u32 *)&g3->r2 = level;
                    gt3->tpage += arg0->unk6E;
                    gt3->clut += arg0->unk70;
                    addPrim(ot, gt3);
                    addPrim(ot, g3);
                    mode = arg0->unk8C;
                    arg0->unk8C = mode + 1;
                    setDrawTPage(mode, 0, 1, getTPage(1, 2, 0, 0));
                    addPrim(ot, mode);
                    if (func_801A0E70() < 0x800) {
                        arg0->unk7C.vx = (arg0->unk1C[0].unk8.vx + arg0->unk1C[1].unk8.vx + arg0->unk1C[2].unk8.vx) / 3;
                        arg0->unk7C.vy = (arg0->unk1C[0].unk8.vy + arg0->unk1C[1].unk8.vy + arg0->unk1C[2].unk8.vy) / 3;
                        arg0->unk7C.vz = (arg0->unk1C[0].unk8.vz + arg0->unk1C[1].unk8.vz + arg0->unk1C[2].unk8.vz) / 3;
                        func_801A0E9C(arg0);
                    }
                }
            }
        }
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        arg0->unk1C[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((s16)(arg0->unk1C[0].unk4 | arg0->unk1C[1].unk4 | arg0->unk1C[2].unk4 | arg0->unk1C[3].unk4) > 0 && (arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6 | arg0->unk1C[3].unk6) != 0) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk5C);
            if (arg0->unk5C >= 0) {
                gte_ldsz4((s32)arg0->unk1C[0].unk4, (s32)arg0->unk1C[1].unk4, (s32)arg0->unk1C[2].unk4, (s32)arg0->unk1C[3].unk4);
                gte_avsz4();
                gte_stotz(&arg0->unk64);
                ot = &arg1[arg0->unk64 >> arg2];
                if ((arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6 & arg0->unk1C[3].unk6) == 0x80) {
                    ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                    *(u32 *)&ft4->r0 = arg0->unk14 | EFFECT_PRIM_CODE(0x2C);
                    *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                    *(u32 *)&ft4->u0 = quad->uv0;
                    *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                    *(u16 *)&ft4->u2 = quad->uv2;
                    *(u16 *)&ft4->u3 = quad->uv3;
                    ft4->tpage += arg0->unk6E;
                    ft4->clut += arg0->unk70;
                    addPrim(ot, ft4);
                    ft4++;
                } else {
                    u32 level;

                    gt4 = (POLY_GT4 *)ft4;
                    ft4 = (POLY_FT4 *)(gt4 + 1);
                    g4 = arg0->unk8C;
                    arg0->unk8C = g4 + 1;
                    gt4->tag = EFFECT_PRIM_TAG(POLY_GT4);
                    g4->tag = EFFECT_PRIM_TAG(POLY_G4);
                    *(u32 *)&gt4->x0 = *(u32 *)&g4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&gt4->x1 = *(u32 *)&g4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&gt4->x2 = *(u32 *)&g4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&gt4->x3 = *(u32 *)&g4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                    *(u32 *)&gt4->u0 = quad->uv0;
                    *(u32 *)&gt4->u1 = *(u32 *)&quad->uv1;
                    *(u16 *)&gt4->u2 = quad->uv2;
                    *(u16 *)&gt4->u3 = quad->uv3;
                    level = arg0->unk1C[0].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt4->r0 = level | EFFECT_PRIM_CODE(0x3E);
                    *(u32 *)&g4->r0 = level | EFFECT_PRIM_CODE(0x3A);
                    level = arg0->unk1C[1].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt4->r1 = *(u32 *)&g4->r1 = level;
                    level = arg0->unk1C[2].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt4->r2 = *(u32 *)&g4->r2 = level;
                    level = arg0->unk1C[3].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt4->r3 = *(u32 *)&g4->r3 = level;
                    gt4->tpage += arg0->unk6E;
                    gt4->clut += arg0->unk70;
                    addPrim(ot, gt4);
                    addPrim(ot, g4);
                    mode = arg0->unk8C;
                    arg0->unk8C = mode + 1;
                    setDrawTPage(mode, 0, 1, getTPage(1, 2, 0, 0));
                    addPrim(ot, mode);
                    if (func_801A0E70() < 0x800) {
                        arg0->unk7C.vx = (arg0->unk1C[0].unk8.vx + arg0->unk1C[1].unk8.vx + arg0->unk1C[2].unk8.vx + arg0->unk1C[3].unk8.vx) / 4;
                        arg0->unk7C.vy = (arg0->unk1C[0].unk8.vy + arg0->unk1C[1].unk8.vy + arg0->unk1C[2].unk8.vy + arg0->unk1C[3].unk8.vy) / 4;
                        arg0->unk7C.vz = (arg0->unk1C[0].unk8.vz + arg0->unk1C[1].unk8.vz + arg0->unk1C[2].unk8.vz + arg0->unk1C[3].unk8.vz) / 4;
                        func_801A0E9C(arg0);
                    }
                }
            }
        }
    }
    arg0->unk88 = (s32)ft4;
}
#else
INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A0F94);
#endif

static void func_801A1B34(EffectMesh *arg0, func_801A0F94_arg0 *arg1, u32 *arg2, s32 arg3) {
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 parts = *part++;
    s32 i;
    s32 j;
    s32 count;
    s32 bit;
    MATRIX *mtx;

    for (i = 0; i < parts; i++) {
        arg1->unk74 = (s16 *)((u8 *)arg0->parts + *part++);
        bit = 1 << i;
        if (arg1->unk18 & bit) {
            arg1->unk78 = arg1->unk4;
            count = *arg1->unk74++;
            for (j = 0; j < count; j++) {
                mtx = &joints[*arg1->unk74++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                func_801A1CE4(arg1);
            }
            arg1->unk74 = (s16 *)(((intrptr_t)arg1->unk74 + 3) & ~3); // round the address up to a word
            arg1->unk8 = *arg1->unk74++;
            arg1->unkA = *arg1->unk74;
            arg1->unk74 += 5;
            arg1->unk0 = arg1->unk74;
            func_801A0F94(arg1, arg2, arg3);
        }
    }
}

#ifdef NON_MATCHING
void func_801A1CE4(func_801A0F94_arg0 *arg0) {
    s16 *source = arg0->unk74;
    func_801A0F94_vertex *vertex = arg0->unk78;
    s32 count = *source++;
    s32 level;
    s32 i;

    for (i = count - 1; i != -1; i--) {
        gte_func_801A459C(source);
        gte_rt();
        source += 3;
        vertex++;
        gte_stsv(&vertex[-1].unk8);
    }
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    vertex = arg0->unk78;
    for (i = count - 1; i != -1; i--) {
        gte_ldv0(&vertex->unk8);
        gte_rtps();
        level = ((vertex->unk8.vy - arg0->unk6C) >> 2) + 0x40;
        if (level < 0) {
            level = 0;
        } else if (level > 0x80) {
            level = 0x80;
        }
        vertex->unk6 = level;
        gte_stsxy(&arg0->unk1C[0].unk0);
        gte_stszotz((s32 *)&arg0->unk1C[0].unk4);
        if (arg0->unk1C[0].unk4 > 0) {
            *(s32 *)&vertex->unk0 = *(s32 *)&arg0->unk1C[0].unk0;
            vertex->unk4 = arg0->unk1C[0].unk4;
        } else {
            vertex->unk4 = 0;
        }
        vertex++;
    }
    arg0->unk74 = source;
    arg0->unk78 = vertex;
}
#else
INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A1CE4);
#endif

void func_801A1E74(func_801A2694_arg0 *arg0, BattleEffectSlot *arg1, func_801A0F94_vertex *arg2, s16 arg3, s16 arg4, s16 arg5) {
    func_801A1E74_work *work;
    struct EffectAttachment *attachment;

    D_800FA5F0 = func_800BC060(arg1, &D_800FA5E8->ot[4095], 16, D_800FA5F0);
    work = func_800B3698(sizeof(func_801A1E74_work));
    attachment = &arg1->unk060;
    work->unk20.unk6C = arg3;
    work->unk20.unk6E = arg4;
    work->unk20.unk70 = arg5;
    work->unk20.unk84 = arg0;
    func_800BD1B4(attachment, &arg1->mtx);
    work->unk20.unk4 = arg2;
    work->unk20.unkC = 0;
    work->unk20.unkE = 0;
    work->unk20.unk10 = 320;
    work->unk20.unk12 = 216;
    work->unk20.unk14 = arg1->unk028.word;
    work->unk20.unk18 = arg1->unk07C;
    work->unk20.unk88 = D_800FA5F0;
    work->unk20.unk8C = D_801A3478;
    func_801A1B34(attachment->mesh, &work->unk20, D_800FA5E8->ot, 0);
    D_800FA5F0 = work->unk20.unk88;
    D_801A3478 = work->unk20.unk8C;
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A1E74_work));
}
