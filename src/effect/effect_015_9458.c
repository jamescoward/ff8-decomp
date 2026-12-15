/**
 * @file effect_015_9458.c
 * @brief Draw
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"

static void func_801A9458(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_015/nonmatchings/effect_015_9458", func_801A94B4);

void func_801A94FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_015/nonmatchings/effect_015_9458", func_801A9504);
