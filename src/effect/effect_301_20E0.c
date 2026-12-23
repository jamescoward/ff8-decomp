#include "common.h"
#include "effect/effect_301_20E0.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/func_801A0020.h"
#include "effect/lib/interpolate.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/func_801A0370.h"

void func_801A20E0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A21E4(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A21E4_arg2 *req = (func_801A21E4_arg2 *)arg2;
    EffectPrimBuild *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    VECTOR scale;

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
        func_801A20E0((EffectVertexAnim *)prim->stream, arg1->frameA, arg1->frameB, arg1->weight, req->unkC);
        prim->verts = (u32 *)req->unkC;
    }
    effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    m.t[0] = req->unk0.vx + arg1->pos[0];
    m.t[1] = req->unk0.vy + arg1->pos[1];
    m.t[2] = req->unk0.vz + arg1->pos[2];
    CompMatrix(&D_800F02C8, &m, &m);
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        scale.vx = arg1->scale[0];
        scale.vy = arg1->scale[1];
        scale.vz = arg1->scale[2];
        ScaleMatrix(&m, &scale);
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = EFFECT_EMIT_VERTS_SET;
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->color = *(u32 *)&arg1->colour;
    }
    prim->unk018 = req->unk8;
    D_801A6F68 = func_801A1C88(prim, D_800FA5E8->ot, 2, D_801A6F68);
    func_800B36B8(sizeof(EffectPrimBuild));
}
