/**
 * @file effect_046_7444.c
 * @brief Sigh
 */
#include "common.h"
#include "effect/effect_046_7444.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"

#define EFFECT_TINT_MAX 0x400

#define EFFECT_TINT_STEP 0x100

static void func_801A7444(EffectEntity *entity) {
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

static void func_801A7490(EffectEntity *entity) {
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

void func_801A74F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_7444", func_801A7500);

static void func_801A75A0(EffectEntity *entity) {
    entity->pos.vx = EFFECT_TINT_MAX;
    entity->pc++;
}

static void func_801A75B8(EffectEntity *entity) {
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

void func_801A7614(void) {
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_7444", func_801A761C);

static void func_801A76BC(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_7444", func_801A7718);

void func_801A7760(void) {
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_7444", func_801A7768);
