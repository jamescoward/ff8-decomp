/**
 * @file effect_083_1DEC.c
 * @brief Absorbed into time...
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_083_1DEC.h"

void func_801A244C(EffectEntity *entity);

void func_801A2190(EffectEntity *entity);

void func_801A2148(EffectEntity *entity);

s32 func_801A2518(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A1DEC);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A1F1C);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A201C);

void func_801A2148(EffectEntity *entity) {
    if (D_801DA964 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A2190);

void func_801A244C(EffectEntity *entity) {
}

static s32 func_801A2454(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2148, func_801A2190, func_801A244C };

    handlers[entity->pc](entity);
    if (D_801DA964 == 0) {
        entity->unk038.vz++;
    }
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

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A2518);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A27D4);

static void func_801A282C(s32 arg0) {
    func_801A2518(arg0);
}

void func_801A284C(void) {
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A2854);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A2918);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A2C00);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A2F40);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A34C0);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A3AE0);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A3E04);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A41A8);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A4768);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A4DF0);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A501C);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A5680);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A58E8);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A5B34);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A5D8C);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_1DEC", func_801A6014);
