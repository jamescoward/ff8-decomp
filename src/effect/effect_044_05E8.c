/**
 * @file effect_044_05E8.c
 * @brief Junk
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object16.h"
#include "effect/effect_044_05E8.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"

void func_801A05E8(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A06EC(s32 *pose, EffectPartPose *part, EffectDrawRequest *arg2) {
    func_801A06EC_arg2 *req = (func_801A06EC_arg2 *)arg2;
    BattleEffectPrim *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    VECTOR scale;

    // The first two scale halves are read a word at a time.
    if ((*(s32 *)part->scale | part->scale[2]) == 0) {
        return;
    }
    if (part->depth >= ONE && *(u32 *)&part->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    model = (s32 *)pose[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[part->mesh + 2]);
    prim->dispatch = (s32 *)anim;
    if (part->frameA == part->frameB) {
        if (part->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[part->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (part->weight == 0) {
        if (part->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[part->frameA * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (part->weight == ONE) {
        if (part->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[part->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else {
        func_801A05E8((EffectVertexAnim *)prim->dispatch, part->frameA, part->frameB, part->weight, req->unk20);
        prim->unk04 = (s32 *)req->unk20;
    }
    effectMatrixSetRotZXY((SVECTOR *)part->rot, &m);
    m.t[0] = part->pos[0];
    m.t[1] = part->pos[1];
    m.t[2] = part->pos[2];
    CompMatrix(&req->m, &m, &m);
    if (*(s32 *)part->scale != ((ONE << 16) | ONE) || part->scale[2] != ONE) {
        scale.vx = part->scale[0];
        scale.vy = part->scale[1];
        scale.vz = part->scale[2];
        ScaleMatrix(&m, &scale);
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    prim->depth = part->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&part->colour;
    }
    D_801B05FC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B05FC);
    func_800B36B8(sizeof(BattleEffectPrim));
}
