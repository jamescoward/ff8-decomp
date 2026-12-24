/**
 * @file effect_215.c
 * @brief My Final Heaven (Zell's Finisher)
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_215.h"

extern s32 D_801C1550[];

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A0000);

void func_801A0020(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801C1550[i] = D_800EF2D0[i].flags;
    }
}

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A0058);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A0098);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A00F8);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A021C);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A0508);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A084C);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A0DCC);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A13F0);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A1718);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A1AC0);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A2080);

INCLUDE_ASM("asm/ovl/effect_215/nonmatchings/effect_215", func_801A270C);
