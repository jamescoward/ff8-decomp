/**
 * @file effect_317_024C.c
 * @brief Acid (Quistis)
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_317_024C.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/pose.h"
#include "effect/lib/emit.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object11.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "effect/effect_317_1268.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR *unk8;
} func_801A0474_arg2;

void func_801A024C(MATRIX *arg0, MATRIX *arg1) {
    VECTOR side;
    VECTOR up;
    VECTOR forward;

    up.vx = arg0->m[0][1];
    up.vy = arg0->m[1][1];
    up.vz = arg0->m[2][1];
    VectorNormal(&up, &up);
    arg1->m[0][1] = up.vx;
    arg1->m[1][1] = up.vy;
    arg1->m[2][1] = up.vz;
    side.vx = up.vy;
    side.vy = -up.vx;
    side.vz = 0;
    VectorNormal(&side, &side);
    arg1->m[0][0] = side.vx;
    arg1->m[1][0] = side.vy;
    arg1->m[2][0] = side.vz;
    OuterProduct12(&side, &up, &forward);
    VectorNormal(&forward, &forward);
    arg1->m[0][2] = forward.vx;
    arg1->m[1][2] = forward.vy;
    arg1->m[2][2] = forward.vz;
    arg1->t[0] = arg0->t[0];
    arg1->t[1] = arg0->t[1];
    arg1->t[2] = arg0->t[2];
}

void func_801A0370(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A0474(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A0474_arg2 *req = (func_801A0474_arg2 *)arg2;
    BattleEffectPrim *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->dispatch = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else {
        func_801A0370((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unk8);
        prim->unk04 = (s32 *)req->unk8;
    }
    effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_1000) {
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&req->unk0);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        gte_SetRotMatrix(&D_801AAA34);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(&scale);
        m.t[0] += scale.vx;
        m.t[1] += scale.vy;
        m.t[2] += scale.vz;
        MulMatrix2(&D_801AAA34, &m);
    } else {
        pos.vx += req->unk0.vx;
        pos.vy += req->unk0.vy;
        pos.vz += req->unk0.vz;
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        MulMatrix2(&D_800F02C8, &m);
    }
    m.t[0] += D_800F02C8.t[0];
    m.t[1] += D_800F02C8.t[1];
    m.t[2] += D_800F02C8.t[2];
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        scale.vx = arg1->scale[0];
        scale.vy = arg1->scale[1];
        scale.vz = arg1->scale[2];
        ScaleMatrix(&m, &scale);
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    D_801D34C4 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D34C4);
    func_800B36B8(sizeof(BattleEffectPrim));
}
