/**
 * @file effect_096.c
 * @brief Moogle Dance
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_096_9C10.h"
#include "effect/effect_096.h"

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_80190000);

s32 func_8019026C(s16 arg0) {
    s32 changed = 0;

    if (D_801A088C->unk44 == D_801A088C->unk40 && D_801A088C->unk44 == arg0 - 1) {
        D_801A088C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_801902B0);

s32 func_80190334(s16 arg0) {
    return D_801A088C->unk40 >= arg0;
}

s32 func_80190354(s16 arg0) {
    return D_801A088C->unk42 >= arg0;
}

void func_80190374(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801903A8(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_801903E8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_80190448);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_801904A4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_8019050C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_80190570);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_801905D0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_8019062C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_8019069C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_80190708);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_80190778);
