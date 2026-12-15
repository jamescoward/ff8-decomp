/**
 * @file effect_167.c
 * @brief Zantetsuken
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object10.h"

s32 func_801A2EC4(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A010C);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A01A0);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A02A4);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A02F8);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A04A4);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A0730);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A083C);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A0A80);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A12E4);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A158C);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A1720);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A1750);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A1784);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A17EC);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A1854);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A18BC);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A1924);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A218C);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A24B8);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A2BF8);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A2D64);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A2EC4);

void func_801A3020(BattleEffectSlot *arg0, SVECTOR *arg1) {
    SVECTOR top;

    func_801A2EC4(arg0, 0xF0, 0, &top);
    func_801A2EC4(arg0, 0xF1, 0, arg1);
    arg1->vx = (arg1->vx + top.vx) / 2;
    arg1->vy = (arg1->vy + top.vy) / 2;
    arg1->vz = (arg1->vz + top.vz) / 2;
    arg1->pad = arg0->unk024;
}

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A30E0);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A3508);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A3AA0);
