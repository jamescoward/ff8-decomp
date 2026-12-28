/**
 * @file effect_032_299C.c
 * @brief Protect
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/entity.h"
#include "effect/lib/rotz.h"
#include "effect/effect_032_1B9C.h"
#include "effect/effect_032_299C.h"

void func_801A2E34(EffectEntity *entity);

void func_801A2D58(EffectEntity *entity);

void func_801A2CBC(EffectEntity *entity);

/**
 * EffectEntity has two s16s at 0x74 and 0x78 and padding at 0x82, where this task keeps a model pointer, a word and another s16.
 * From 0x94 to its end at 0x504 the task is a pose buffer, where EffectEntity has an attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[284];
} func_801A299C_task;

// The same task as func_801A2A14 and func_801A2B38 read it.
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x30 - 0x24];
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ u8 pad68[0x70 - 0x68];
    /** 0x70 */ CVECTOR unk70;
    /** 0x74 */ u8 pad74[0x7C - 0x74];
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ u8 pad82[0x86 - 0x82];
    /** 0x86 */ s16 unk86;
    /** 0x88 */ u8 pad88[0x8C - 0x88];
    /** 0x8C */ s16 unk8C;
    /** 0x8E */ s16 unk8E;
    /** 0x90 */ s16 unk90;
    /** 0x92 */ s16 unk92;
    /** 0x94 */ s32 unk94[284];
} func_801A2A14_arg0;

void func_801A299C(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801A299C_task *task;

    task = effectSpawnTask(&D_801DC670, arg1, sizeof(func_801A299C_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

void func_801A2A14(func_801A2A14_arg0 *arg0) {
    func_801A1CA0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    if (arg0->unk60.vy != 0) {
        effectMatrixRotY(&req.unk0, arg0->unk60.vy);
    }
    if (arg0->unk60.vx != 0) {
        effectMatrixRotX(&req.unk0, arg0->unk60.vx);
    }
    if (arg0->unk60.vz != 0) {
        effectMatrixRotZ(&req.unk0, arg0->unk60.vz);
    }
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801D2830;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    effectPoseWalk(arg0->unk94, func_801A1CA0, (EffectDrawRequest *)&req);
}

void func_801A2B38(func_801A2A14_arg0 *arg0) {
    func_801A1CA0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801D2830;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    effectPoseWalk(arg0->unk94, func_801A1CA0, (EffectDrawRequest *)&req);
}

void func_801A2C58(EffectEntity *entity) {
    func_801A299C_task *task = (func_801A299C_task *)entity;
    func_801A1CA0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801D2830;
    effectPoseWalk(task->unk94, func_801A1CA0, (EffectDrawRequest *)&req);
}

void func_801A2CBC(EffectEntity *entity) {
    func_801A299C_task *task = (func_801A299C_task *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    effectPoseInit(task->unk74, task->unk94, task->unk78);
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &entity->pos);
    if (entity->pos.vy > -512) {
        entity->pos.vy = -512;
    }
    entity->pc++;
}

void func_801A2D58(EffectEntity *entity) {
    func_801A299C_task *task = (func_801A299C_task *)entity;
    func_801A1CA0_arg2 req;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    effectMatrixRotY(&req.unk0, slot->facing);
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801D2830;
    if (effectPoseWalk(task->unk94, func_801A1CA0, (EffectDrawRequest *)&req) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2E34(EffectEntity *entity) {
}

s32 func_801A2E3C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2CBC, func_801A2D58, func_801A2E34 };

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
