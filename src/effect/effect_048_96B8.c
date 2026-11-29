/**
 * @file effect_048_96B8.c
 * @brief Magma Breath
 */
#include "common.h"
#include "effect.h"

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A96B8);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9960);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9B7C);

static void func_801A9C10(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9C5C);

void func_801A9CC4(void) {
}

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9CCC);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9D6C);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9D84);

void func_801A9DE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9DE8);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9E88);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9EE4);

void func_801A9F2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9F34);

static void func_801A9FD4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A9FF0(void) {
}

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801A9FF8);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801AA090);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801AA104);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801AA138);

void func_801AA1C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801AA1C8);

static void func_801AA2D8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA2EC(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801AA300);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801AA390);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801AA3E8);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801AA44C);

static void func_801AA4B4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AA4DC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA4F0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AA504(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA520(void) {
}

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_96B8", func_801AA528);
