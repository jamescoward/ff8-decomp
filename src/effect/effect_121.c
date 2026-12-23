/**
 * @file effect_121.c
 * @brief Blind
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_121.h"
#include "effect/effect_121_1A28.h"

/**
 * The list holds eight blocks, each a count followed by that many records.
 * These are the record sizes, in words, of the blocks that get skipped.
 */
#define FUNC_801A0708_REC0_WORDS 3
#define FUNC_801A0708_REC1_WORDS 3
#define FUNC_801A0708_REC2_WORDS 5
#define FUNC_801A0708_REC4_WORDS 5
#define FUNC_801A0708_REC5_WORDS 6
#define FUNC_801A0708_REC6_WORDS 7

s32 func_801A0020(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_801A0360(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);

static void *func_801A0000(EffectAnimSet *arg0) {
    return func_801A1DE8(arg0);
}

INCLUDE_ASM("asm/ovl/effect_121/nonmatchings/effect_121", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_121/nonmatchings/effect_121", func_801A0360);

s32 func_801A0708(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    arg0->unk20 = (s32 *)((u8 *)arg0->dispatch + *arg0->dispatch);
    if (*arg0->unk20 == 0) {
        arg0->unk20++;
    } else {
        arg0->unk20 += *arg0->unk20 * FUNC_801A0708_REC0_WORDS + 1;
    }
    if (*arg0->unk20 == 0) {
        arg0->unk20++;
    } else {
        arg0->unk20 += *arg0->unk20 * FUNC_801A0708_REC1_WORDS + 1;
    }
    if (*arg0->unk20 == 0) {
        arg0->unk20++;
    } else {
        arg0->unk20 += *arg0->unk20 * FUNC_801A0708_REC2_WORDS + 1;
    }
    arg3 = func_801A0020(arg0, arg1, arg2, arg3);
    if (*arg0->unk20 == 0) {
        arg0->unk20++;
    } else {
        arg0->unk20 += *arg0->unk20 * FUNC_801A0708_REC4_WORDS + 1;
    }
    if (*arg0->unk20 == 0) {
        arg0->unk20++;
    } else {
        arg0->unk20 += *arg0->unk20 * FUNC_801A0708_REC5_WORDS + 1;
    }
    if (*arg0->unk20 == 0) {
        arg0->unk20++;
    } else {
        arg0->unk20 += *arg0->unk20 * FUNC_801A0708_REC6_WORDS + 1;
    }
    return func_801A0360(arg0, arg1, arg2, arg3);
}
