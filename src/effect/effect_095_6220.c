/**
 * @file effect_095_6220.c
 * @brief Siren Summon (Silent Voice)
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object16.h"
#include "effect/lib/common.h"
#include "effect/lib/rotz.h"
#include "effect/effect_095_6220.h"
#include "effect/lib/func_801A29E8.h"

extern SVECTOR D_801C3100;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_80196480_scratch;

void MatrixNormal(MATRIX *m, MATRIX *n); // psxsdk/libgte.h has no prototype for it

void func_80196220(func_80196220_arg0 *arg0) {
    MATRIX mtx;
    BattleEffectPrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    mtx.t[0] = arg0->pos.vx;
    mtx.t[1] = arg0->pos.vy;
    mtx.t[2] = arg0->pos.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = arg0->unk4C;
    prim->unk08.cv = arg0->unk40;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->depth = arg0->unk50;
    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    g_effectPrimCursor = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)g_effectPrimCursor);
    func_800B36B8(sizeof(BattleEffectPrim));
}

void func_80196340(func_80196220_arg0 *arg0) {
    MATRIX mtx;
    func_801A4EC0_arg0 *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    mtx.t[0] = arg0->pos.vx;
    mtx.t[1] = arg0->pos.vy;
    mtx.t[2] = arg0->pos.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_801A4EC0_arg0));
    prim->unk0 = arg0->unk4C;
    prim->unk8 = *(EffectPrimColor *)&arg0->unk40;
    prim->unk14 = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unkC = arg0->unk50;
    prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk1C.y = 0;
    prim->unk1C.x = 0;
    prim->unk1C.h = 0x100;
    prim->unk1C.w = 0x100;
    prim->unk24.y = 0;
    prim->unk24.x = 0;
    prim->unk24.h = 0x100;
    prim->unk24.w = 0x100;
    prim->unk10 = arg0->unk52;
    g_effectPrimCursor = func_801A4EC0(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}

s32 func_80196480(BattleEffectSlot *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    SVECTOR pos;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    func_80196480_scratch *scratch;

    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK02)) {

        pos.vx = arg0->pos.vx;
        pos.vy = arg0->pos.vy;
        pos.vz = arg0->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_80196480_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joint = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
        if (arg1 & EFFECT_SKELETON_FLAG_80) {
            arg2 = ONE;
            arg1 &= ~EFFECT_SKELETON_FLAG_80;
        }
    }
    joint += arg1;
    if (joint->unk000 >= 0) {
        D_801C3100.vz = (joint->unk002 * arg2) >> 12;
    } else {
        D_801C3100.vz = 0;
    }
    CompMatrix(&arg0->mtx, &joint->mtx, &scratch->unk0);
    SetRotMatrix(&scratch->unk0);
    SetTransMatrix(&scratch->unk0);
    RotTrans(&D_801C3100, &scratch->unk20, &scratch->unk30);
    pos.vx = scratch->unk20.vx;
    pos.vy = scratch->unk20.vy;
    pos.vz = scratch->unk20.vz;
    MatrixNormal(&scratch->unk0, arg3);
    arg3->t[0] = pos.vx;
    arg3->t[1] = pos.vy;
    arg3->t[2] = pos.vz;
    func_800B36B8(sizeof(func_80196480_scratch));
    return 0;
}
