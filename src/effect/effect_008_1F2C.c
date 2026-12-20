/**
 * @file effect_008_1F2C.c
 * @brief Doom
 */
#include "common.h"
#include "battle.h"
#include "effect/lib/entity.h"
#include "effect/effect_008_1F2C.h"

void func_801A258C(EffectEntity *entity);

void func_801A22D0(EffectEntity *entity);

void func_801A2288(EffectEntity *entity);

s32 func_801A2658(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A1F2C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A205C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A215C);

void func_801A2288(EffectEntity *entity) {
    if (D_801E26FC == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A22D0);

void func_801A258C(EffectEntity *entity) {
}

s32 func_801A2594(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2288, func_801A22D0, func_801A258C };

    handlers[entity->pc](entity);
    if (D_801E26FC == 0) {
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

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A2658);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A2914);

static void func_801A296C(s32 arg0) {
    func_801A2658(arg0);
}

void func_801A298C(void) {
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A2994);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A2A58);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A2D40);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A3080);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A36CC);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A3DB8);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A40DC);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A4480);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A4B0C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A5260);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A548C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A55AC);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A5C10);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A5E78);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A60C4);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A631C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008_1F2C", func_801A65A4);
