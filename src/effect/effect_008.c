/**
 * @file effect_008.c
 * @brief Doom
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_008_B7C8.h"
#include "effect/effect_008.h"

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008", func_801A0000);

s32 func_801A0298(s16 arg0) {
    s32 changed = 0;

    if (D_801B376C->unk44 == D_801B376C->unk40 && D_801B376C->unk44 == arg0 - 1) {
        D_801B376C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008", func_801A02DC);

s32 func_801A0360(s16 arg0) {
    return D_801B376C->unk40 >= arg0;
}

s32 func_801A0380(s16 arg0) {
    return D_801B376C->unk42 >= arg0;
}

void func_801A03A0(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A03D4(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008", func_801A0414);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008", func_801A0474);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008", func_801A04D0);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008", func_801A0538);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008", func_801A059C);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008", func_801A05FC);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008", func_801A0658);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008", func_801A06C8);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008", func_801A0734);

INCLUDE_ASM("asm/ovl/effect_008/nonmatchings/effect_008", func_801A07A4);
