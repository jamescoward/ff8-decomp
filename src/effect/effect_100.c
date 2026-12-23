/**
 * @file effect_100.c
 * @brief ChocoBocle
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_100_B938.h"
#include "effect/effect_100.h"

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100", func_80190000);

s32 func_80190288(s16 arg0) {
    s32 changed = 0;

    if (D_801A44D0->unk44 == D_801A44D0->unk40 && D_801A44D0->unk44 == arg0 - 1) {
        D_801A44D0->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

INCLUDE_ASM("asm/ovl/effect_100/nonmatchings/effect_100", func_801902CC);

s32 func_80190350(s16 arg0) {
    return D_801A44D0->unk40 >= arg0;
}

s32 func_80190370(s16 arg0) {
    return D_801A44D0->unk42 >= arg0;
}
