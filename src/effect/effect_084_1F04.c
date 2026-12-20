/**
 * @file effect_084_1F04.c
 * @brief Angel Wing
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_084_1F04.h"

void func_801A2564(EffectEntity *entity);

void func_801A22A8(EffectEntity *entity);

void func_801A2260(EffectEntity *entity);

s32 func_801A2630(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A1F04);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A2034);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A2134);

void func_801A2260(EffectEntity *entity) {
    if (D_801E3A4C == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A22A8);

void func_801A2564(EffectEntity *entity) {
}

static s32 func_801A256C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2260, func_801A22A8, func_801A2564 };

    handlers[entity->pc](entity);
    if (D_801E3A4C == 0) {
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

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A2630);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A28EC);

static void func_801A2944(s32 arg0) {
    func_801A2630(arg0);
}

void func_801A2964(void) {
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A296C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A2A30);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A2D18);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A3058);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A35D8);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A3BF8);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A3F1C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A42C0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A4880);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A4F08);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A5134);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A528C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A53D0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A54EC);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A560C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A5C70);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A5ED8);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A6124);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A637C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A6604);
