/**
 * @file effect_091_1F10.c
 * @brief Angelo Rush
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_091_1F10.h"

void func_801A2570(EffectEntity *entity);

void func_801A22B4(EffectEntity *entity);

void func_801A226C(EffectEntity *entity);

s32 func_801A263C(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A1F10);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A2140);

void func_801A226C(EffectEntity *entity) {
    if (D_801DF258 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A22B4);

void func_801A2570(EffectEntity *entity) {
}

static s32 func_801A2578(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A226C, func_801A22B4, func_801A2570 };

    handlers[entity->pc](entity);
    if (D_801DF258 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A263C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A28F8);

static void func_801A2950(s32 arg0) {
    func_801A263C(arg0);
}

void func_801A2970(void) {
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A2978);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A2A3C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A2D24);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A3064);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A35E4);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A3C04);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A3F28);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A42CC);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A488C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A4F14);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A5140);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A5298);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A53DC);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A54FC);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A5B60);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A5DC8);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A6014);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A626C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_1F10", func_801A64F4);
