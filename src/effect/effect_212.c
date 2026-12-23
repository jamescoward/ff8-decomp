/**
 * @file effect_212.c
 * @brief Burning Rave (Zell's Finisher)
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_212_48E4.h"

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A80F4(arg0);
}

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212", func_801A05A0);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212", func_801A07B8);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212", func_801A0900);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212", func_801A0C30);

INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212", func_801A0CBC);
