/**
 * @file effect_107_2B6C.c
 * @brief Demi
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "effect.h"
#include "effect/effect_107_2B6C.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libgpu.h"

#define FUNC_801A32A4_FLAG_1 0x1
#define FUNC_801A32A4_FLAG_2 0x2
#define FUNC_801A32A4_FLAG_4 0x4
#define FUNC_801A32A4_FLAG_8 0x8
#define FUNC_801A32A4_FLAG_10 0x10

// A projected vertex: its screen position, its depth and which screen edges it is outside of.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 unk6[2];
} func_801A32A4_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A32A4_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ CVECTOR unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ func_801A32A4_vertex unk24[4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ u8 pad50[0x4];
    /** 0x54 */ u16 *unk54;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ s16 unk5A;
    /** 0x5C */ s16 unk5C;
    /** 0x5E */ s16 unk5E;
} func_801A30A0_arg1;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A30A0_arg1 unk20;
} func_801A3534_work;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_801A36C4_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_801A39DC_packet;

extern u16 D_801ACA54[][128];
extern u8 D_801AEA54[][128];

void func_801A32A4(s16 **arg0, func_801A32A4_vertex **arg1, func_801A30A0_arg1 *arg2);

void *func_801A36C4(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801A2B6C(func_801A30A0_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A32A4_vertex *verts = arg0->unk4;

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

void *func_801A30A0(EffectMesh *arg0, func_801A30A0_arg1 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A32A4_vertex *verts;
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
                func_801A32A4(&stream, &verts, arg1);
            }
            // The faces start at the next word.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            arg1->unkC = *stream++;
            arg1->unkE = *stream++;
            arg1->unk10 = *stream++;
            arg1->unk12 = *stream++;
            arg1->unk0 = stream;
            arg4 = func_801A2B6C(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

#ifdef NON_MATCHING
void func_801A32A4(s16 **arg0, func_801A32A4_vertex **arg1, func_801A30A0_arg1 *arg2) {
    func_801A32A4_vertex *out = *arg1;
    s16 *stream = *arg0;
    s32 count;
    s16 dx;
    s16 dy;
    s16 distX;
    s16 distY;
    s32 range;
    s32 scale;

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
            *(s16 *)out->unk6 = FUNC_801A32A4_FLAG_10;
        } else {
            dy = arg2->unk24[0].unk0.vy - arg2->unk5C;
            dx = arg2->unk24[0].unk0.vx - arg2->unk5A;
            distX = abs(dx);
            if (distX >= 128) {
                distX = 128;
            }
            distY = abs(dy);
            if (distY >= 128) {
                distY = 128;
            }
            if (arg2->unk5E < distX) {
                arg2->unk5E = distX;
            }
            if (arg2->unk5E < distY) {
                arg2->unk5E = distY;
            }
            range = D_801AEA54[distY][distX];
            if (range != 0 && range < arg2->unk58) {
                scale = arg2->unk54[(range << 7) / arg2->unk58];
                arg2->unk24[0].unk0.vx = arg2->unk5A + ((dx * scale) >> 12);
                arg2->unk24[0].unk0.vy = arg2->unk5C + ((dy * scale) >> 12);
            }
            if (arg2->unk24[0].unk0.vx < arg2->unk14) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A32A4_FLAG_1;
            } else if (arg2->unk24[0].unk0.vx >= arg2->unk18) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A32A4_FLAG_2;
            }
            if (arg2->unk24[0].unk0.vy < arg2->unk16) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A32A4_FLAG_4;
            } else if (arg2->unk24[0].unk0.vy >= arg2->unk1A) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A32A4_FLAG_8;
            }
            *out = arg2->unk24[0];
        }
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}
#else
INCLUDE_ASM("asm/ovl/effect_107/nonmatchings/effect_107_2B6C", func_801A32A4);
#endif

s16 func_801A3534(BattleEffectSlot *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    struct EffectAttachment *attach;
    struct EffectAttachment *second;
    func_801A3534_work *work;

    work = func_800B3698(sizeof(func_801A3534_work));
    work->unk20.unk5A = arg1;
    work->unk20.unk5C = arg2;
    work->unk20.unk58 = arg3;
    work->unk20.unk5E = 0;
    attach = &arg0->unk060;
    work->unk20.unk54 = D_801ACA54[arg4];
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 0x10, D_800FA5F0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk18 = 320;
    work->unk20.unk1A = 216;
    work->unk20.unk4 = (func_801A32A4_vertex *)D_800F085C;
    *(u32 *)&work->unk20.unk1C = arg0->unk028.word;
    work->unk20.unk20 = arg0->unk07C;
    D_800FA5F0 = (s32)func_801A30A0(attach->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
    func_800BC420(attach);
    second = arg0->unk078;
    if (second != NULL) {
        work->unk20.unk20 = -1;
        func_800BD1B4(second, &work->unk0);
        D_800FA5F0 = (s32)func_801A30A0(second->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
        func_800BC420(second);
    }
    func_800B36B8(sizeof(func_801A3534_work));
    return work->unk20.unk5E;
}

#ifdef NON_MATCHING
void *func_801A36C4(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTri *rec;
    func_801A36C4_packet *p;
    func_801A36C4_packet *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    s32 otz;
    s32 *verts;
    s32 *data;

    data = arg0->cursor;
    count = *data;
    verts = (s32 *)arg0->verts;
    arg0->cursor = data + 1;
    rec = (EffectEmitGouraudTri *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->idx0], &verts[rec->idx1], &verts[rec->idx2]);
        gte_rtpt();
        setlen(p, 6);
        p->unk4 = rec->colour0;
        gte_stflg(&arg0->gteFlag);
        if (arg0->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        clip = 0;
        gte_stopz(&arg0->nclip);
        if (arg0->nclip < 0 && !(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
            continue;
        }
        gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
        gte_avsz3();
        if (p->unk8 >= EFFECT_EMIT_CLIP_X) {
            clip = EFFECT_CLIP_X0;
        }
        if (p->unk10 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk18 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk12 >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk1A >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y2;
        }
        if ((clip & EFFECT_CLIP_TRI_X) == EFFECT_CLIP_TRI_X || (clip & EFFECT_CLIP_TRI_Y) == EFFECT_CLIP_TRI_Y) {
            continue;
        }
        gte_stotz(&arg0->otz);
        p->unkC = rec->colour1;
        p->unk14 = rec->colour2;
        otz = arg0->otz + arg0->depth;
        arg0->otz = otz;
        if (otz >= 0) {
            poly = p;
            p++;
            tpage = (DR_TPAGE *)p;
            p = (func_801A36C4_packet *)(tpage + 1);
            ot = &arg1[otz >> arg2];
            setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
            addPrim(ot, tpage);
            addPrim(ot, poly);
            tpage = (DR_TPAGE *)p;
            p = (func_801A36C4_packet *)(tpage + 1);
            setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
            addPrim(ot, tpage);
        }
    }
    arg0->cursor = (s32 *)rec;
    return p;
}
#else
INCLUDE_ASM("asm/ovl/effect_107/nonmatchings/effect_107_2B6C", func_801A36C4);
#endif

static void *func_801A39DC(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudQuad *rec;
    func_801A39DC_packet *p;
    func_801A39DC_packet *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    s32 otz;
    s32 *verts;
    s32 *data;

    data = arg0->cursor;
    count = *data;
    verts = (s32 *)arg0->verts;
    arg0->cursor = data + 1;
    rec = (EffectEmitGouraudQuad *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->idx0], &verts[rec->idx1], &verts[rec->idx2]);
        gte_rtpt();
        setlen(p, 8);
        p->unk4 = rec->colour0;
        gte_stflg(&arg0->gteFlag);
        if (arg0->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        clip = 0;
        gte_stopz(&arg0->nclip);
        if (arg0->nclip < 0 && !(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
            continue;
        }
        gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
        gte_ldv0(&verts[rec->idx3]);
        gte_rtps();
        if (p->unk8 >= EFFECT_EMIT_CLIP_X) {
            clip = EFFECT_CLIP_X0;
        }
        if (p->unk10 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk18 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk12 >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk1A >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&p->unk20);
        gte_avsz4();
        if (p->unk20 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X3;
        }
        if (p->unk22 >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y3;
        }
        if ((clip & EFFECT_CLIP_QUAD_X) == EFFECT_CLIP_QUAD_X || (clip & EFFECT_CLIP_QUAD_Y) == EFFECT_CLIP_QUAD_Y) {
            continue;
        }
        gte_stotz(&arg0->otz);
        p->unkC = rec->colour1;
        p->unk14 = rec->colour2;
        p->unk1C = rec->colour3;
        otz = arg0->otz + arg0->depth;
        arg0->otz = otz;
        if (otz >= 0) {
            poly = p;
            p++;
            tpage = (DR_TPAGE *)p;
            p = (func_801A39DC_packet *)(tpage + 1);
            ot = &arg1[otz >> arg2];
            setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
            addPrim(ot, tpage);
            addPrim(ot, poly);
            tpage = (DR_TPAGE *)p;
            p = (func_801A39DC_packet *)(tpage + 1);
            setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
            addPrim(ot, tpage);
        }
    }
    arg0->cursor = (s32 *)rec;
    return p;
}

void *func_801A3D58(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *data = arg0->stream;

    data = (s32 *)((u8 *)data + *data);
    arg0->cursor = data + 4;
    if (data[4] != 0) {
        arg3 = func_801A36C4(arg0, arg1, arg2, arg3);
    } else {
        arg0->cursor = data + 5;
    }
    data = arg0->cursor;
    if (*data != 0) {
        arg3 = func_801A39DC(arg0, arg1, arg2, arg3);
    } else {
        arg0->cursor = data + 1;
    }
    return arg3;
}
