/**
 * @file effect_069_3A4C.c
 * @brief Griever Summon
 */
#include "common.h"
#include "effect/effect_069_3A4C.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_func_801A459C.h"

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

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A446C);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A4534);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A4910);

static s32 func_801A4B08(void) {

    D_801AE67C = (D_801AE67C * 128 - D_801AE67C - D_801AE67C - D_801AE67C + 14) & 0x7FFF;
    return D_801AE67C;
}

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A4B34);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A4BB4);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A56A4);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5854);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5A2C);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5B24);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5CA4);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5E2C);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5EC0);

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

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A60C4);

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

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A657C);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A6758);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A67E0);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A6864);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A6E00);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A7000);
