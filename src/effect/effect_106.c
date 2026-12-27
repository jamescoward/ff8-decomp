/**
 * @file effect_106.c
 * @brief Reflect
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_106.h"
#include "effect/effect_106_152C.h"

// Only this file calls these. Declared static, they would warn as used but never defined while their bodies are INCLUDE_ASM.
void *func_801A0020(func_801A146C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A0700(func_801A146C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A0D24(func_801A146C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A2A80(arg0);
}

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106", func_801A0700);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106", func_801A0D24);

void *func_801A146C(func_801A146C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *words = arg0->unk0; // the match needs this second pointer into the file
    s32 *file = words;

    words += 2;
    arg0->unk20 = words;
    file = (s32 *)((u8 *)file + file[0]);
    arg0->unk24 = file + 3;
    arg3 = func_801A0020(arg0, arg1, arg2, arg3);
    arg0->unk24 += 2;
    arg3 = func_801A0700(arg0, arg1, arg2, arg3);
    return func_801A0D24(arg0, arg1, arg2, arg3);
}
