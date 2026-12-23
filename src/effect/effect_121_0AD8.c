/**
 * @file effect_121_0AD8.c
 * @brief Blind
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object16.h"
#include "effect/effect_121.h"
#include "effect/effect_121_0AD8.h"
#include "effect/effect_121_1A28.h"
#include "effect/lib/interpolate.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"

// EffectPoseModel stops before the model's list of mesh offsets, which is as long as the model needs.
typedef struct {
    /** 0x00 */ EffectPoseModel unk0;
    /** 0x08 */ s32 unk8[1];
} func_801A0BDC_model;

void func_801A0AD8(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A0BDC(s32 *pose, EffectPartPose *part, EffectDrawRequest *req) {
    // effectPoseWalk only passes the request on, and this callback's caller fills its own struct
    func_801A0BDC_arg2 *request = (func_801A0BDC_arg2 *)req;
    func_801A0BDC_model *model;
    BattleEffectPrim *prim;
    EffectVertexAnim *anim;
    void *frames; // an SVECTOR list here, but BattleEffectPrim holds it as words
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX scaleMatrix;

    // The scale halves and the colour bytes are tested a word at a time, which no field type can express.
    if ((*(s32 *)&part->scale[0] | part->scale[2]) == 0) {
        return;
    }
    if (part->depth >= ONE && *(s32 *)&part->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    // effectPoseInit stores the model's address in the first word of the pose
    model = (func_801A0BDC_model *)pose[0];
    anim = (EffectVertexAnim *)((u8 *)model + model->unk8[part->mesh]);
    prim->dispatch = (s32 *)anim;
    if (part->frameA == part->frameB) {
        if (part->frameB == 0) {
            frames = anim->frames;
        } else {
            frames = &anim->frames[part->frameB * anim->count];
        }
        prim->unk04 = frames;
    } else if (part->weight == 0) {
        if (part->frameA == 0) {
            frames = anim->frames;
        } else {
            frames = &anim->frames[part->frameA * anim->count];
        }
        prim->unk04 = frames;
    } else if (part->weight == ONE) {
        if (part->frameB == 0) {
            frames = anim->frames;
        } else {
            frames = &anim->frames[part->frameB * anim->count];
        }
        prim->unk04 = frames;
    } else {
        // The match needs the address read back from the packet. Passing anim leaves that load out.
        func_801A0AD8((EffectVertexAnim *)prim->dispatch, part->frameA, part->frameB, part->weight, request->unk8);
        // The packet's vertices are indexed in words, so BattleEffectPrim holds them as an s32 pointer.
        prim->unk04 = (s32 *)request->unk8;
    }
    effectMatrixSetRotZXY((SVECTOR *)part->rot, &m);
    pos.vx = part->pos[0];
    pos.vy = part->pos[1];
    pos.vz = part->pos[2];
    if (part->unk004 & EFFECT_PART_POSE_UNK004_FLAG_800) {
        ApplyMatrixSV(&m, &pos, &pos);
    }
    if (part->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&request->unk0);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        m.t[0] += pos.vx;
        m.t[1] += pos.vy;
        m.t[2] += pos.vz;
    } else {
        pos.vx += request->unk0.vx;
        pos.vy += request->unk0.vy;
        pos.vz += request->unk0.vz;
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        MulMatrix2(&D_800F02C8, &m);
    }
    m.t[0] += D_800F02C8.t[0];
    m.t[1] += D_800F02C8.t[1];
    m.t[2] += D_800F02C8.t[2];
    if (*(s32 *)&part->scale[0] != ((ONE << 16) | ONE) || part->scale[2] != ONE) {
        if (part->unk004 & EFFECT_PART_POSE_UNK004_FLAG_100) {
            scaleMatrix.m[0][0] = part->scale[0];
            scaleMatrix.m[1][1] = part->scale[1];
            scaleMatrix.m[2][2] = part->scale[2];
            scaleMatrix.m[1][0] = scaleMatrix.m[2][0] = scaleMatrix.m[0][1] = scaleMatrix.m[2][1] =
                scaleMatrix.m[0][2] = scaleMatrix.m[1][2] = 0;
            MulMatrix(&m, &scaleMatrix);
        } else {
            scale.vx = part->scale[0];
            scale.vy = part->scale[1];
            scale.vz = part->scale[2];
            ScaleMatrix(&m, &scale);
        }
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    prim->depth = part->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&part->colour;
    }
    if (part->mesh == 0 || part->mesh == 3) {
        D_801D8AF0 = func_801A0708(prim, D_800FA5E8->ot, 3, D_801D8AF0);
    } else {
        // func_800CBC68 takes the list head as an s32 because battle code keeps its own head, D_800FA5F0, as one.
        D_801D8AF0 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 3, (s32)D_801D8AF0);
    }
    func_800B36B8(sizeof(BattleEffectPrim));
}
