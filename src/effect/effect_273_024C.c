/**
 * @file effect_273_024C.c
 * @brief Mad Rush
 */
#include "common.h"
#include "effect/effect_273_024C.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object16.h"
#include "effect/effect_273_0F9C.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"

void func_801A024C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A0350(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A0350_arg2 *req = (func_801A0350_arg2 *)arg2;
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
        func_801A024C((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unk8);
        prim->unk04 = (s32 *)req->unk8;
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
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    D_801C54E4 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C54E4);
    func_800B36B8(sizeof(BattleEffectPrim));
}
