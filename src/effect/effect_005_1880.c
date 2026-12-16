/**
 * @file effect_005_1880.c
 * @brief Phoenix Down
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/entity.h"
#include "effect/effect_005_1880.h"

s32 func_801A2680(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A1880);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A1918);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A19A4);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A1B90);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A1DD0);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A1EC0);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A1FC4);

static void func_801A20F4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A2108(EffectEntity *entity) {
    entity->pos.vy += entity->unk05A;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2164(void) {
}

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A216C);

static void func_801A2214(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A2228);

void func_801A2330(void) {
}

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A2338);

static void func_801A23F8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A240C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2454(void) {
}

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A245C);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A251C);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A255C);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A2598);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A25EC);

void func_801A2678(void) {
}

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A2680);

static void func_801A279C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A27B0(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801C4048, func_801A2680, 0x64, entity);
    entity->pc++;
}

static void func_801A2808(EffectEntity *entity) {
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

static void func_801A2858(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2888(void) {
}

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005_1880", func_801A2890);
