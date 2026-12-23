/**
 * @file effect_083.c
 * @brief Absorbed into time...
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_083_B25C.h"
#include "effect/effect_083.h"

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A0000);

s32 func_801A0260(s16 arg0) {
    s32 changed = 0;

    if (D_801AF7C8->unk44 == D_801AF7C8->unk40 && D_801AF7C8->unk44 == arg0 - 1) {
        D_801AF7C8->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A02A4);

s32 func_801A0328(s16 arg0) {
    return D_801AF7C8->unk40 >= arg0;
}

s32 func_801A0348(s16 arg0) {
    return D_801AF7C8->unk42 >= arg0;
}

void func_801A0368(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A039C(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A03DC);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A043C);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A0498);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A0564);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A05C4);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A0620);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A0690);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A06FC);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083", func_801A076C);
