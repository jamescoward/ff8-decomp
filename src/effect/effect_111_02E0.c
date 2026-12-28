/**
 * @file effect_111_02E0.c
 * @brief Aura
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object16.h"
#include "effect/effect_111_02E0.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/rot.h"

void func_801A02E0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A03E4(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A03E4_arg2 *req = (func_801A03E4_arg2 *)arg2;
    BattleEffectPrim *prim;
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
        // The match needs anim read back from the primitive here.
        func_801A02E0((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unk24);
        prim->unk04 = (s32 *)req->unk24;
    }
    effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    m.t[0] = arg1->pos[0];
    m.t[1] = arg1->pos[1];
    m.t[2] = arg1->pos[2];
    if (req->unk20[arg1->index] & FUNC_801A03E4_ARG2_UNK20_FLAG_10000000) {
        ApplyMatrixLV(&req->unk0, (VECTOR *)m.t, (VECTOR *)m.t);
        m.t[0] += req->unk0.t[0];
        m.t[1] += req->unk0.t[1];
        m.t[2] += req->unk0.t[2];
    } else {
        CompMatrix(&req->unk0, &m, &m);
    }
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        scale.vx = arg1->scale[0];
        scale.vy = arg1->scale[1];
        scale.vz = arg1->scale[2];
        ScaleMatrix(&m, &scale);
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = (u16)req->unk20[arg1->index] | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    D_801D772C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D772C);
    func_800B36B8(sizeof(BattleEffectPrim));
}

