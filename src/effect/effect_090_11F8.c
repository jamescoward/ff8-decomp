/**
 * @file effect_090_11F8.c
 * @brief Tonberry Summon (Chef's Knife)
 */
#include "common.h"
#include "effect/effect_090_11F8.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "psxsdk/libgte.h"

void func_801911F8(s16 arg0, s16 arg1, SVECTOR *arg2) {
    SVECTOR sv;
    MATRIX mtx;

    sv.vx = 0;
    sv.vy = 0;
    sv.vz = arg1;
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, arg0);
    ApplyMatrixSV(&mtx, &sv, arg2);
}
