/**
 * @file effect_017_024C.c
 * @brief Elvoret Entrance
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object16.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/effect_017_024C.h"

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
    /** 0x8 */ s32 unk8[1]; // byte offsets from the start of the model, one per mesh
} func_801A0350_model;

typedef struct {
    /** 0x0 */ func_801A0350_model *unk0;
} func_801A0350_arg0;

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ u32 *unk8;
    /** 0xC */ SVECTOR *unkC;
} func_801A0350_arg2;

#define FUNC_801A0350_ARG2_UNK8_FLAG_10000000 0x10000000

void func_801A024C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A0350(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    // EffectPartFn fixes the parameter types, but the pose state starts with a pointer to the
    // model, and the request starts with a position instead of a pointer to a matrix.
    func_801A0350_arg0 *pose = (func_801A0350_arg0 *)arg0;
    func_801A0350_arg2 *req = (func_801A0350_arg2 *)arg2;
    BattleEffectPrim *prim;
    func_801A0350_model *model;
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
    model = pose->unk0;
    anim = (EffectVertexAnim *)((u8 *)model + model->unk8[arg1->mesh]);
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
        func_801A024C((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unkC);
        prim->unk04 = (s32 *)req->unkC;
    }
    effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    m.t[0] = req->unk0.vx + arg1->pos[0];
    m.t[1] = req->unk0.vy + arg1->pos[1];
    m.t[2] = req->unk0.vz + arg1->pos[2];
    if (req->unk8[arg1->index] & FUNC_801A0350_ARG2_UNK8_FLAG_10000000) {
        ApplyMatrixLV(&D_800F02C8, (VECTOR *)m.t, (VECTOR *)m.t);
        m.t[0] += D_800F02C8.t[0];
        m.t[1] += D_800F02C8.t[1];
        m.t[2] += D_800F02C8.t[2];
    } else {
        CompMatrix(&D_800F02C8, &m, &m);
    }
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        scale.vx = arg1->scale[0];
        scale.vy = arg1->scale[1];
        scale.vz = arg1->scale[2];
        ScaleMatrix(&m, &scale);
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = (u16)req->unk8[arg1->index] | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    D_801C5088 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C5088);
    func_800B36B8(sizeof(BattleEffectPrim));
}
