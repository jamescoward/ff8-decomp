/**
 * @file effect_031_1BA8.c
 * @brief Heartbreak
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/step.h"
#include "effect/lib/entity.h"
#include "effect/effect_031_1BA8.h"
#include "effect/lib/sprite.h"
#include "psxsdk/libc.h"

extern SVECTOR D_801EB100;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_801A1BA8_scratch;

extern BattleSpriteAnim D_801ADC40;

extern BattleSpriteAnim D_801ADAAC;

extern BattleSpriteAnim D_801ADD1C;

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

s32 func_801A1E70(EffectEntity *entity);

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

void func_801A1D3C(EffectEntity *entity) {
    entity->unk07A += 128;
    entity->unk078 -= entity->unk078 * 768 / ONE;
    entity->unk07A -= entity->unk07A * 768 / ONE;
    entity->unk07C -= entity->unk07C * 768 / ONE;
    entity->pos.vx += entity->unk078 / 16;
    entity->pos.vy += entity->unk07A / 16;
    entity->pos.vz += entity->unk07C / 16;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A1E68(EffectEntity *entity) {
}

s32 func_801A1E70(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801A1D3C, func_801A1E68 };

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

static void func_801A1F10(EffectEntity *arg0, BattleSpriteAnim *arg1, s16 arg2, s16 arg3) {
    func_801A2484_task *task = (func_801A2484_task *)arg0;
    EffectEntity *child;
    s32 angle;

    child = effectSpawnTask(&D_801EF750, func_801A1E70, 128, arg0);
    child->pos = arg0->pos;
    child->unk04C = arg1;
    child->unk052 = arg2;
    angle = rand() & 0xFFF;
    child->unk078 = rcos(angle) * arg3 / ONE;
    child->unk07A = rsin(angle) * arg3 / ONE;
    child->unk07C = arg3 / 2;
    if (rand() & 1) {
        child->unk07C *= -1;
    }
    ApplyMatrixSV(&task->unk58, (SVECTOR *)&child->unk078, (SVECTOR *)&child->unk078);
}

void func_801A203C(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];
    SVECTOR offset;
    MATRIX m;
    s32 i;

    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
    func_801A1BA8(slot, EFFECT_SKELETON_UNK_F0 + 1, 0, &m);
    effectMatrixRotX(&m, 1024);
    offset.vx = 32;
    offset.vy = -32;
    offset.vz = 32;
    ApplyMatrixSV(&m, &offset, &offset);
    entity->pos.vx += offset.vx;
    entity->pos.vy += offset.vy;
    entity->pos.vz += offset.vz;
    for (i = 0; i < 4; i++) {
        func_801A1F10(entity, &D_801ADC40, 7, rand() % 3072 + 1024);
    }
    for (i = 0; i < 16; i++) {
        func_801A1F10(entity, &D_801ADD1C, 8, rand() % 6144 + 2048);
    }
    for (i = 0; i < 6; i++) {
        func_801A1F10(entity, &D_801ADC40, 7, rand() % 4096 + 2048);
    }
    entity->pc++;
}

void func_801A2258(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];
    SVECTOR offset;
    MATRIX m;
    s32 i;

    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
    func_801A1BA8(slot, EFFECT_SKELETON_UNK_F0 + 1, 0, &m);
    effectMatrixRotX(&m, 1024);
    offset.vx = 32;
    offset.vy = -32;
    offset.vz = 32;
    ApplyMatrixSV(&m, &offset, &offset);
    entity->pos.vx += offset.vx;
    entity->pos.vy += offset.vy;
    entity->pos.vz += offset.vz;
    for (i = 0; i < 2; i++) {
        func_801A1F10(entity, &D_801ADC40, 7, rand() % 3072 + 1024);
    }
    for (i = 0; i < 8; i++) {
        func_801A1F10(entity, &D_801ADD1C, 8, rand() % 6144 + 2048);
    }
    for (i = 0; i < 3; i++) {
        func_801A1F10(entity, &D_801ADC40, 7, rand() % 4096 + 2048);
    }
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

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

void func_801A2640(EffectEntity *entity) {
    entity->unk04C = &D_801ADAAC;
    entity->unk052 = 14;
    entity->unk07A = -(rand() & 0x1FF);
    entity->pc++;
}

void func_801A2694(EffectEntity *entity) {
    entity->unk07A += 128;
    entity->unk07A -= entity->unk07A * 768 / ONE;
    entity->pos.vy += entity->unk07A / 16;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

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
