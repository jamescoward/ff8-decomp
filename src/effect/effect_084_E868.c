/**
 * @file effect_084_E868.c
 * @brief Angel Wing
 */
#include "common.h"
#include "effect/effect_084_E868.h"
#include "effect.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/common.h"
#include "effect/lib/emit.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/lib/func_801A745C.h"

void func_801AE868(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX ry;
    MATRIX rx;
    MATRIX rz;
    MATRIX yx;

    effectMatrixSetRotY(arg0->vy, &ry);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&ry, &rx, &yx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&yx, &rz, arg1);
}

void func_801AE8F8(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801AE9FC(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A66E0_arg2 *req = (func_801A66E0_arg2 *)arg2;
    func_801A4EC0_arg0 *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX scaleMtx;

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(func_801A4EC0_arg0));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->unk0 = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else {
        func_801AE8F8((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
        prim->unk4 = (u32 *)req->unk48;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_801AE868((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    // The match needs pos stored a second time.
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
        if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_100) {
            scaleMtx.m[0][0] = arg1->scale[0];
            scaleMtx.m[1][1] = arg1->scale[1];
            scaleMtx.m[2][2] = arg1->scale[2];
            scaleMtx.m[1][2] = 0;
            scaleMtx.m[0][2] = 0;
            scaleMtx.m[2][1] = 0;
            scaleMtx.m[0][1] = 0;
            scaleMtx.m[2][0] = 0;
            scaleMtx.m[1][0] = 0;
            MulMatrix(&m, &scaleMtx);
        } else {
            scale.vx = arg1->scale[0];
            scale.vy = arg1->scale[1];
            scale.vz = arg1->scale[2];
            ScaleMatrix(&m, &scale);
        }
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_4000) {
        prim->unk14 = EFFECT_EMIT_VERTS_SET;
    } else {
        prim->unk14 = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    }
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    if (req->unk56 == 2 && arg1->mesh == 1) {
        prim->unk10 = req->unk58 - 0x7000;
    } else {
        prim->unk10 = req->unk58;
    }
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk1C.x = prim->unk1C.y = 0;
    prim->unk1C.w = prim->unk1C.h = 256;
    prim->unk24.x = prim->unk24.y = 0;
    prim->unk24.w = prim->unk24.h = 256;
    g_effectPrimCursor = func_801A4EC0(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}
