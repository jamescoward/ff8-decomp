/**
 * @file effect_209.c
 * @brief "Sorceress" Spawn
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "psxsdk/libcd.h"

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A0138);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A0420);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A0760);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A0AFC);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A0EFC);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A1224);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A15CC);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A19A8);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A1E10);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A254C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A2B50);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A31E0);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A3A00);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A3C98);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A47E4);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A4A90);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A4CE4);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A4D14);

static void func_801A4D48(CVECTOR arg0) {
    s32 i;

    D_800E3E80 = arg0;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].unk02C.cv = arg0;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A4DB4);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A5068);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A51CC);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A53C4);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A5658);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A567C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A582C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A58A8);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A59D0);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A5E1C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A5FC4);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A61D4);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A63E4);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A659C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A6788);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A692C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A709C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A78F8);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A7950);
