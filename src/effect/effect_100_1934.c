/**
 * @file effect_100_1934.c
 * @brief ChocoBocle
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_100_1934.h"

void func_80191D20(EffectEntity *entity);

void func_80191CC4(EffectEntity *entity);

void func_80191C90(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80191934);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80191A64);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80191B64);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80191C90);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80191CC4);

void func_80191D20(EffectEntity *entity) {
}

s32 func_80191D28(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_80191C90, func_80191CC4, func_80191D20 };

    handlers[entity->pc](entity);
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

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80191DC8);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_801920C8);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80192420);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_801927DC);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80192BF4);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80192F30);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_801932EC);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_801936DC);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80193B58);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80193E0C);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_80194400);

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100_1934", func_801949C0);
