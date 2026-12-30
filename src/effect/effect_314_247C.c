#include "common.h"
#include "battle.h"
#include "effect/lib/func_801A0020.h"
#include "effect/lib/pose.h"
#include "effect/lib/interpolate.h"
#include "effect/lib/rot.h"

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ SVECTOR *unk34;
} func_801A2580_arg2;

void func_801A2580(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);
extern void *D_801A8C70;

#include "effect/lib/func_801A0370.h"

void func_801A247C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A2580(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A2580_arg2 *req = (func_801A2580_arg2 *)arg2;
    EffectPrimBuild *prim;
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
    prim = func_800B3698(sizeof(EffectPrimBuild));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->stream = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else {
        func_801A247C((EffectVertexAnim *)prim->stream, arg1->frameA, arg1->frameB, arg1->weight, req->unk34);
        prim->verts = (u32 *)req->unk34;
    }
    effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    if (req->unk20.pad != 0) {
        pos.vx = arg1->pos[0] * req->unk20.vx >> 12;
        pos.vy = arg1->pos[1] * req->unk20.vy >> 12;
        pos.vz = arg1->pos[2] * req->unk20.vz >> 12;
    } else {
        pos.vx = arg1->pos[0];
        pos.vy = arg1->pos[1];
        pos.vz = arg1->pos[2];
    }
    if (req->unk20.pad != 0) {
        ScaleMatrix(&m, &req->unk20);
    }
    // The match needs pos read a second time.
    pos.vx = pos.vx;
    pos.vy = pos.vy;
    pos.vz = pos.vz;
    gte_SetRotMatrix(&req->unk0);
    gte_ldv0(&pos);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvnl(m.t);
    MulMatrix2(&req->unk0, &m);
    m.t[0] += req->unk0.t[0];
    m.t[1] += req->unk0.t[1];
    m.t[2] += req->unk0.t[2];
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
        *(u32 *)&prim->color = *(u32 *)&arg1->colour;
    }
    prim->unk018 = req->unk30;
    D_801A8C70 = func_801A1C88(prim, D_800FA5E8->ot, 2, D_801A8C70);
    func_800B36B8(sizeof(EffectPrimBuild));
}
