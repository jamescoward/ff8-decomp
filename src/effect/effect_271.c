/**
 * @file effect_271.c
 * @brief LV Up
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_271_3DF4.h"

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A43F8(arg0);
}

INCLUDE_ASM("asm/ovl/effect_271/nonmatchings/effect_271", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_271/nonmatchings/effect_271", func_801A04F8);

INCLUDE_ASM("asm/ovl/effect_271/nonmatchings/effect_271", func_801A0A38);
