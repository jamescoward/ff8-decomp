/**
 * @file effect_117_1EE4.c
 * @brief Break
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object16.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/pose.h"
#include "effect/effect_117.h"
#include "effect/effect_117_1EE4.h"
#include "effect/effect_117_314C.h"
#include "effect/lib/rot.h"

void func_801A1EE4(MATRIX *arg0, MATRIX *arg1) {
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

void func_801A2008(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX rz;
    MATRIX ry;
    MATRIX rx;
    MATRIX zy;

    effectMatrixSetRotZ(arg0->vz, &rz);
    effectMatrixSetRotY(arg0->vy, &ry);
    MulMatrix0(&rz, &ry, &zy);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&zy, &rx, arg1);
}

void func_801A2098(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A219C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A219C_arg2 *req = (func_801A219C_arg2 *)arg2;
    BattleEffectPrim *prim;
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
        func_801A2098((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unk18);
        prim->unk04 = (s32 *)req->unk18;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_400) {
        func_801A2008((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    if (req->unk8.pad != 0) {
        pos.vx = arg1->pos[0] * req->unk8.vx >> 12;
        pos.vy = arg1->pos[1] * req->unk8.vy >> 12;
        pos.vz = arg1->pos[2] * req->unk8.vz >> 12;
    } else {
        pos.vx = arg1->pos[0];
        pos.vy = arg1->pos[1];
        pos.vz = arg1->pos[2];
    }
    if (req->unk8.pad != 0) {
        ScaleMatrix(&m, &req->unk8);
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_1000) {
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&req->unk0);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        gte_SetRotMatrix(&D_801AE8B0);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(&scale);
        m.t[0] += scale.vx;
        m.t[1] += scale.vy;
        m.t[2] += scale.vz;
        MulMatrix2(&D_801AE8B0, &m);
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
        prim->flags = 0x2000;
    } else {
        prim->flags = 0x2030;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_2000) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK04 | BATTLE_EFFECT_PRIM_FLAG_UNK08;
    }
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    if (arg1->index < 28 && arg0[1] < 50) {
        void *head;

        prim->unk2C = -arg1->pos[1] / 2;
        func_801A0020((SVECTOR *)prim->unk04, D_801E47E8->unk4CF0, prim->dispatch[1], prim->unk2C);
        head = D_801E47E4;
        D_801E47E4 = func_801A11B4(prim, D_800FA5E8->ot, 0, head);
    } else {
        D_801E47E4 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E47E4);
    }
    func_800B36B8(sizeof(BattleEffectPrim));
}
