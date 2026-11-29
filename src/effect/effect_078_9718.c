/**
 * @file effect_078_9718.c
 * @brief Mighty Guard
 */
#include "common.h"
#include "effect/effect_078_9718.h"
#include "effect.h"

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9718);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9998);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9AC0);

static void func_801A9B54(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0;
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9BA0);

void func_801A9C08(void) {
}

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9C10);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9CB0);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9CC8);

void func_801A9D24(void) {
}

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9D2C);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9DCC);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9E34);

void func_801A9E7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9E84);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9F24);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9F7C);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801A9FB0);

void func_801AA038(void) {
}

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801AA040);

static void func_801AA11C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA130(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801AA144);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801AA1D4);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801AA22C);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801AA290);

static void func_801AA2F8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AA320(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA334(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA348(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA364(void) {
}

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_9718", func_801AA36C);
