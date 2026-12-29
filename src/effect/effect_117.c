/**
 * @file effect_117.c
 * @brief Break
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_117.h"
#include "effect/effect_117_314C.h"

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8[1]; // variable length
} func_801A11B4_block;

void *func_801A0274(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A0A88(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801A0000(EffectAnimSet *arg0) {
    return func_801A3B20(arg0);
}

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A013C);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A0274);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A08C8);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A0A88);

void *func_801A11B4(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A11B4_block *block = (func_801A11B4_block *)((u8 *)arg0->dispatch + *arg0->dispatch);

    arg0->unk20 = block->unk8;
    arg3 = func_801A0274(arg0, arg1, arg2, arg3);
    arg0->unk20 += 3;
    return func_801A0A88(arg0, arg1, arg2, arg3);
}

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A1230);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A17C4);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A19C8);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A1B20);
