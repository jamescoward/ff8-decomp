/**
 * @file effect_032_299C.c
 * @brief Protect
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_032_299C.h"

void func_801A2E34(EffectEntity *entity);

void func_801A2D58(EffectEntity *entity);

void func_801A2CBC(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_299C", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_299C", func_801A2A14);

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_299C", func_801A2B38);

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_299C", func_801A2C58);

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_299C", func_801A2CBC);

INCLUDE_ASM("asm/ovl/effect_032/nonmatchings/effect_032_299C", func_801A2D58);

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
