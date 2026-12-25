/**
 * @file effect_026_08C8.c
 * @brief Clash
 */
#include "common.h"
#include "effect/effect_026_08C8.h"

extern s16 D_801C7C54[];

s32 func_801A08C8(s16 arg0) {
    if (arg0 >= 12) {
        arg0 = 11;
    } else if (arg0 < 0) {
        arg0 = 0;
    }
    return D_801C7C54[arg0];
}

INCLUDE_ASM("asm/ovl/effect_026/nonmatchings/effect_026_08C8", func_801A0914);
