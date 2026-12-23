/**
 * @file effect_099.c
 * @brief ChocoMeteor
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_099_A720.h"
#include "effect/effect_099.h"

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099", func_80190000);

s32 func_80190288(s16 arg0) {
    s32 changed = 0;

    if (D_801A3774->unk44 == D_801A3774->unk40 && D_801A3774->unk44 == arg0 - 1) {
        D_801A3774->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099", func_801902CC);

s32 func_80190350(s16 arg0) {
    return D_801A3774->unk40 >= arg0;
}

s32 func_80190370(s16 arg0) {
    return D_801A3774->unk42 >= arg0;
}

void func_80190390(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801903C4(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099", func_80190404);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099", func_80190464);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099", func_801904C0);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099", func_80190528);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099", func_8019058C);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099", func_801905EC);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099", func_80190648);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099", func_801906B8);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099", func_80190724);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099", func_80190794);
