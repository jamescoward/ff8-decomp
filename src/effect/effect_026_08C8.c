/**
 * @file effect_026_08C8.c
 * @brief Clash
 */
#include "common.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "effect.h"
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

void func_801A0914(EffectEntity *arg0, s16 arg1, s16 arg2) {
    s16 offset = rand() % arg1;

    arg0->pos.vx += rsin(arg2) * offset / 4096;
    arg0->pos.vz += rcos(arg2) * offset / 4096;
}
