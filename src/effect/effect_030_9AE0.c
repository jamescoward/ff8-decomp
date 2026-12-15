/**
 * @file effect_030_9AE0.c
 * @brief Counter Laser-Eye
 */
#include "common.h"
#include "effect.h"

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9AE0);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9B54);

void func_801A9C4C(void) {
}

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9C54);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9CFC);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9EAC);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9F0C);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9F6C);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801A9FD4);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801AA02C);

void func_801AA094(void) {
}

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801AA09C);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801AA554);

static void func_801AA5C8(EffectEntity *entity) {
    if (entity->unk024 == 10) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801AA5FC(EffectEntity *entity) {
    if (entity->unk024 >= 10) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AA684(void) {
}

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801AA68C);

static void func_801AA768(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA77C(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801AA790);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801AA81C);

static void func_801AA874(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 20;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801AA8D8);

static void func_801AA940(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AA968(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA97C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA990(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA9AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_9AE0", func_801AA9B4);
