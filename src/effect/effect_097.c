/**
 * @file effect_097.c
 * @brief ChocoFire
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_097_97A0.h"
#include "effect/effect_097.h"
#include "effect.h"
#include "effect/effect_097_A944.h"

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097", func_80190000);

s32 func_80190250(s16 arg0) {
    s32 changed = 0;

    if (D_801A053C->unk44 == D_801A053C->unk40 && D_801A053C->unk44 == arg0 - 1) {
        D_801A053C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_80190294(EffectEntity *entity) {
    D_801A053C->unk46++;
    if (D_801A053C->unk40 != D_801A053C->unk42) {
        D_801A053C->unk40 = D_801A053C->unk42;
        D_801A053C->unk46 = 0;
        func_8019FB7C(entity);
    }
    if (D_801A053C->unk42 != D_801A053C->unk44) {
        D_801A053C->unk42 = D_801A053C->unk44;
        func_8019FB74(entity);
    }
}

s32 func_80190318(s16 arg0) {
    return D_801A053C->unk40 >= arg0;
}

s32 func_80190338(s16 arg0) {
    return D_801A053C->unk42 >= arg0;
}
