#include "common.h"
#include "effect.h"
#include "effect/effect_316_1FDC.h"

extern s32 D_801A347C;

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A2D80(arg0);
}

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A09F0);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A0BA0);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A0D40);

static s32 func_801A0E70(void) {

    D_801A347C = (D_801A347C * 128 - D_801A347C - D_801A347C - D_801A347C + 14) & 0x7FFF;
    return D_801A347C;
}

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A0E9C);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A0F94);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A1B34);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A1CE4);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316", func_801A1E74);
