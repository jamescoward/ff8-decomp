/**
 * @file effect_016_1EBC.c
 * @brief Recover
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_016_1EBC.h"

void func_801A251C(EffectEntity *entity);

void func_801A2260(EffectEntity *entity);

void func_801A2218(EffectEntity *entity);

void func_801A25E8(EffectEntity *entity);

void func_801A28A4(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A1EBC);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A1FEC);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A20EC);

void func_801A2218(EffectEntity *entity) {
    if (D_801D8444 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A2260);

void func_801A251C(EffectEntity *entity) {
}

static s32 func_801A2524(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2218, func_801A2260, func_801A251C };

    handlers[entity->pc](entity);
    if (D_801D8444 == 0) {
        entity->unk038.vz++;
    }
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

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A25E8);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A28A4);

static void func_801A28FC(EffectEntity *entity) {
    func_801A25E8(entity);
}

static void func_801A291C(EffectEntity *entity) {
}

static s32 func_801A2924(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A28A4, func_801A28FC, func_801A291C };

    handlers[entity->pc](entity);
    if (D_801D8444 == 0) {
        entity->unk038.vz++;
    }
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

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A29E8);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A2CD0);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A3010);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A3590);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A3BB0);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A3ED4);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A4278);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A4838);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A4EC0);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A50EC);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A520C);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A5870);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A5AD8);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A5D24);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A5F7C);

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A6204);
