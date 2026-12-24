/**
 * @file effect_274.c
 * @brief Duel
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_274.h"

extern s32 D_801D3A34[];

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274", func_801A0000);

void func_801A0020(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801D3A34[i] = D_800EF2D0[i].flags;
    }
}
