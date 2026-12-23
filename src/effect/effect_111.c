/**
 * @file effect_111.c
 * @brief Aura
 */
#include "common.h"
#include "effect/effect_111.h"
#include "effect.h"
#include "effect/effect_111_10A4.h"

static void *func_801A0000(EffectAnimSet *arg0) {
    return func_801A17E8(arg0);
}

void func_801A0020(s16 arg0, MATRIX *arg1, s32 arg2) {
    s32 sin = (rsin(arg0) * arg2) >> 12;
    s32 cos = (rcos(arg0) * arg2) >> 12;

    arg1->m[0][0] = cos;
    arg1->m[0][1] = -sin;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = sin;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = ONE;
}
