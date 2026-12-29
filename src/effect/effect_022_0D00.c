#include "common.h"
#include "effect.h"
#include "effect/effect_022_0D00.h"
#include "effect/lib/common.h"
#include "effect/lib/aim.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

static void func_801A168C(EffectMesh *arg0, u32 *arg1, s32 arg2, EffectRender *arg3);

static void func_801A121C(EffectRender *arg0);

static void func_801A0FEC(EffectRender *arg0, BattleEffectSlot *arg1);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ CVECTOR unk8;
    /** 0x0C */ CVECTOR unkC;
    /** 0x10 */ CVECTOR unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
} func_801A0DD0_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x30];
    /** 0x30 */ SVECTOR unk30;
    /** 0x38 */ u8 pad38[0x40 - 0x38];
    /** 0x40 */ s32 unk40;
    /** 0x44 */ s32 unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ s32 unk50;
    /** 0x54 */ s32 unk54;
    /** 0x58 */ s32 unk58;
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ s32 unk60;
    /** 0x64 */ s16 unk64;
    /** 0x66 */ s16 unk66;
    /** 0x68 */ u32 unk68;
    /** 0x6C */ u32 unk6C;
    /** 0x70 */ u32 unk70;
} func_801A168C_scratch;

extern MATRIX D_801F3238[];

void func_801A0D00(EffectEntity *arg0, s16 arg1) {
    MATRIX mtx;
    SVECTOR rot;
    SVECTOR offset;
    SVECTOR out;

    if (arg1 == 0) {
        arg1 = 1;
    }
    rot.vy = rand() & 0xFFF;
    rot.vx = rand() & 0xFFF;
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, rot.vy);
    effectMatrixRotX(&mtx, rot.vx);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = arg1;
    ApplyMatrixSV(&mtx, &offset, &out);
    arg0->pos.vx += out.vx;
    arg0->pos.vy += out.vy;
    arg0->pos.vz += out.vz;
}

void func_801A0DD0(func_801A0DD0_arg0 *arg0, func_801A0DD0_arg0 *arg1, func_801A0DD0_arg0 *arg2, s16 arg3, s16 arg4) {
    u16 *a = arg0->unk14;
    u16 *b = arg1->unk14;
    u16 *out = arg2->unk14;
    func_801A0DD0_scratch *s = func_800B3698(sizeof(func_801A0DD0_scratch));
    CVECTOR *c0;
    CVECTOR *c1;
    CVECTOR *c2;
    s32 i;

    c0 = &s->unk8;
    c1 = &s->unkC;
    c2 = &s->unk10;
    s->unk0 = ONE - arg3;
    s->unk4 = arg3;
    for (i = 0; i < arg4; i++) {
        s->unk14 = *a & 0x7FFF;
        c0->r = s->unk14 & 0x1F;
        c0->g = s->unk14 / 32 & 0x1F;
        c0->b = s->unk14 / 1024 & 0x1F;
        s->unk16 = *b & 0x7FFF;
        c1->r = s->unk16 & 0x1F;
        c1->g = s->unk16 / 32 & 0x1F;
        c1->b = s->unk16 / 1024 & 0x1F;
        gte_lddp(s->unk0);
        gte_ldcv(c0);
        gte_gpf1();
        a++;
        gte_lddp(s->unk4);
        gte_ldcv(c1);
        gte_gpl1();
        b++;
        gte_stcv(c2);
        *out = (((c2->r & 0x1F) | ((c2->g & 0x1F) << 5)) + ((c2->b & 0x1F) << 10)) | 0x8000;
        out++;
    }
    func_800B36B8(sizeof(func_801A0DD0_scratch));
}

static void func_801A0FEC(EffectRender *arg0, BattleEffectSlot *arg1) {
    SVECTOR offset;

    arg0->unk014 = arg1->mtx;
    arg0->unk054 = arg0->unk014;
    switch (arg0->unk0D2) {
    case 0:
        ApplyMatrixSV(&arg0->unk054, &arg0->unk0B4, &offset);
        arg0->unk054.t[0] += offset.vx;
        arg0->unk054.t[1] += offset.vy;
        arg0->unk054.t[2] += offset.vz;
        break;
    case 1:
        arg0->unk054.t[0] += arg0->unk0B4.vx;
        arg0->unk054.t[1] += arg0->unk0B4.vy;
        arg0->unk054.t[2] += arg0->unk0B4.vz;
        break;
    }
}

static void func_801A1130(EffectSkeletonRef *ref, EffectPose *pose) {
    MATRIX *offset = D_801F3238;
    EffectSkeleton *skeleton = ref->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(&pose->world, &joint->mtx, offset);
        CompMatrix(&pose->view, &joint->mtx, &joint->mtx);
        joint++;
        offset++;
    }
}

static void func_801A11DC(s32 *arg0) {
    s32 *base;
    s32 count;
    s32 i;

    base = arg0;
    count = *arg0;
    // indexing arg0 instead of advancing it does not match
    for (i = 0; i < count; i++) {
        arg0++;
        // the entries are 32-bit and have the table's own address subtracted from them
        *arg0 -= (s32)base;
    }
}

static void func_801A121C(EffectRender *arg0) {
    EffectAimScratch *a = func_800B3698(sizeof(EffectAimScratch));
    s32 dx;
    s32 dy;
    s32 dz;

    a->pos.vx = arg0->unk054.t[0];
    a->pos.vy = arg0->unk054.t[1];
    a->pos.vz = arg0->unk054.t[2];
    dx = a->pos.vx - arg0->unk0DC;
    a->delta.vx = dx;
    dy = a->pos.vy - arg0->unk0DE;
    a->delta.vy = dy;
    dz = a->pos.vz - arg0->unk0E0;
    a->delta.vz = dz;
    a->distSq = dx * dx + dy * dy + dz * dz;
    a->dist = SquareRoot0(a->distSq);
    a->up.vx = 0;
    a->up.vy = ONE;
    a->up.vz = 0;
    VectorNormalS(&a->delta, &a->dir);
    effectMatrixAim(&a->rot, &a->dir, &a->up);
    TransposeMatrix(&a->rot, &a->out);
    a->out.t[0] = 0;
    a->out.t[1] = 0;
    a->out.t[2] = arg0->scale;
    a->rot = arg0->unk014;
    a->rot.t[0] = arg0->unk014.t[0] - arg0->unk054.t[0];
    a->rot.t[1] = arg0->unk014.t[1] - arg0->unk054.t[1];
    a->rot.t[2] = arg0->unk014.t[2] - arg0->unk054.t[2];
    gte_MulMatrix0(&a->out, &a->rot, &arg0->unk074);
    gte_SetTransMatrix(&a->out);
    gte_ldlv0(a->rot.t);
    gte_mvmva(1, 0, 0, 0, 0);
    gte_stlvnl(arg0->unk074.t);
    func_800B36B8(sizeof(EffectAimScratch));
}

void func_801A1508(EffectRender *arg0, s32 *arg1, EffectRenderPart *arg2, EffectMeshVertex *arg3, BattleEffectSlot *arg4, s32 arg5) {
    arg0->unk00C = &D_800FA5F0;
    arg0->unk000 = arg1;
    arg0->part = arg2;
    arg0->unk010 = &g_effectPrimCursor;
    arg0->unk0B4.vx = 0;
    arg0->unk0B4.vy = 0;
    arg0->unk0B4.vz = 0;
    arg0->r = 0x80;
    arg0->g = 0x80;
    arg0->b = 0x80;
    arg0->scale = 0x2000;
    arg0->unk0D2 = 1;
    arg0->unk0CE = 0;
    arg0->unk0F2 = 0;
    arg0->unk0A4.vx = 0;
    arg0->unk0A4.vy = 0;
    arg0->unk0A4.vz = 0;
    arg0->unk0AC.vx = 0;
    arg0->unk0AC.vy = 0;
    arg0->unk0AC.vz = 0;
    arg0->unk0BC.vx = 0;
    arg0->unk0BC.vy = 0;
    arg0->unk0BC.vz = 0;
    arg0->slot = arg4;
    arg0->unk0DA = arg5;
    arg2->unk018 = 0x140;
    arg2->unk004 = arg3;
    arg2->unk014 = 0;
    arg2->unk016 = 0;
    arg2->unk01A = 0;
    arg2->r = 0x80;
    arg2->g = 0x80;
    arg2->b = 0x80;
    arg2->unk020 = -1;
    arg2->unk024 = 0;
}

static void func_801A15C4(EffectRender *arg0, SVECTOR *arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7) {
    POLY_FT3 poly;

    arg0->unk0DC = arg1->vx;
    arg0->unk0DE = arg1->vy;
    arg0->unk0E0 = arg1->vz;
    setPolyFT3(&poly);
    setSemiTrans(&poly, 1);
    setShadeTex(&poly, 1);
    poly.tpage = getTPage(1, 1, arg2, arg3);
    poly.clut = getClut(arg4, arg5);
    arg0->tpage = poly.tpage;
    arg0->clut = poly.clut;
    arg0->unk0E4 = arg6;
    arg0->unk0E6 = arg7;
    // The u coordinate within the page, doubled for the 8bpp texture.
    arg0->unk0E8 = (arg2 - (arg2 & ~0x3F)) * 2;
    arg0->unk0EA = arg3 & 0xFF;
}

static void func_801A168C(EffectMesh *arg0, u32 *arg1, s32 arg2, EffectRender *arg3) {
    // battle.bin keeps this list head as a word (see D_800FA5F0)
    POLY_FT3 *ft3 = (POLY_FT3 *)arg3->unk00C[0];
    EffectMeshVertex *vbuf = arg3->part->unk004;
    EffectJoint *joints = arg0->skeleton->joints;
    u32 *parts = arg0->parts;
    s32 count = parts[0];
    BattleEffectSlot *slot = arg3->slot;
    func_801A168C_scratch *s = func_800B3698(sizeof(func_801A168C_scratch));
    s32 part;

    s->unk70 = slot->unk07C;
    s->unk68 = slot->unk028.word & EFFECT_PRIM_RGB;
    s->unk6C = s->unk68 | EFFECT_PRIM_CODE(0x2C);
    s->unk68 = s->unk68 | EFFECT_PRIM_CODE(0x24);
    s->unk64 = arg3->unk0CE;
    s->unk66 = arg3->unk0CC;
    parts++;
    gte_SetRotMatrix(&arg3->unk034);
    gte_SetTransMatrix(&arg3->unk034);
    for (part = 0; part < count; part++) {
        EffectMeshVertex *vb = vbuf;
        s16 *stream = (s16 *)((u8 *)arg0->parts + *parts++);
        s32 groups;
        s32 g;
        s32 n;
        s32 v;
        s32 tris;
        EffectMeshTri *tri;
        MATRIX *jm;
        EffectMeshQuad *quad;
        s32 quads;
        POLY_FT3 *ft;
        POLY_FT4 *ft4;

        if (!((s->unk70 >> part) & 1)) {
            continue;
        }
        groups = *stream++;
        for (g = 0; g < groups; g++) {
            jm = &joints[*stream++].mtx;
            gte_SetLightMatrix(jm);
            gte_ldbkdir(jm->t[0], jm->t[1], jm->t[2]);
            n = *stream++;
            for (v = 0; v < n; v++) {
                s->unk30.vx = *stream++;
                s->unk30.vy = *stream++;
                s->unk30.vz = *stream++;
                gte_ldv0(&s->unk30);
                gte_mvmva(1, 1, 0, 1, 0);
                gte_stsv(&s->unk30);
                s->unk48 = (s->unk30.vy * 12) & 0xFFF;
                s->unk48 = (s->unk48 + s->unk66) & 0xFFF;
                s->unk40 = rsin(s->unk48) * s->unk64 / 0x40000;
                s->unk44 = rcos(s->unk48) * s->unk64 / 0x40000;
                vb->pos.vx = s->unk30.vx + s->unk40;
                vb->pos.vy = s->unk30.vy;
                vb->pos.vz = s->unk30.vz + s->unk44;
                vb++;
            }
        }
        stream = (s16 *)(((u32)stream + 3) & ~3);
        tris = *stream++;
        quads = *stream++;
        stream += 4;
        tri = (EffectMeshTri *)stream;
        vb = vbuf;
        ft = ft3;
        for (g = 0; g < tris; g++) {
            s->unk54 = tri->idx0 & EFFECT_MESH_INDEX_MASK;
            s->unk58 = tri->idx1 & EFFECT_MESH_INDEX_MASK;
            s->unk5C = tri->idx2 & EFFECT_MESH_INDEX_MASK;
            gte_ldv3(&vb[s->unk54].pos, &vb[s->unk58].pos, &vb[s->unk5C].pos);
            gte_rtpt();
            gte_nclip();
            gte_stopz(&s->unk4C);
            if (s->unk4C > 0) {
                gte_stsxy3_ft3(ft);
                gte_avsz3();
                gte_stotz(&s->unk50);
                s->unk50 = (u32)s->unk50 >> 2;
                ft->tag = EFFECT_PRIM_TAG(POLY_FT3);
                *(u32 *)&ft->u0 = tri->uv0;
                *(u32 *)&ft->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft->u2 = tri->uv2;
                *(u32 *)&ft->r0 = s->unk68;
                if (tri->tpage & EFFECT_MESH_TPAGE_ABE) {
                    ft->code |= 2;
                }
                addPrim(&arg1[s->unk50], ft);
                ft++;
            }
            tri++;
        }
        quad = (EffectMeshQuad *)tri;
        ft4 = (POLY_FT4 *)ft;
        for (g = 0; g < quads; g++) {
            s->unk54 = quad->idx0 & EFFECT_MESH_INDEX_MASK;
            s->unk58 = quad->idx1 & EFFECT_MESH_INDEX_MASK;
            s->unk5C = quad->idx2 & EFFECT_MESH_INDEX_MASK;
            gte_ldv3(&vb[s->unk54].pos, &vb[s->unk58].pos, &vb[s->unk5C].pos);
            gte_rtpt();
            gte_nclip();
            gte_stopz(&s->unk4C);
            if (s->unk4C > 0) {
                gte_stsxy3_ft3(ft4);
                s->unk60 = quad->idx3 & EFFECT_MESH_INDEX_MASK;
                gte_ldv0(&vb[s->unk60].pos);
                gte_rtps();
                gte_stsxy(&ft4->x3);
                gte_avsz4();
                gte_stotz(&s->unk50);
                s->unk50 = (u32)s->unk50 >> 2;
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                *(u32 *)&ft4->r0 = s->unk6C;
                if (quad->tpage & EFFECT_MESH_TPAGE_ABE) {
                    ft4->code |= 2;
                }
                addPrim(&arg1[s->unk50], ft4);
                ft4++;
            }
            quad++;
        }
        ft3 = (POLY_FT3 *)ft4;
    }
    arg3->unk00C[0] = (s32)ft3;
    func_800B36B8(sizeof(func_801A168C_scratch));
}

void func_801A1E00(EffectRender *arg0) {
    BattleEffectSlot *slot = arg0->slot;

    func_801A0FEC(arg0, slot);
    if (arg0->unk0DA != 0xFF) {
        func_800BC420(&slot->unk060);
    } else if (func_800BCA3C(&slot->unk060, &slot->unk060.unk00C) != 0) {
        func_800BCF6C(&slot->unk060, &slot->unk060.unk00C, arg0->unk0D8);
    }
    CompMatrix(&D_800F02C8, &arg0->unk014, &arg0->unk034);
    if (!(slot->flags & BATTLE_SLOT_FLAG_UNK20)) {
        *arg0->unk00C = func_800BC060(slot, D_800FA5E8->unk4040, 0x10, *arg0->unk00C);
    }
    func_801A121C(arg0);
    func_801A168C(slot->unk060.mesh, D_800FA5E8->ot, 4, arg0);
    if (slot->unk078 != NULL) {
        func_801A168C(slot->unk078->mesh, D_800FA5E8->ot, 4, arg0);
    }
    if (arg0->unk0DA != 0xFF) {
        func_800BC420(&slot->unk060);
    }
}
