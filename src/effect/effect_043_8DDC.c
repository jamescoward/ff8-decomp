/**
 * @file effect_043_8DDC.c
 * @brief Melting Bubble
 */
#include "common.h"
#include "effect.h"

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A8DDC);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A9084);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A9230);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A92C4);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A9320);

void func_801A9368(void) {
}

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A9370);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A9410);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A9468);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A949C);

void func_801A9524(void) {
}

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A952C);

static void func_801A9608(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A961C(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A9630);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A96A4);

static void func_801A96FC(EffectEntity *entity) {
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

static void func_801A975C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9770(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A9798(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A97AC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A97C0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A97DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_8DDC", func_801A97E4);
