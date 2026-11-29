/**
 * @file effect_033_8D88.c
 * @brief Shell
 */
#include "common.h"
#include "effect/effect_033_8D88.h"
#include "effect.h"

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8D88", func_801A8D88);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8D88", func_801A8DDC);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8D88", func_801A9098);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8D88", func_801A91C0);

static void func_801A9254(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8D88", func_801A92A0);

void func_801A9308(void) {
}

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8D88", func_801A9310);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8D88", func_801A93B0);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8D88", func_801A93C8);

void func_801A9424(void) {
}

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8D88", func_801A942C);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8D88", func_801A94CC);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8D88", func_801A9528);

void func_801A9570(void) {
}

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_8D88", func_801A9578);
