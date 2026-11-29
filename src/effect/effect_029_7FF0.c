/**
 * @file effect_029_7FF0.c
 * @brief Wind Blast
 */
#include "common.h"
#include "effect/effect_029_7FF0.h"
#include "effect.h"

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A7FF0);

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A804C);

void func_801A8094(void) {
}

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A809C);

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A813C);

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A8198);

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A81CC);

void func_801A82B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A82B8);

static void func_801A8394(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A83A8(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A83BC);

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A842C);

static void func_801A8484(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->unk02E++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801A84E4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A84F8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A8520(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8534(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8548(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8564(void) {
}

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_7FF0", func_801A856C);
