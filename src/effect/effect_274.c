/**
 * @file effect_274.c
 * @brief Duel
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_274.h"
#include "effect/effect_274_32B4.h"

extern s32 D_801D3A34[];

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0, s32 arg1, s32 arg2, s32 arg3);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0, s32 arg1, s32 arg2, s32 arg3) {
    return func_801A86F8(arg0, arg1, arg2, arg3);
}

void func_801A0020(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801D3A34[i] = D_800EF2D0[i].flags;
    }
}
