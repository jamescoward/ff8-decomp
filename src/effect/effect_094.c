/**
 * @file effect_094.c
 * @brief Angelo Reverse
 */
#include "common.h"
#include "effect/effect_094_B47C.h"
#include "effect/effect_094.h"

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A0000);

s32 func_801A027C(s16 arg0) {
    s32 changed = 0;

    if (D_801AF9BC->unk44 == D_801AF9BC->unk40 && D_801AF9BC->unk44 == arg0 - 1) {
        D_801AF9BC->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A02C0);

s32 func_801A0344(s16 arg0) {
    return D_801AF9BC->unk40 >= arg0;
}

s32 func_801A0364(s16 arg0) {
    return D_801AF9BC->unk42 >= arg0;
}

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A0384);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A03B8);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A03F8);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A0458);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A04B4);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A051C);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A0580);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A05E0);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A063C);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A06AC);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A0718);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A0788);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A07F4);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A0944);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A09F0);

void func_801A0A10(void) {
}

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A0A18);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", func_801A0B14);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", effectMatrixIdentity);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", effectMatrixRotX);

INCLUDE_ASM("asm/ovl/effect_094/nonmatchings/effect_094", effectMatrixRotY);
