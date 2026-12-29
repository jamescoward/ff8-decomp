/**
 * @file effect_098.c
 * @brief ChocoFlare
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_098_9784.h"
#include "effect/effect_098.h"
#include "effect.h"
#include "effect/effect_098_A928.h"

INCLUDE_ASM("asm/ovl/effect_098/nonmatchings/effect_098", func_80190000);

s32 func_80190250(s16 arg0) {
    s32 changed = 0;

    if (D_801A0A44->unk44 == D_801A0A44->unk40 && D_801A0A44->unk44 == arg0 - 1) {
        D_801A0A44->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_80190294(EffectEntity *entity) {
    D_801A0A44->unk46++;
    if (D_801A0A44->unk40 != D_801A0A44->unk42) {
        D_801A0A44->unk40 = D_801A0A44->unk42;
        D_801A0A44->unk46 = 0;
        func_801A00A8(entity);
    }
    if (D_801A0A44->unk42 != D_801A0A44->unk44) {
        D_801A0A44->unk42 = D_801A0A44->unk44;
        func_801A00A0(entity);
    }
}

s32 func_80190318(s16 arg0) {
    return D_801A0A44->unk40 >= arg0;
}

s32 func_80190338(s16 arg0) {
    return D_801A0A44->unk42 >= arg0;
}
