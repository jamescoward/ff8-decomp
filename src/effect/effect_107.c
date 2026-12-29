/**
 * @file effect_107.c
 * @brief Demi
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_107_3EF8.h"
#include "effect/effect_107.h"

static void *func_801A0000(EffectAnimSet *arg0) {
    return func_801A5144(arg0);
}

void func_801A0020_107(SVECTOR *arg0, SVECTOR *arg1) {
    s32 scale = rcos(arg0->vx);

    arg1->vy = -rsin(arg0->vx);
    arg1->vx = (rsin(arg0->vy) * scale) >> 12;
    arg1->vz = (-rcos(arg0->vy) * scale) >> 12;
}
