/**
 * @file effect_209.c
 * @brief "Sorceress" Spawn
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "psxsdk/libcd.h"
#include "effect.h"
#include "battle/bc_object9.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801AD90C_Node;

extern u8 *D_801AE73C;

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

static void func_801A5658(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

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

static s32 func_801A78F8(D_801AD90C_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801AE73C, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A7950);
