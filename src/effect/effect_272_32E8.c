/**
 * @file effect_272_32E8.c
 * @brief LV Down
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object16.h"
#include "battle/bc_object9.h"
#include "effect/effect_272.h"
#include "effect/lib/emit.h"
#include "effect/lib/func_801A0020.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_272_32E8.h"
#include "effect/lib/rot.h"

void func_801A32E8(MATRIX *arg0, MATRIX *arg1) {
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

void func_801A340C(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801A349C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A35A0(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A35A0_arg2 *req = (func_801A35A0_arg2 *)arg2;
    BattleEffectPrim *prim;
    void **head;
    func_801A11AC_arg0 *part;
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
        func_801A349C((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unk20);
        prim->unk04 = (s32 *)req->unk20;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_400) {
        func_801A340C((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    if (req->unk8.pad != 0) {
        pos.vx = (arg1->pos[0] * req->unk8.vx) >> 12;
        pos.vy = (arg1->pos[1] * req->unk8.vy) >> 12;
        pos.vz = (arg1->pos[2] * req->unk8.vz) >> 12;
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
        gte_SetRotMatrix(&D_801A9EC0);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(&scale);
        m.t[0] += scale.vx;
        m.t[1] += scale.vy;
        m.t[2] += scale.vz;
        MulMatrix2(&D_801A9EC0, &m);
    } else if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&req->unk0);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        m.t[0] += pos.vx;
        m.t[1] += pos.vy;
        m.t[2] += pos.vz;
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
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    prim->unk18 = req->unk18;
    if (arg1->mesh < 2) {
        part = (func_801A11AC_arg0 *)prim;
        part->unk24.x = part->unk24.y = 0;
        part->unk24.w = part->unk24.h = 256;
        part->unk2C.x = part->unk2C.y = 0;
        part->unk2C.w = 256;
        part->unk2C.h = 128;
        part->unk22 = (req->unk1C << (arg1->mesh + 3)) & 0x7F;
        D_801CA3FC = func_801A11AC(part, D_800FA5E8->ot, 2, D_801CA3FC);
    } else if (arg1->mesh == 2 || arg1->mesh == 4) {
        if (arg1->mesh == 2) {
            prim->unk18 *= 2;
        }
        // the prim is 0x58 bytes, so the emitters' view of it fits
        head = &D_801CA3FC;
        *head = func_801A06B0((func_801A11AC_arg0 *)prim, D_800FA5E8->ot, 2, *head);
    } else {
        if (arg1->mesh == 3) {
            prim->unk18 *= 4;
        }
        D_801CA3FC = func_801A1C88((EffectPrimBuild *)prim, D_800FA5E8->ot, 2, D_801CA3FC);
    }
    func_800B36B8(sizeof(BattleEffectPrim));
}
