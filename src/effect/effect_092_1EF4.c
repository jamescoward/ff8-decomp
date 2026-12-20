/**
 * @file effect_092_1EF4.c
 * @brief Angelo Search
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_092_1EF4.h"

void func_801A2554(EffectEntity *entity);

void func_801A2298(EffectEntity *entity);

void func_801A2250(EffectEntity *entity);

s32 func_801A2620(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A1EF4);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A2024);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A2124);

void func_801A2250(EffectEntity *entity) {
    if (D_801D9330 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A2298);

void func_801A2554(EffectEntity *entity) {
}

static s32 func_801A255C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2250, func_801A2298, func_801A2554 };

    handlers[entity->pc](entity);
    if (D_801D9330 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A2620);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A28DC);

static void func_801A2934(s32 arg0) {
    func_801A2620(arg0);
}

void func_801A2954(void) {
}

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A295C);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A2A20);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A2D08);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A3048);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A35C8);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A3BE8);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A3F0C);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A42B0);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A4870);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A4EF8);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A5124);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A527C);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A53C0);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A54E0);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A5B44);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A5DAC);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A5FF8);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A6250);

INCLUDE_ASM("asm/ovl/effect_092/nonmatchings/effect_092_1EF4", func_801A64D8);
