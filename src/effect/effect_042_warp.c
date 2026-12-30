/**
 * @file effect_042_warp.c
 * @brief Shoot: the warping mesh and its per-frame handlers.
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/common.h"
#include "effect/lib/rotz.h"
#include "effect/lib/entity.h"
#include "effect/effect_042_warp.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "effect/lib/step.h"
#include "effect/lib/sprite.h"
#include "effect/lib/pose.h"
#include "effect/effect_042_basis.h"
#include "effect/effect_042_script.h"
#include "effect/effect_042.h"
#include "psxsdk/libc.h"

void func_801AC53C(EffectEntity *entity);

static void func_801AC520(EffectEntity *entity);

static void func_801AC4C0(EffectEntity *entity);

void func_801AB0CC(EffectEntity *entity);

static void func_801AB0B0(EffectEntity *entity);

void func_801AAE10(EffectEntity *entity);

void func_801AAAF0(EffectEntity *entity);

static void func_801AAAD4(EffectEntity *entity);

void func_801AA908(EffectEntity *entity);

s32 func_801AC384(EffectEntity *entity);

/** @brief A posed vertex and the projected coordinates reused by its faces. */
typedef struct {
    /* 0x00 */ SVECTOR pos;
    /* 0x08 */ u32 screen;
    /* 0x0C */ s32 depth;
    /* 0x10 */ u32 unk010;
} ShootWarpVertex; /* 0x14 */

/** @brief Battle scratchpad record, with the offsets used by the mesh stream. */
typedef struct {
    /* 0x00 */ MATRIX rotation;
    /* 0x20 */ u32 unk020;
    /* 0x24 */ u32 screen[4];
    /* 0x34 */ SVECTOR projected;
    /* 0x3C */ u8 pad03C[0x4C - 0x3C];
    /* 0x4C */ SVECTOR delta;
    /* 0x54 */ SVECTOR original;
    /* 0x5C */ SVECTOR origin;
    /* 0x64 */ u8 pad064[0x78 - 0x64];
    /* 0x78 */ s32 otz;
    /* 0x7C */ s32 nclip;
    /* 0x80 */ s32 idx0;
    /* 0x84 */ s32 idx1;
    /* 0x88 */ s32 idx2;
    /* 0x8C */ s32 idx3;
    /* 0x90 */ u32 triColour;
    /* 0x94 */ u32 quadColour;
    /* 0x98 */ u32 visible;
    /* 0x9C */ u16 keepWeight;
    /* 0x9E */ u16 warpWeight;
    /* 0xA0 */ s16 radiusX;
    /* 0xA2 */ s16 radiusY;
    /* 0xA4 */ s16 radiusZ;
    /* 0xA6 */ s16 unk0A6;
} ShootWarpScratch; /* 0xA8 */

/** This task keeps up to 16 points from 0x78 on, and a matrix before them, where EffectEntity has separate fields. */
typedef struct {
    /** 0x000 */ u8 pad0[0x1C];
    /** 0x01C */ SVECTOR unk1C;
    /** 0x024 */ u8 pad24[0x4C - 0x24];
    /** 0x04C */ BattleSpriteAnim *unk4C;
    /** 0x050 */ u8 pad50[0x52 - 0x50];
    /** 0x052 */ s16 unk52;
    /** 0x054 */ u8 pad54[0x58 - 0x54];
    /** 0x058 */ MATRIX unk58;
    /** 0x078 */ SVECTOR unk78[16];
    /** 0x0F8 */ SVECTOR unkF8[16];
    /** 0x178 */ SVECTOR unk178[16];
    /** 0x1F8 */ s16 unk1F8;
    /** 0x1FA */ s16 unk1FA;
} func_801AA808_task; /* 0x1FC */

/** The task of func_801ADD60, which keeps a matrix from 0x30 on, where EffectEntity has separate fields. */
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x30 - 0x24];
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ u8 pad50[0x60 - 0x50];
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ u8 pad68[0x74 - 0x68];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ u8 pad82[0x118 - 0x82];
} func_801AB1D0_task; /* 0x118 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ SVECTOR unk40;
} func_801AAE10_work; /* 0x48 */

static void func_801A990C(EffectMesh *mesh, u32 *ot, s32 otShift, D_801E9BC0_Struct *render);

static void func_801A97F0(D_801E9BC0_Struct *arg0, s32 *arg1, EffectRenderPart *arg2, void *arg3, BattleEffectSlot *arg4,
                          s32 arg5) {
    effectZeroWords(arg0, sizeof(D_801E9BC0_Struct));
    arg0->unk60 = arg1;
    arg0->unk64 = arg2;
    arg0->unk68 = arg4;
    arg0->unk6C = &D_800FA5F0;
    arg0->unk70 = &D_800FA5F0;
    arg0->unkD0 = arg5;
    arg2->unk004 = arg3;
    arg2->unk014 = 0;
    arg2->unk016 = 0;
    arg2->unk018 = 320;
    arg2->unk01A = 0;
    arg2->r = 128;
    arg2->g = 128;
    arg2->b = 128;
    arg2->unk020 = -1;
    arg2->unk024 = 0;
}

static void func_801A97F0(D_801E9BC0_Struct *arg0, s32 *arg1, EffectRenderPart *arg2, void *arg3, BattleEffectSlot *arg4, s32 arg5);

static void func_801AA420(D_801E9BC0_Struct *arg0);

static void func_801AA6B0(EffectEntity *entity);

static s32 func_801AA808(EffectEntity *entity);

static void func_801AB3BC(EffectEntity *entity, D_801E9BC0_Struct *arg1);

static void func_801AB528(EffectEntity *entity, D_801E9BC0_Struct *arg1);

static void func_801AAB98(EffectEntity *entity);

static s32 func_801AAD18(EffectEntity *entity);

static void func_801AB174(EffectEntity *entity, D_801E9BC0_Struct *arg1);

static void func_801AB1D0(EffectEntity *entity, D_801E9BC0_Struct *arg1);

static s32 func_801AB788(EffectEntity *entity);

static void func_801ABAA8(EffectEntity *entity);

static void func_801ABC18(EffectEntity *entity);

static void func_801ABC8C(EffectEntity *entity);

static void func_801ABD18(EffectEntity *entity);

static void func_801ABD88(EffectEntity *entity);

static void func_801ABE14(EffectEntity *entity);

static void func_801ABFB4(EffectEntity *entity);

static void func_801AC154(EffectEntity *entity);

static void func_801AC190(EffectEntity *entity);

static void func_801AC264(EffectEntity *entity);

static void func_801AC33C(EffectEntity *entity);

s32 func_801A98AC(s32 arg0) {
    s32 root;
    s32 last;

    if (arg0 > 0) {
        root = arg0;
        do {
            last = root;
            root = (arg0 / last + last) >> 1;
        } while (root < last);
        return root;
    }
    return 0;
}

static void func_801A990C(EffectMesh *mesh, u32 *ot, s32 otShift, D_801E9BC0_Struct *render) {
    POLY_FT3 *ft3;
    ShootWarpVertex *vbuf;
    EffectJoint *joints;
    u32 *parts;
    s32 count;
    BattleEffectSlot *slot;
    ShootWarpScratch *s;
    s32 part;
    POLY_FT4 *ft4;

    parts = mesh->parts;
    ft3 = *(POLY_FT3 **)render->unk6C;
    joints = mesh->skeleton->joints;
    vbuf = (ShootWarpVertex *)render->unk64->unk004;
    count = *parts++;
    slot = render->unk68;
    s = func_800B3698(sizeof(ShootWarpScratch));

    s->warpWeight = render->unkC8;
    s->keepWeight = ONE - s->warpWeight;
    s->origin = render->unk74;
    s->radiusX = render->unkCA;
    s->radiusY = render->unkCC;
    s->radiusZ = render->unkCE;
    s->visible = slot->unk07C;
    s->triColour = slot->unk028.word & EFFECT_PRIM_RGB;
    s->quadColour = s->triColour | EFFECT_PRIM_CODE(0x2C);
    s->triColour |= EFFECT_PRIM_CODE(0x24);
    s->rotation = render->unk0;
    if (render->unk9C.vx != 0) {
        effectMatrixRotX(&s->rotation, render->unk9C.vx);
    }
    if (render->unk9C.vz != 0) {
        effectMatrixRotZ(&s->rotation, render->unk9C.vz);
    }
    if (render->unk9C.vy != 0) {
        effectMatrixRotY(&s->rotation, render->unk9C.vy);
    }
    gte_SetColorMatrix(&s->rotation);
    gte_SetRotMatrix(&render->unk40);
    gte_SetTransMatrix(&render->unk40);
    for (part = 0; part < count; part++) {
        ShootWarpVertex *vb = vbuf;
        s16 *stream = (s16 *)((u8 *)mesh->parts + *parts++);
        s16 *start = stream;
        s32 groups;
        s32 n;
        s32 tris;
        s32 quads;
        s32 g;
        s32 v;
        MATRIX *joint;
        EffectMeshTri *tri;
        EffectMeshQuad *quad;
        POLY_FT3 *ft;
        u32 *screen;

        if (!((s->visible >> part) & 1)) {
            continue;
        }
        groups = *stream++;
        for (g = 0; g < groups; g++) {
            joint = &joints[*stream++].mtx;
            gte_SetLightMatrix(joint);
            gte_ldbkdir(joint->t[0], joint->t[1], joint->t[2]);
            n = *stream++;
            for (v = 0; v < n; v++) {
                s->delta.vx = *stream++;
                s->delta.vy = *stream++;
                s->delta.vz = *stream++;
                gte_ldv0(&s->delta);
                gte_mvmva(1, 1, 0, 1, 0);
                gte_stsv(&s->delta);
                s->delta.vx -= s->origin.vx;
                s->delta.vy -= s->origin.vy;
                s->delta.vz -= s->origin.vz;
                s->original = s->delta;
                VectorNormalSS(&s->delta, &s->delta);
                s->delta.vx = s->delta.vx * s->radiusX / ONE;
                s->delta.vy = s->delta.vy * s->radiusY / ONE;
                s->delta.vz = s->delta.vz * s->radiusZ / ONE;
                gte_lddp(s->keepWeight);
                gte_ldsv(&s->original);
                gte_gpf1();
                gte_lddp(s->warpWeight);
                gte_ldsv(&s->delta);
                gte_gpl1();
                gte_stsv(&s->delta);
                gte_ldv0(&s->delta);
                gte_mvmva(1, 2, 0, 3, 0);
                gte_stsv(&s->delta);
                s->delta.vx += s->origin.vx;
                s->delta.vy += s->origin.vy;
                s->delta.vz += s->origin.vz;
                vb->pos = s->delta;
                vb++;
            }
        }
        /* Project the posed vertices, preserving the mesh stream traversal. */
        stream = start;
        vb = vbuf;
        groups = *stream++;
        for (g = 0; g < groups; g++) {
            stream++;
            n = *stream++;
            for (v = 0; v < n; v++) {
                s->projected = vb->pos;
                stream += 3;
                gte_ldv0(&s->projected);
                gte_rtps();
                gte_stsxy(&vb->screen);
                gte_stsz(&vb->depth);
                vb++;
            }
        }
        /* The face header begins on a word boundary after the vertex groups. */
        stream = (s16 *)(((u32)stream + 3) & ~3);
        tris = *stream++;
        quads = *stream++;
        stream += 4;
        tri = (EffectMeshTri *)stream;
        vb = vbuf;
        ft = ft3;
        for (g = 0; g < tris; g++) {
            s->idx0 = tri->idx0 & EFFECT_MESH_INDEX_MASK;
            s->idx1 = tri->idx1 & EFFECT_MESH_INDEX_MASK;
            s->idx2 = tri->idx2 & EFFECT_MESH_INDEX_MASK;
            screen = s->screen;
            s->screen[0] = vb[s->idx0].screen;
            screen[1] = vb[s->idx1].screen;
            screen[2] = vb[s->idx2].screen;
            gte_ldsxy3(screen[0], screen[1], screen[2]);
            gte_nclip();
            gte_stopz(&s->nclip);
            if (s->nclip > 0) {
                ft->tag = EFFECT_PRIM_TAG(POLY_FT3);
                *(u32 *)&ft->x0 = s->screen[0];
                *(u32 *)&ft->x1 = screen[1];
                *(u32 *)&ft->x2 = screen[2];
                *(u32 *)&ft->u0 = tri->uv0;
                *(u32 *)&ft->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft->u2 = tri->uv2;
                *(u32 *)&ft->r0 = s->triColour;
                if (tri->tpage & EFFECT_MESH_TPAGE_ABE) {
                    setSemiTrans(ft, 1);
                }
                s->otz = (vb[s->idx0].depth + vb[s->idx1].depth +
                          vb[s->idx2].depth) / 3 >> otShift;
                addPrim(&ot[s->otz], ft);
                ft++;
            }
            tri++;
        }
        quad = (EffectMeshQuad *)tri;
        ft4 = (POLY_FT4 *)ft;
        for (g = 0; g < quads; g++) {
            s->idx0 = quad->idx0 & EFFECT_MESH_INDEX_MASK;
            s->idx1 = quad->idx1 & EFFECT_MESH_INDEX_MASK;
            s->idx2 = quad->idx2 & EFFECT_MESH_INDEX_MASK;
            screen = s->screen;
            s->screen[0] = vb[s->idx0].screen;
            screen[1] = vb[s->idx1].screen;
            screen[2] = vb[s->idx2].screen;
            gte_ldsxy3(screen[0], screen[1], screen[2]);
            gte_nclip();
            gte_stopz(&s->nclip);
            if (s->nclip > 0) {
                s->idx3 = quad->idx3 & EFFECT_MESH_INDEX_MASK;
                screen[3] = vb[s->idx3].screen;
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&ft4->x0 = s->screen[0];
                *(u32 *)&ft4->x1 = screen[1];
                *(u32 *)&ft4->x2 = screen[2];
                *(u32 *)&ft4->x3 = screen[3];
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                *(u32 *)&ft4->r0 = s->quadColour;
                if (quad->tpage & EFFECT_MESH_TPAGE_ABE) {
                    setSemiTrans(ft4, 1);
                }
                s->otz = (vb[s->idx0].depth + vb[s->idx1].depth +
                          vb[s->idx2].depth + vb[s->idx3].depth) >> (otShift + 2);
                addPrim(&ot[s->otz], ft4);
                ft4++;
            }
            quad++;
        }
        ft3 = (POLY_FT3 *)ft4;
    }
    *(POLY_FT3 **)render->unk6C = ft3;
    func_800B36B8(sizeof(ShootWarpScratch));
}

static void func_801AA420(D_801E9BC0_Struct *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unkD0];

    arg0->unk20 = slot->mtx;
    func_800BC420(&slot->unk060);
    gte_MulMatrix0(&D_800F02C8, &arg0->unk20, &arg0->unk40);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(arg0->unk20.t);
    gte_rt();
    gte_stlvnl(arg0->unk40.t);
    *arg0->unk6C = func_800BC060(slot, &D_800FA5E8->ot[4095], 16, *arg0->unk6C);
    func_801A990C(slot->unk060.mesh, D_800FA5E8->ot, 4, arg0);
    if (slot->unk078 != NULL) {
        func_801A990C(slot->unk078->mesh, D_800FA5E8->ot, 4, arg0);
    }
    func_800BC420(&slot->unk060);
}

static void func_801AA68C(EffectEntity *entity) {
    entity->unk04C = &D_801AEA6C;
    entity->unk052 = 15;
    entity->pc++;
}

static void func_801AA6B0(EffectEntity *entity) {
    s32 i;

    for (i = 0; i < ((func_801AA808_task *)entity)->unk1F8; i++) {
        ((func_801AA808_task *)entity)->unkF8[i].vx -= ((func_801AA808_task *)entity)->unkF8[i].vx * 0x300 / ONE;
        ((func_801AA808_task *)entity)->unkF8[i].vy -= ((func_801AA808_task *)entity)->unkF8[i].vy * 0x300 / ONE;
        ((func_801AA808_task *)entity)->unkF8[i].vz -= ((func_801AA808_task *)entity)->unkF8[i].vz * 0x300 / ONE;
        ((func_801AA808_task *)entity)->unk78[i].vx += ((func_801AA808_task *)entity)->unkF8[i].vx / 16;
        ((func_801AA808_task *)entity)->unk78[i].vy += ((func_801AA808_task *)entity)->unkF8[i].vy / 16;
        ((func_801AA808_task *)entity)->unk78[i].vz += ((func_801AA808_task *)entity)->unkF8[i].vz / 16;
    }
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AA800(EffectEntity *entity) {
}

static s32 func_801AA808(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AA68C, func_801AA6B0, func_801AA800 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < ((func_801AA808_task *)entity)->unk1F8; i++) {
        entity->pos = ((func_801AA808_task *)entity)->unk78[i];
        effectDrawSprite(entity);
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801AA908(EffectEntity *entity) {
    func_801AA808_task *task = effectSpawnTask(&D_801E2300, func_801AA808, sizeof(func_801AA808_task), entity);
    s16 angle;
    s32 distance;
    s16 speed;
    s32 i;

    task->unk1F8 = 8;
    for (i = 0; i < task->unk1F8; i++) {
        task->unk78[i] = entity->pos;
        if (entity->unk024 == 0) {
            angle = i * 0x200;
        } else {
            angle = i * 0x200 + 0x100;
        }
        distance = rand() & 0x1FF;
        task->unk1C.vx += rsin(angle) * distance / ONE;
        task->unk1C.vz += rcos(angle) * distance / ONE;
        speed = rand() & 0x7FF;
        speed += 0x400;
        task->unkF8[i].vx = rsin(angle) * speed / ONE;
        task->unkF8[i].vz = rcos(angle) * speed / ONE;
        task->unkF8[i].vy = -(rand() & 0x3FF) - 0x80;
    }
    if (entity->unk024 > 0) {
        entity->pc++;
    }
}

static void func_801AAAD4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AAAF0(EffectEntity *entity) {
}

static s32 func_801AAAF8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AA908, func_801AAAD4, func_801AAAF0 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801AAB98(EffectEntity *entity) {
    s32 i;

    for (i = 0; i < ((func_801AA808_task *)entity)->unk1F8; i++) {
        ((func_801AA808_task *)entity)->unkF8[i].vy += ((func_801AA808_task *)entity)->unk178[i].vy;
        ((func_801AA808_task *)entity)->unkF8[i].vx -= ((func_801AA808_task *)entity)->unkF8[i].vx * 400 / ONE;
        ((func_801AA808_task *)entity)->unkF8[i].vy -= ((func_801AA808_task *)entity)->unkF8[i].vy * 400 / ONE;
        ((func_801AA808_task *)entity)->unkF8[i].vz -= ((func_801AA808_task *)entity)->unkF8[i].vz * 400 / ONE;
        ((func_801AA808_task *)entity)->unk78[i].vx += ((func_801AA808_task *)entity)->unkF8[i].vx / 16;
        ((func_801AA808_task *)entity)->unk78[i].vy += ((func_801AA808_task *)entity)->unkF8[i].vy / 16;
        ((func_801AA808_task *)entity)->unk78[i].vz += ((func_801AA808_task *)entity)->unkF8[i].vz / 16;
    }
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AAD10(EffectEntity *entity) {
}

static s32 func_801AAD18(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801AAB98, func_801AAD10 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < ((func_801AA808_task *)entity)->unk1F8; i++) {
        entity->pos = ((func_801AA808_task *)entity)->unk78[i];
        effectDrawSprite(entity);
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801AAE10(EffectEntity *entity) {
    func_801AAE10_work *work;
    func_801AA808_task *task;
    s32 i;

    work = func_800B3698(sizeof(func_801AAE10_work));
    work->unk20 = ((func_801AA808_task *)entity)->unk58;
    task = effectSpawnTask(&D_801E2300, func_801AAD18, sizeof(func_801AA808_task), entity);
    if (entity->unk024 == 0) {
        task->unk1F8 = 10;
    } else {
        task->unk1F8 = 5;
    }
    if (((func_801AA808_task *)entity)->unk1FA == 0) {
        task->unk4C = &D_801AED90;
        task->unk52 = 7;
    } else {
        task->unk4C = &D_801AEC18;
        task->unk52 = 13;
    }
    for (i = 0; i < task->unk1F8; i++) {
        work->unk40.vx = 0;
        work->unk40.vy = (rand() & 0xFFF) + 0x1000;
        work->unk40.vz = 0;
        effectMatrixIdentity(&work->unk0);
        if ((rand() & 0xFFF) != 0) {
            effectMatrixRotY(&work->unk0, rand() & 0xFFF);
        }
        effectMatrixRotX(&work->unk0, 0x300);
        gte_SetRotMatrix(&work->unk0);
        gte_ldv0(&work->unk40);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&work->unk40);
        task->unk78[i] = entity->pos;
        gte_SetRotMatrix(&work->unk20);
        gte_ldv0(&work->unk40);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&task->unkF8[i]);
        task->unk178[i].vy = (rand() & 0x3F) + 0xB0;
    }
    if (entity->unk024 > 0) {
        entity->pc++;
    }
    func_800B36B8(sizeof(func_801AAE10_work));
}

static void func_801AB0B0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AB0CC(EffectEntity *entity) {
}

static s32 func_801AB0D4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AAE10, func_801AB0B0, func_801AB0CC };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801AB174(EffectEntity *entity, D_801E9BC0_Struct *arg1) {
    D_801DC120_Struct *entry;

    if (entity->unk024 < D_801DC120_COUNT) {
        entry = &D_801DC120[entity->unk024];
        arg1->unkCA = arg1->unkCE = 0x200 - entry->unk0;
        arg1->unkCC = entry->unk0;
        arg1->unk9C.vz = entry->unk2;
    }
}

static void func_801AB1D0(EffectEntity *entity, D_801E9BC0_Struct *arg1) {
    VECTOR scale;
    D_801DC120_Struct *entry;
    func_801AB1D0_task *task;
    func_801AA808_task *child;

    if (entity->unk024 < D_801DC120_COUNT) {
        entry = &D_801DC120[entity->unk024];
        if (entry->unk4 == 1) {
            arg1->unkDE = 1;
        }
        arg1->unkA4.vz = entry->unk6;
        if (entry->unk8 != 0) {
            task = effectSpawnTask(&D_801E9B90, func_801ADD60, sizeof(func_801AB1D0_task), entity);
            task->unk74 = &D_801B07F4;
            task->unk80 = 1;
            task->unk78 = 132;
            task->unk1C = arg1->unk7C;
            task->unk60.vz = entry->unkA;
            effectMatrixIdentity(&task->unk30);
            task->unk30.t[0] = task->unk1C.vx;
            task->unk30.t[1] = task->unk1C.vy;
            task->unk30.t[2] = task->unk1C.vz;
            if (task->unk60.vx != 0) {
                effectMatrixRotX(&task->unk30, task->unk60.vx);
            }
            if (task->unk60.vz != 0) {
                effectMatrixRotZ(&task->unk30, task->unk60.vz);
            }
            scale.vx = scale.vy = scale.vz = entry->unk8;
            ScaleMatrix(&task->unk30, &scale);
            child = effectSpawnTask(&D_801E2300, func_801AB0D4, sizeof(func_801AA808_task), entity);
            child->unk1C = task->unk1C;
            child->unk58 = task->unk30;
            child->unk1FA = entry->unkC;
        }
    }
}

static void func_801AB3BC(EffectEntity *entity, D_801E9BC0_Struct *arg1) {
    BattleEffectSlot *slot = &D_800EF2D0[1];
    SVECTOR pos;
    MATRIX mtx;

    mtx = slot->mtx;
    pos = slot->pos;
    slot->pos.vx = 0;
    slot->pos.vy = 0;
    slot->pos.vz = 0;
    effectMatrixIdentity(&slot->mtx);
    if (arg1->unkD4 == 1) {
        func_800B3960(slot, 240, 0, &arg1->unk74);
    } else {
        func_800B3960(slot, 241, 0, &arg1->unk74);
    }
    arg1->unk74.vx -= slot->pos.vx;
    arg1->unk74.vy -= slot->pos.vy;
    arg1->unk74.vz -= slot->pos.vz;
    slot->mtx = mtx;
    slot->pos = pos;
}

static void func_801AB528(EffectEntity *entity, D_801E9BC0_Struct *arg1) {
    MATRIX m;
    SVECTOR offset;
    SVECTOR from;
    SVECTOR to;
    SVECTOR up;
    SVECTOR dir;
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];
    s16 y;

    if (entity->unk024 < 31) {
        func_800B3960(slot, 24, 0, &from);
        func_800B3960(slot, 21, 0, &to);
        up.vx = 0;
        up.vy = 0;
        up.vz = ONE;
        dir.vx = to.vx - from.vx;
        dir.vy = to.vy - from.vy;
        dir.vz = to.vz - from.vz;
        VectorNormalSS(&dir, &dir);
        func_801A0B04(&arg1->unk0, &dir, &up);
    } else if (entity->unk024 < 39) {
        func_801A9578(slot, 24, 0, &arg1->unk0);
        effectMatrixRotX(&arg1->unk0, 0x800);
    } else {
        effectMatrixIdentity(&arg1->unk0);
    }
    m = arg1->unk0;
    func_800B3960(slot, 24, 0, &arg1->unk7C);
    y = arg1->unk74.vy + 0x400;
    offset.vy = y + (arg1->unkCC - y) * arg1->unkC8 / ONE;
    offset.vx = 0;
    offset.vz = 0;
    if (arg1->unk9C.vz != 0) {
        effectMatrixRotZ(&m, arg1->unk9C.vz);
    }
    if (arg1->unk9C.vx != 0) {
        effectMatrixRotX(&m, arg1->unk9C.vx);
    }
    if (arg1->unk9C.vy != 0) {
        effectMatrixRotY(&m, arg1->unk9C.vy);
    }
    ApplyMatrixSV(&m, &offset, &offset);
    arg1->unk7C.vx += offset.vx;
    arg1->unk7C.vy += offset.vy;
    arg1->unk7C.vz += offset.vz;
}

static s32 func_801AB788(EffectEntity *entity) {
    D_801E9BC0_Struct *state = &D_801E9BC0;
    D_801DC558_Struct *entry = &D_801DC558[state->unkD6];

    switch (entry->unk8) {
    case 0:
        break;
    case 1:
        func_800C2AB0(&D_800EF2D0[state->unkDA], 4);
        D_800EF2D0[state->unkDA].facing = -0x400;
        break;
    case 2:
        func_800C2AB0(&D_800EF2D0[state->unkDC], 4);
        D_800EF2D0[state->unkDC].facing = 0x400;
        break;
    case 3:
        func_800C2AB0(&D_800EF2D0[state->unkDA], 6);
        break;
    case 4:
        func_800C2AB0(&D_800EF2D0[state->unkDC], 6);
        break;
    }
    switch (entry->unk0) {
    case 0:
        state->unkAC = state->unkB4;
        break;
    case 2:
        state->unkAC = state->unkBC;
        break;
    case 3:
    case 4:
        state->unkAC.vx = (state->unkB4.vx + state->unkBC.vx) / 2;
        state->unkAC.vy = entry->unk6;
        state->unkAC.vz = (state->unkB4.vz + state->unkBC.vz) / 2;
        break;
    case 127:
        return 1;
    }
    state->unk94.vx = (state->unkAC.vx - state->unk7C.vx) / entry->unk2;
    state->unk94.vy = (state->unkAC.vy - state->unk7C.vy) / entry->unk2;
    state->unk94.vz = (state->unkAC.vz - state->unk7C.vz) / entry->unk2;
    state->unkD2 = entry->unk2;
    state->unkD6++;
    return 0;
}

static void func_801ABAA8(EffectEntity *entity) {
    D_801E9BC0_Struct *state = &D_801E9BC0;
    BattleEffectSlot *slot = &D_800EF2D0[1];

    func_801A97F0(state, D_801E4280, &D_801E2310, D_801E2340, slot, 1);
    entity->flags |= EFFECT_FLAG_UNK08;
    slot->flags |= BATTLE_SLOT_FLAG_UNK04;
    state->unk8C = slot->pos;
    if ((rand() & 0xFF) == 0) {
        state->unkD4 = 1;
        state->unk9C.vy = 0x800;
    }
    state->unkD8 = 1;
    state->unkDA = 0;
    state->unkDC = 2;
    func_800B3960(&D_800EF2D0[state->unkDA], 241, 0, &state->unkB4);
    func_800B3960(&D_800EF2D0[state->unkDC], 241, 0, &state->unkBC);
    func_801AB3BC(entity, state);
    func_801AB174(entity, state);
    func_801AB528(entity, state);
    func_801AB1D0(entity, state);
    entity->pc++;
}

static void func_801ABC18(EffectEntity *entity) {
    D_801E9BC0_Struct *state = &D_801E9BC0;

    func_801AB3BC(entity, state);
    if (entity->unk024 >= 19) {
        entity->pc++;
    }
    func_801AB174(entity, state);
    func_801AB528(entity, state);
}

static void func_801ABC8C(EffectEntity *entity) {
    D_801E9BC0_Struct *state = &D_801E9BC0;

    func_801AB3BC(entity, state);
    state->unkC8 += 0x200;
    if (state->unkC8 >= ONE) {
        state->unkC8 = ONE;
        entity->pc++;
    }
    func_801AB174(entity, state);
    func_801AB528(entity, state);
}

static void func_801ABD18(EffectEntity *entity) {
    D_801E9BC0_Struct *state = &D_801E9BC0;

    func_801AB3BC(entity, state);
    func_801AB174(entity, state);
    func_801AB528(entity, state);
    func_801AB1D0(entity, state);
    entity->pc++;
}

static void func_801ABD88(EffectEntity *entity) {
    D_801E9BC0_Struct *state = &D_801E9BC0;

    func_801AB3BC(entity, state);
    func_801AB174(entity, state);
    func_801AB528(entity, state);
    func_801AB1D0(entity, state);
    if (entity->unk024 >= 39) {
        func_801AB788(entity);
        entity->pc++;
    }
}

static void func_801ABE14(EffectEntity *entity) {
    MATRIX m;
    SVECTOR pos;
    D_801E9BC0_Struct *state = &D_801E9BC0;
    BattleEffectSlot *slot;

    func_801AB3BC(entity, state);
    func_801AB174(entity, state);
    state->unk7C.vx += state->unk94.vx;
    state->unk7C.vy += state->unk94.vy;
    state->unk7C.vz += state->unk94.vz;
    state->unkD2--;
    if (state->unkD2 <= 0) {
        if (func_801AB788(entity) == 1) {
            slot = &D_800EF2D0[1];
            func_800C2AB0(slot, 6);
            effectMatrixIdentity(&m);
            if (slot->facing != 0) {
                effectMatrixRotY(&m, slot->facing);
            }
            pos.vx = 0;
            pos.vy = 0;
            pos.vz = 0xC00;
            ApplyMatrixSV(&m, &pos, &pos);
            pos.vx += state->unk8C.vx;
            pos.vz += state->unk8C.vz;
            state->unk94.vx = (pos.vx - state->unk7C.vx) / 20;
            state->unk94.vz = (pos.vz - state->unk7C.vz) / 20;
            state->unk94.vy = -0x200;
            state->unkD2 = 0;
            state->unkDE = 3;
            entity->pc++;
        }
    }
    func_801AB1D0(entity, state);
}

static void func_801ABFB4(EffectEntity *entity) {
    D_801E9BC0_Struct *state = &D_801E9BC0;
    BattleEffectSlot *slot = &D_800EF2D0[1];
    EffectEntity *task;
    s32 step;

    func_801AB3BC(entity, state);
    func_801AB174(entity, state);
    step = state->unkD2;
    if (step <= 16) {
        state->unk9C.vx = -(step << 8) & 0xFFF;
        if (state->unkD4 == 1) {
            state->unk9C.vy = 0x800 - (step << 7);
        }
    }
    state->unkC8 -= 0x100;
    if (state->unkC8 <= 0) {
        state->unkC8 = 0;
    }
    state->unk7C.vx += state->unk94.vx;
    state->unk7C.vz += state->unk94.vz;
    state->unk94.vy += 48;
    state->unk7C.vy += state->unk94.vy;
    if (state->unk94.vy > 0 && state->unk7C.vy >= state->unk74.vy) {
        func_800C2AB0(slot, 6);
        state->unk7C.vy = state->unk74.vy;
        task = effectSpawnTask(&D_801E2300, func_801AAAF8, 0x1FC, entity);
        task->pos = slot->pos;
        task->pos.vy = 0;
        func_800C4764(D_801AE9E0, 1, 0x80);
        entity->pc++;
    }
    func_801AB1D0(entity, state);
    state->unkD2++;
}

static void func_801AC154(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[1];

    entity->flags &= ~EFFECT_FLAG_UNK08;
    slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    slot->pos.vy = slot->unk024;
    entity->pc++;
}

static void func_801AC190(EffectEntity *entity) {
    D_801E9BC0_Struct *state = &D_801E9BC0;
    BattleEffectSlot *slot = &D_800EF2D0[1];

    state->unkC4 = slot->flags;
    slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
    if (slot->unk074->unk0 != 6) {
        func_800C2AB0(slot, 26);
        slot->facing = (slot->facing + 0x800) & 0xFFF;
        state->unk94.vx = (state->unk8C.vx - slot->pos.vx) / 16;
        state->unk94.vz = (state->unk8C.vz - slot->pos.vz) / 16;
        state->unkD2 = 16;
        entity->pc++;
    }
}

static void func_801AC264(EffectEntity *entity) {
    D_801E9BC0_Struct *state = &D_801E9BC0;
    BattleEffectSlot *slot = &D_800EF2D0[1];

    slot->pos.vx += state->unk94.vx;
    slot->pos.vz += state->unk94.vz;
    state->unkD2--;
    if (state->unkD2 <= 0) {
        func_800C2AB0(slot, slot->unk074->unk2);
        slot->pos = state->unk8C;
        slot->facing = (slot->facing + 0x800) & 0xFFF;
        entity->pc++;
    }
}

static void func_801AC33C(EffectEntity *entity) {
    D_801E9BC0_Struct *state;
    BattleEffectSlot *slot;
    state = &D_801E9BC0;
    slot = &D_800EF2D0[1];
    slot->flags &= ~BATTLE_SLOT_FLAG_UNK1000;
    slot->flags |= state->unkC4 & BATTLE_SLOT_FLAG_UNK1000;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AC37C(EffectEntity *entity) {
}

s32 func_801AC384(EffectEntity *entity) {
    EffectHandler handlers[12] = {
        func_801ABAA8, func_801ABC18, func_801ABC8C, func_801ABD18, func_801ABD88, func_801ABE14,
        func_801ABFB4, func_801AC154, func_801AC190, func_801AC264, func_801AC33C, func_801AC37C
    };
    D_801E9BC0_Struct *state = &D_801E9BC0;
    BattleEffectSlot *slot;

    handlers[entity->pc](entity);
    if (entity->flags & EFFECT_FLAG_UNK08) {
        slot = &D_800EF2D0[1];
        slot->pos.vx = state->unk7C.vx - state->unk74.vx;
        slot->mtx.t[0] = slot->pos.vx;
        slot->pos.vy = state->unk7C.vy - state->unk74.vy;
        slot->mtx.t[1] = slot->pos.vy;
        slot->pos.vz = state->unk7C.vz - state->unk74.vz;
        slot->mtx.t[2] = slot->pos.vz;
        func_801AA420(state);
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801AC4C0(EffectEntity *entity) {
    if (entity->unk024 >= 0x8) {
        effectSpawnTask(&D_801E2300, func_801AC384, 0x1FC, entity);
        entity->pc++;
    }
}

static void func_801AC520(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AC53C(EffectEntity *entity) {
}

s32 func_801AC544(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AC4C0, func_801AC520, func_801AC53C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}
