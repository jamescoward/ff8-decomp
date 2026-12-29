/**
 * @file effect_042_script.c
 * @brief Shoot: its own draw-script runner and frame handlers.
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_042_script.h"
#include "effect/lib/particle.h"

extern SVECTOR D_801DC118;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_801A9578_scratch;

void MatrixNormal(MATRIX *m, MATRIX *n); // psxsdk/libgte.h has no prototype for it

void func_801A8E7C(EffectDrawScript *script);

void func_801A94D0(EffectEntity *entity);

static void func_801A9488(EffectEntity *entity);

void func_801A942C(EffectEntity *entity);

s32 func_801A9124(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_script", func_801A8E7C);

INCLUDE_ASM("asm/ovl/effect_042/nonmatchings/effect_042_script", func_801A9124);

void func_801A9398(s16 slot) {
    BattleEffectSlot *entry = &D_800EF2D0[slot];

    s16 span = (s16)((u16)entry->unk03C - entry->unk036) * 3;

    if (span > 0x4000) {
        span = 0x4000;
    } else if (span < 0x400) {
        span = 0x400;
    }
    g_effectDrawList->unk21C = span;
    g_effectDrawList->unk218 = span;
    g_effectDrawList->unk214 = span;
}

void func_801A942C(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        func_801A8E7C(script);
        func_801A9124(entity);
        entity->pc++;
    }
}

static void func_801A9488(EffectEntity *entity) {
    if (func_801A9124(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A94D0(EffectEntity *entity) {
}

s32 func_801A94D8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A942C, func_801A9488, func_801A94D0 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

s32 func_801A9578(BattleEffectSlot *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    SVECTOR pos;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    func_801A9578_scratch *scratch;

    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK02)) {

        pos.vx = arg0->pos.vx;
        pos.vy = arg0->pos.vy;
        pos.vz = arg0->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_801A9578_scratch));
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
        D_801DC118.vz = (joint->unk002 * arg2) >> 12;
    } else {
        D_801DC118.vz = 0;
    }
    CompMatrix(&arg0->mtx, &joint->mtx, &scratch->unk0);
    SetRotMatrix(&scratch->unk0);
    SetTransMatrix(&scratch->unk0);
    RotTrans(&D_801DC118, &scratch->unk20, &scratch->unk30);
    pos.vx = scratch->unk20.vx;
    pos.vy = scratch->unk20.vy;
    pos.vz = scratch->unk20.vz;
    MatrixNormal(&scratch->unk0, arg3);
    arg3->t[0] = pos.vx;
    arg3->t[1] = pos.vy;
    arg3->t[2] = pos.vz;
    func_800B36B8(sizeof(func_801A9578_scratch));
    return 0;
}
