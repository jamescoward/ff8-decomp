/**
 * @file effect_023_D4B0.c
 * @brief Psycho Blast
 */
#include "common.h"
#include "effect/effect_023_D4B0.h"
#include "effect.h"

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD4B0);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD528);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD658);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD784);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD7E8);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD8CC);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD9A8);

void func_801AD9F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AD9F8);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801ADA98);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801ADBA8);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801ADD3C);

void func_801ADDBC(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801ADDC4);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801ADE70);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801ADF50);

void func_801ADF98(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801ADFA0);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE040);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE0C4);

void func_801AE10C(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE114);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE1B4);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE344);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE37C);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE490);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE56C);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE598);

void func_801AE5E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE5E8);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE798);

void func_801AE940(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE948);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AE9E0);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEBA4);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEBF0);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEC34);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEC94);

static void func_801AECD8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AECF4(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AECFC);

void func_801AEDBC(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEDC4);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEEA4);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEEF8);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEF78);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEFB8);

void func_801AEFE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AEFE8);

static void func_801AF0A8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF0BC(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AF0D0);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AF140);

static void func_801AF198(EffectEntity *entity) {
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

static void func_801AF1F8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF20C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AF234);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AF278);

static void func_801AF2A0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF2BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_D4B0", func_801AF2C4);
