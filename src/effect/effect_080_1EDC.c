/**
 * @file effect_080_1EDC.c
 * @brief Ultimecia Junctioning to Griever
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_080_1EDC.h"

void func_801A253C(EffectEntity *entity);

void func_801A2280(EffectEntity *entity);

void func_801A2238(EffectEntity *entity);

s32 func_801A2608(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A1EDC);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A200C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A210C);

void func_801A2238(EffectEntity *entity) {
    if (D_801DA758 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A2280);

void func_801A253C(EffectEntity *entity) {
}

static s32 func_801A2544(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2238, func_801A2280, func_801A253C };

    handlers[entity->pc](entity);
    if (D_801DA758 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A2608);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A28C4);

static void func_801A291C(s32 arg0) {
    func_801A2608(arg0);
}

void func_801A293C(void) {
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A2944);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A2A08);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A2CF0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A3030);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A367C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A3D68);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A408C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A4430);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A4ABC);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A5210);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A543C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A5AA0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A5D08);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A5F54);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A61AC);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080_1EDC", func_801A6434);
