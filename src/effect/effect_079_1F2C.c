/**
 * @file effect_079_1F2C.c
 * @brief Griever Death
 */
#include "common.h"
#include "effect/effect_079_1F2C.h"
#include "battle.h"
#include "effect/lib/entity.h"

void func_801A258C(EffectEntity *entity);

void func_801A22D0(EffectEntity *entity);

void func_801A2288(EffectEntity *entity);

s32 func_801A2658(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A1F2C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A205C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A215C);

void func_801A2288(EffectEntity *entity) {
    if (D_801DE14C == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A22D0);

void func_801A258C(EffectEntity *entity) {
}

static s32 func_801A2594(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2288, func_801A22D0, func_801A258C };

    handlers[entity->pc](entity);
    if (D_801DE14C == 0) {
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

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A2658);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A2914);

static void func_801A296C(s32 arg0) {
    func_801A2658(arg0);
}

void func_801A298C(void) {
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A2994);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A2A58);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A2D40);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A3080);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A3600);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A3C20);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A3F44);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A42E8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A48A8);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A4F30);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A515C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A527C);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A58E0);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A5B48);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A5D94);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A5FEC);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_1F2C", func_801A6274);
