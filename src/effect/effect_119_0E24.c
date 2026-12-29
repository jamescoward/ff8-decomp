/**
 * @file effect_119_0E24.c
 * @brief Stop
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_119_0E24.h"
#include "effect/effect_119_1FD8.h"
#include "battle/bc_object16.h"
#include "battle/bc_object9.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/rot.h"

// The matrix that would have the vector as its translation.
#define MATRIX_WITH_T(vector) ((MATRIX *)((u8 *)(vector) - (u32)&((MATRIX *)0)->t))

void func_801A0E24(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801A0EB4(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX rx;
    MATRIX rz;
    MATRIX ry;
    MATRIX xz;

    effectMatrixSetRotX(arg0->vx, &rx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&rx, &rz, &xz);
    effectMatrixSetRotY(arg0->vy, &ry);
    MulMatrix0(&xz, &ry, arg1);
}

void func_801A0F44(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A1048(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A1048_arg2 *req = (func_801A1048_arg2 *)arg2;
    BattleEffectPrim *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    SVECTOR centre;
    MATRIX stretch;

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
        func_801A0F44((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unk20);
        prim->unk04 = (s32 *)req->unk20;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_400) {
        func_801A0E24((SVECTOR *)arg1->rot, &m);
    } else if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_20000) {
        func_801A0EB4((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        m.t[0] = pos.vx;
        m.t[1] = pos.vy;
        m.t[2] = pos.vz;
    } else {
        // The match needs pos stored a second time.
        pos.vx = pos.vx;
        pos.vy = pos.vy;
        pos.vz = pos.vz;
        if (arg0[1] >= 53 && arg1->index >= 3 && arg1->index < 16 && (arg1->index & 1)) {
            if (arg0[1] == 53) {
                centre.vx = scale.vx = req->unk24.vx + pos.vx;
                centre.vy = scale.vy = req->unk24.vy + pos.vy;
                centre.vz = scale.vz = req->unk24.vz + pos.vz;
                MulMatrix2(&req->unk2C, &m);
                SetRotMatrix(&m);
                // SetTransMatrix only reads the vector, which stands where the matrix would have it.
                SetTransMatrix(MATRIX_WITH_T(&scale));
                switch ((s16)(arg1->index - 3)) {
                case 0:
                    func_801A0A58((func_801A0020_arg0 *)prim, D_801E62C4->unk15FC, 29, &centre);
                    break;
                case 2:
                    func_801A0A58((func_801A0020_arg0 *)prim, D_801E62C4->unk1C54, 76, &centre);
                    break;
                case 4:
                    func_801A0A58((func_801A0020_arg0 *)prim, D_801E62C4->unk2CF4, 232, &centre);
                    break;
                case 6:
                    func_801A0A58((func_801A0020_arg0 *)prim, D_801E62C4->unk5FB4, 52, &centre);
                    break;
                case 8:
                    func_801A0A58((func_801A0020_arg0 *)prim, D_801E62C4->unk6B14, 30, &centre);
                    break;
                case 10:
                    func_801A0A58((func_801A0020_arg0 *)prim, D_801E62C4->unk71A4, 37, &centre);
                    break;
                case 12:
                    func_801A0A58((func_801A0020_arg0 *)prim, D_801E62C4->unk79BC, 58, &centre);
                    break;
                }
            }
            func_800B36B8(sizeof(BattleEffectPrim));
            return;
        }
        gte_SetRotMatrix(&req->unk0);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        MulMatrix2(&req->unk0, &m);
    }
    m.t[0] += req->unk0.t[0];
    m.t[1] += req->unk0.t[1];
    m.t[2] += req->unk0.t[2];
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_100) {
            stretch.m[0][0] = arg1->scale[0];
            stretch.m[1][1] = arg1->scale[1];
            stretch.m[2][2] = arg1->scale[2];
            stretch.m[1][0] = stretch.m[2][0] = stretch.m[0][1] = stretch.m[2][1] = stretch.m[0][2] = stretch.m[1][2] = 0;
            MulMatrix(&m, &stretch);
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
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    } else {
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_2000) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK04 | BATTLE_EFFECT_PRIM_FLAG_UNK08;
    }
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    D_801E62A0 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E62A0);
    func_800B36B8(sizeof(BattleEffectPrim));
}
