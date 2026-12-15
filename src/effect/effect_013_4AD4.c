/**
 * @file effect_013_4AD4.c
 * @brief Dark Mist/Poison Mist
 */
#include "common.h"
#include "effect/effect_013_4AD4.h"
#include "effect.h"
#include "effect/lib/step.h"

static void func_801A4AD4(EffectEntity *entity) {
    entity->unk050++;
    if (entity->unk052 < entity->unk050) {
        entity->unk050 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A4B04);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A4B48);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A4B8C);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A4BB8);

void func_801A4C0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A4C14);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A4D88);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A4E44);

void func_801A4EB8(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A4EC0);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A4FFC);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5158);

void func_801A51E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A51EC);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5294);

static void func_801A539C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A53E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A53EC);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5494);

static void func_801A5578(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A55C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A55C8);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5670);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5838);

void func_801A58FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5904);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A59AC);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5BCC);

void func_801A5CE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5CE8);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5D90);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5DFC);

void func_801A5E30(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5E38);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5ED8);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5F70);

void func_801A5FA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A5FAC);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A604C);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A60FC);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A6144);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A6170);

void func_801A61F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A6200);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A62EC);

void func_801A6360(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A6368);

static void func_801A6438(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A644C);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A64AC);

void func_801A64E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A64E8);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A6720);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A6770);

static void func_801A67D0(EffectEntity *entity) {
    if (entity->unk024 >= 0x46) {
        func_800BFE1C(entity->animSet->anims[entity->unk02A].parts);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A6848(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A6850);

static void func_801A692C(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A6940);

static void func_801A6998(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801A69E8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A6A18(void) {
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4AD4", func_801A6A20);
