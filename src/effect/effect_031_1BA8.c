/**
 * @file effect_031_1BA8.c
 * @brief Heartbreak
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/entity.h"
#include "effect/effect_031_1BA8.h"
#include "effect/lib/sprite.h"

extern SVECTOR D_801EB100;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_801A1BA8_scratch;

void MatrixNormal(MATRIX *m, MATRIX *n); // psxsdk/libgte.h has no prototype for it

void func_801A2808(EffectEntity *entity);

static void func_801A27EC(EffectEntity *entity);

void func_801A273C(EffectEntity *entity);

void func_801A2694(EffectEntity *entity);

void func_801A2640(EffectEntity *entity);

void func_801A2590(EffectEntity *entity);

static void func_801A2548(EffectEntity *entity);

void func_801A2524(EffectEntity *entity);

void func_801A247C(EffectEntity *entity);

void func_801A2258(EffectEntity *entity);

void func_801A203C(EffectEntity *entity);

s32 func_801A1BA8(BattleEffectSlot *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    SVECTOR pos;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    func_801A1BA8_scratch *scratch;

    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK02)) {

        pos.vx = arg0->pos.vx;
        pos.vy = arg0->pos.vy;
        pos.vz = arg0->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_801A1BA8_scratch));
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
        D_801EB100.vz = (joint->unk002 * arg2) >> 12;
    } else {
        D_801EB100.vz = 0;
    }
    CompMatrix(&arg0->mtx, &joint->mtx, &scratch->unk0);
    SetRotMatrix(&scratch->unk0);
    SetTransMatrix(&scratch->unk0);
    RotTrans(&D_801EB100, &scratch->unk20, &scratch->unk30);
    pos.vx = scratch->unk20.vx;
    pos.vy = scratch->unk20.vy;
    pos.vz = scratch->unk20.vz;
    MatrixNormal(&scratch->unk0, arg3);
    arg3->t[0] = pos.vx;
    arg3->t[1] = pos.vy;
    arg3->t[2] = pos.vz;
    func_800B36B8(sizeof(func_801A1BA8_scratch));
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A1D3C);

void func_801A1E68(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A1E70);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A1F10);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A203C);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2258);

void func_801A247C(EffectEntity *entity) {
}

s32 func_801A2484(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A203C, func_801A2258, func_801A247C };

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

void func_801A2524(EffectEntity *entity) {
    entity->unk04C = &D_801AD8B0;
    entity->unk052 = 18;
    entity->pc++;
}

static void func_801A2548(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2590(EffectEntity *entity) {
}

s32 func_801A2598(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2524, func_801A2548, func_801A2590 };

    handlers[entity->pc](entity);
    effectDrawSprite(entity);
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

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2640);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2694);

void func_801A273C(EffectEntity *entity) {
}

s32 func_801A2744(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2640, func_801A2694, func_801A273C };

    handlers[entity->pc](entity);
    effectDrawSprite(entity);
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

static void func_801A27EC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A2808(EffectEntity *entity) {
}

s32 func_801A2810(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801A27EC, func_801A2808 };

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
