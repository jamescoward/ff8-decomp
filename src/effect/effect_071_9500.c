/**
 * @file effect_071_9500.c
 * @brief Laser Eye (Quistis)
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object16.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/effect_071_9500.h"
#include "effect/lib/entity.h"

void func_801A981C(EffectEntity *entity);

void func_801A97D4(EffectEntity *entity);

static void func_801A9778(EffectEntity *entity);

void func_801A96D0(EffectEntity *entity);

static void func_801A9674(EffectEntity *entity);

static void func_801A965C(EffectEntity *entity);

void func_801A95B4(EffectEntity *entity);

static void func_801A954C(EffectEntity *entity);

static void func_801A9500(EffectEntity *entity);

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

static void func_801A9500(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0;
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

static void func_801A954C(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += EFFECT_TINT_STEP;
    if (entity->pos.vx >= EFFECT_TINT_MAX) {
        entity->pos.vx = EFFECT_TINT_MAX;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A95B4(EffectEntity *entity) {
}

s32 func_801A95BC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9500, func_801A954C, func_801A95B4 };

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

static void func_801A965C(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

static void func_801A9674(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx -= EFFECT_TINT_STEP;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A96D0(EffectEntity *entity) {
}

s32 func_801A96D8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A965C, func_801A9674, func_801A96D0 };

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

static void func_801A9778(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801A97D4(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A981C(EffectEntity *entity) {
}

s32 func_801A9824(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9778, func_801A97D4, func_801A981C };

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

void func_801A98C4(func_801A98C4_arg0 *arg0, MATRIX *arg1) {
    MATRIX m;
    BattleEffectPrim *prim;

    if (!(arg0->flags & EFFECT_FLAG_DONE)) {
        m = *arg1;
        m.t[0] = arg0->pos.vx;
        m.t[1] = arg0->pos.vy;
        m.t[2] = arg0->pos.vz;
        ScaleMatrix(&m, &arg0->unk30);
        CompMatrix(&D_800F02C8, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = arg0->unk4C;
        prim->unk08.cv = arg0->unk40;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
        prim->depth = arg0->unk50;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        g_effectPrimCursor = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)g_effectPrimCursor);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
}
