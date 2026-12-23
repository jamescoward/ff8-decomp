/**
 * @file effect_088.c
 * @brief Invincible Moon
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_088_DBAC.h"
#include "effect/effect_088.h"

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A0000);

s32 func_801A028C(s16 arg0) {
    s32 changed = 0;

    if (D_801B614C->unk44 == D_801B614C->unk40 && D_801B614C->unk44 == arg0 - 1) {
        D_801B614C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A02D0);

s32 func_801A0354(s16 arg0) {
    return D_801B614C->unk40 >= arg0;
}

s32 func_801A0374(s16 arg0) {
    return D_801B614C->unk42 >= arg0;
}

void func_801A0394(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A03C8(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A0408);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A0468);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A04C4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A052C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A0590);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A05F0);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A064C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A06BC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A0728);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A0798);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A0804);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A0954);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A0A00);

void func_801A0A20(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A0A28);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A0B24);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", effectMatrixIdentity);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", func_801A0C58);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", effectMatrixRotX);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088", effectMatrixRotY);
