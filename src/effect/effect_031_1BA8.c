/**
 * @file effect_031_1BA8.c
 * @brief Heartbreak
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/step.h"

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A1BA8);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A1D3C);

void func_801A1E68(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A1E70);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A1F10);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A203C);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2258);

void func_801A247C(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2484);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2524);

static void func_801A2548(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2590(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2598);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2640);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2694);

void func_801A273C(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2744);

static void func_801A27EC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A2808(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_1BA8", func_801A2810);
