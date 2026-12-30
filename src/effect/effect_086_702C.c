/**
 * @file effect_086_702C.c
 * @brief Angelo Cannon
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "character.h"
#include "effect/lib/common.h"
#include "battle/bc_object11.h"

extern SVECTOR D_801DBD58;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_801A702C_scratch;

void MatrixNormal(MATRIX *m, MATRIX *n); // psxsdk/libgte.h has no prototype for it

s32 func_801A702C(BattleEffectSlot *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    SVECTOR pos;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    func_801A702C_scratch *scratch;

    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK02)) {

        pos.vx = arg0->pos.vx;
        pos.vy = arg0->pos.vy;
        pos.vz = arg0->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_801A702C_scratch));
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
        D_801DBD58.vz = (joint->unk002 * arg2) >> 12;
    } else {
        D_801DBD58.vz = 0;
    }
    CompMatrix(&arg0->mtx, &joint->mtx, &scratch->unk0);
    SetRotMatrix(&scratch->unk0);
    SetTransMatrix(&scratch->unk0);
    RotTrans(&D_801DBD58, &scratch->unk20, &scratch->unk30);
    pos.vx = scratch->unk20.vx;
    pos.vy = scratch->unk20.vy;
    pos.vz = scratch->unk20.vz;
    MatrixNormal(&scratch->unk0, arg3);
    arg3->t[0] = pos.vx;
    arg3->t[1] = pos.vy;
    arg3->t[2] = pos.vz;
    func_800B36B8(sizeof(func_801A702C_scratch));
    return 0;
}

void func_801A71C0(void) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            g_effectPrimCursor = (void *)func_800BC060(slot, D_800FA5E8->ot, 4, (s32)g_effectPrimCursor);
        }
    }
}
