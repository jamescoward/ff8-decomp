/**
 * @file effect_047.c
 * @brief Curse
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_047_B668.h"
#include "effect/effect_047.h"

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A0000);

s32 func_801A025C(s16 arg0) {
    s32 changed = 0;

    if (D_801AFD8C->unk44 == D_801AFD8C->unk40 && D_801AFD8C->unk44 == arg0 - 1) {
        D_801AFD8C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A02A0);

s32 func_801A0324(s16 arg0) {
    return D_801AFD8C->unk40 >= arg0;
}

s32 func_801A0344(s16 arg0) {
    return D_801AFD8C->unk42 >= arg0;
}

void func_801A0364(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A0398(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A03D8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A0438);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A0494);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A04FC);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A0560);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A05C0);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A061C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A068C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A06F8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A0768);
