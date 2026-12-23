/**
 * @file effect_005_1880.c
 * @brief Phoenix Down
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/entity.h"
#include "effect/effect_005_1880.h"
#include "effect/lib/common.h"
#include "effect/lib/sprite.h"

void func_801A2164(EffectEntity *entity);

static void func_801A2108(EffectEntity *entity);

static void func_801A20F4(EffectEntity *entity);

s32 func_801A2680(EffectEntity *entity);

void func_801A1880(EffectEntity *arg0, s16 arg1) {
    s16 count;
    BattleSpritePrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    func_800C96E4(&arg0->pos, arg1, arg0->unk054);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk04C;
    count = arg0->unk050;
    prim->flags = 0;
    prim->frame = count;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}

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

void func_801A2164(EffectEntity *entity) {
}

static s32 func_801A216C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A20F4, func_801A2108, func_801A2164 };

    handlers[entity->pc](entity);
    effectDrawSprite(entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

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
