/**
 * @file effect_125_024C.c
 * @brief Haste
 */
#include "common.h"
#include "effect/effect_125_024C.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object16.h"
#include "effect/effect_125_1320.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"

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

void func_801A0474(s32 *arg0, EffectPartPose *arg1, func_801A0474_arg2 *arg2) {
    BattleEffectPrim *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR vec;
    MATRIX scale;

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
        func_801A0370((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, arg2->unk30);
        prim->unk04 = (s32 *)arg2->unk30;
    }
    effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    if (arg2->unk20.pad != 0) {
        pos.vx = arg1->pos[0] * arg2->unk20.vx >> 12;
        pos.vy = arg1->pos[1] * arg2->unk20.vy >> 12;
        pos.vz = arg1->pos[2] * arg2->unk20.vz >> 12;
    } else {
        pos.vx = arg1->pos[0];
        pos.vy = arg1->pos[1];
        pos.vz = arg1->pos[2];
    }
    if (arg2->unk20.pad != 0) {
        ScaleMatrix(&m, &arg2->unk20);
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_1000) {
        gte_SetRotMatrix(&D_801ABB1C);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(&vec);
        m.t[0] = vec.vx;
        m.t[1] = vec.vy;
        m.t[2] = vec.vz;
        if (!(arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_8000)) {
            MulMatrix2(&D_801ABB1C, &m);
        }
    } else if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        m.t[0] = pos.vx;
        m.t[1] = pos.vy;
        m.t[2] = pos.vz;
    } else {
        // The match needs pos read a second time.
        pos.vx = pos.vx;
        pos.vy = pos.vy;
        pos.vz = pos.vz;
        gte_SetRotMatrix(&arg2->unk0);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        if (!(arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_8000)) {
            MulMatrix2(&arg2->unk0, &m);
        }
    }
    m.t[0] += arg2->unk0.t[0];
    m.t[1] += arg2->unk0.t[1];
    m.t[2] += arg2->unk0.t[2];
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_100) {
            scale.m[0][0] = arg1->scale[0];
            scale.m[1][1] = arg1->scale[1];
            scale.m[2][2] = arg1->scale[2];
            scale.m[1][0] = scale.m[2][0] = scale.m[0][1] = scale.m[2][1] = scale.m[0][2] = scale.m[1][2] = 0;
            MulMatrix(&m, &scale);
        } else {
            vec.vx = arg1->scale[0];
            vec.vy = arg1->scale[1];
            vec.vz = arg1->scale[2];
            ScaleMatrix(&m, &vec);
        }
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_4000) {
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    } else {
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK2000 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_2000) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK04 | BATTLE_EFFECT_PRIM_FLAG_UNK08;
    }
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    D_801DD5CC = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DD5CC);
    func_800B36B8(sizeof(BattleEffectPrim));
}
