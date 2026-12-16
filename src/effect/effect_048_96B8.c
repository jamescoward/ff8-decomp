/**
 * @file effect_048_96B8.c
 * @brief Magma Breath
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_048_96B8.h"

s32 func_801A9DE8(EffectEntity *entity);

s32 func_801AA1C8(EffectEntity *entity);

s32 func_801A9960(EffectEntity *entity);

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

static void func_801A9EE4(EffectEntity *entity) {
    if (func_801A9960(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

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

static void func_801AA104(EffectEntity *entity) {
    if (entity->unk024 == 28) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801AA138(EffectEntity *entity) {
    if (entity->unk024 >= 55) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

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

static void func_801AA390(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E0890, func_801AA1C8, 0x58, entity);
    entity->pc++;
}

static void func_801AA3E8(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 27;
            entity->pc++;
        }
    }
}

static void func_801AA44C(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801DFE00, func_801A9DE8, 0x40, entity);
        entity->pc++;
    }
}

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
