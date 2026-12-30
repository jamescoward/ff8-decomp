/**
 * @file effect_004_08F0.c
 * @brief Double
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/libgte.h"
#include "effect/effect_004_08F0.h"

void func_801A08F0(EffectEntity *entity, s16 arg1, s16 arg2) {
    entity->pos.vx += rsin(arg2) * arg1 / ONE;
    entity->pos.vz += rcos(arg2) * arg1 / ONE;
}
