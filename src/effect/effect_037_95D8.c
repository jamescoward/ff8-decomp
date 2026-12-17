/**
 * @file effect_037_95D8.c
 * @brief Drink Magic
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_037_95D8.h"

void func_801A967C(EffectEntity *entity);

void func_801A9634(EffectEntity *entity);

static void func_801A95D8(EffectEntity *entity);

static void func_801A95D8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_95D8", func_801A9634);

void func_801A967C(EffectEntity *entity) {
}

s32 func_801A9684(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A95D8, func_801A9634, func_801A967C };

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

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_95D8", func_801A9724);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_95D8", func_801A9A0C);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_95D8", func_801A9D4C);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_95D8", func_801AA2CC);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_95D8", func_801AA8EC);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_95D8", func_801AAC10);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_95D8", func_801AAFB4);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_95D8", func_801AB574);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_95D8", func_801ABBFC);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_95D8", func_801ABE28);

INCLUDE_ASM("asm/ovl/effect_037/nonmatchings/effect_037_95D8", func_801ABF3C);
