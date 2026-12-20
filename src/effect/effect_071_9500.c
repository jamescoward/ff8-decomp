/**
 * @file effect_071_9500.c
 * @brief Laser Eye (Quistis)
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/effect_071_9500.h"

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

void func_801A95B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9500", func_801A95BC);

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

void func_801A96D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9500", func_801A96D8);

static void func_801A9778(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9500", func_801A97D4);

void func_801A981C(void) {
}

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9500", func_801A9824);

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9500", func_801A98C4);
