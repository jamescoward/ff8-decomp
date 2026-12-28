/**
 * @file effect_274_32B4.c
 * @brief Duel
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "effect/effect_274_32B4.h"

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ func_800BB1B4_arg1 unk30;
} func_801A33C0_work; /* 0x5C */

extern SVECTOR D_801D3A7C;
extern s16 D_801D3A80;

MATRIX *func_801A32B4(BattleEffectSlot *arg0, s32 arg1) {
    EffectJoint *joints = arg0->unk060.mesh->skeleton->joints;

    return &joints[arg1].mtx;
}

s32 func_801A32D4(BattleEffectSlot *arg0, s32 arg1, s32 arg2, SVECTOR *arg3) {
    EffectSkeleton *skeleton = arg0->unk060.mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;
    EffectJoint *parent;

    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 >= 0) {
        parent = &joints[joint->unk000];
        D_801D3A80 = (parent->unk002 * arg2) >> 12;
    } else {
        D_801D3A80 = 0;
    }
    SetRotMatrix(&joint->mtx);
    SetTransMatrix(&joint->mtx);
    gte_ldv0(&D_801D3A7C);
    gte_rt();
    gte_stsv(arg3);
    return 0;
}

#ifdef NON_MATCHING
void func_801A33C0(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2, VECTOR *arg3) {
    func_801A33C0_work *work = func_800B3698(sizeof(func_801A33C0_work));
    struct EffectAttachment *attach = &arg0->unk060;
    struct EffectAttachment *other;

    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 0x10, D_800FA5F0);
    RotMatrixYXZ(arg1, &work->unk0);
    work->unk0.t[0] = arg2->vx;
    work->unk0.t[1] = arg2->vy;
    work->unk0.t[2] = arg2->vz;
    CompMatrix(&arg0->mtx, &work->unk0, &work->unk0);
    ScaleMatrix(&work->unk0, arg3);
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    ApplyMatrix(&work->unk0, arg2, &work->unk20);
    work->unk0.t[0] -= work->unk20.vx;
    work->unk0.t[1] -= work->unk20.vy;
    work->unk0.t[2] -= work->unk20.vz;
    func_800BD1B4(attach, &work->unk0);
    work->unk30.unk18 = 320;
    work->unk30.unk14 = 0;
    work->unk30.unk16 = 0;
    work->unk30.unk1A = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk30.unk04 = (func_800BB368_out *)D_800F085C;
    work->unk30.unk1C.word = arg0->unk028.word;
    *(s32 *)&work->unk30.unk28 = 0;
    work->unk30.unk20 = arg0->unk07C;
    work->unk30.unk10 = D_800FA4FC;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    other = arg0->unk078;
    if (other != NULL) {
        work->unk30.unk20 = -1;
        func_800BD1B4(other, &work->unk0);
        D_800FA5F0 = func_800BB1B4(other->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(other);
    }
    func_800B36B8(sizeof(func_801A33C0_work));
}
#else
INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A33C0);
#endif
