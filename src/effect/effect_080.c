/**
 * @file effect_080.c
 * @brief Ultimecia Junctioning to Griever
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_080_B658.h"
#include "effect/effect_080.h"

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A027C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A0308);

s32 func_801A0350(s16 arg0) {
    s32 changed = 0;

    if (D_801B3164->unk44 == D_801B3164->unk40 && D_801B3164->unk44 == arg0 - 1) {
        D_801B3164->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A0394);

s32 func_801A0418(s16 arg0) {
    return D_801B3164->unk40 >= arg0;
}

s32 func_801A0438(s16 arg0) {
    return D_801B3164->unk42 >= arg0;
}

void func_801A0458(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A048C(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A04CC);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A052C);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A0588);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A05F0);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A0654);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A06B4);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A0710);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A0780);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A07EC);

INCLUDE_ASM("asm/ovl/effect_080/nonmatchings/effect_080", func_801A085C);
