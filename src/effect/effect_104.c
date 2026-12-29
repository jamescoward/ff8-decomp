/**
 * @file effect_104.c
 * @brief Blizzaga
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_104_3048.h"
#include "effect/effect_104.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x24];
} func_801A07C4_entry;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A07C4_entry unk4[1];
} func_801A07C4_block;

typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A07C4_block *unkC;
} func_801A07C4_arg0;

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A5A48(arg0);
}

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0050);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0080);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A00D0);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0100);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0130);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0160);

static void *func_801A07C4(func_801A07C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {

    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A07C4_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A07F4);

static u8 *func_801A0A08(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 3 + 1);
    return arg2;
}

static u8 *func_801A0A38(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 3 + 1);
    return arg2;
}

static u8 *func_801A0A68(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 5 + 1);
    return arg2;
}

static u8 *func_801A0A98(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 6 + 1);
    return arg2;
}

static u8 *func_801A0AC8(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 5 + 1);
    return arg2;
}

static u8 *func_801A0AF8(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 6 + 1);
    return arg2;
}

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0B28);

static u8 *func_801A0D10(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2, void *arg3) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 9 + 1);
    return arg2;
}

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0D40);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0F04);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A1020);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A1650);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A1BF0);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A2288);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A2324);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A2A34);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A2C38);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A2E1C);

void func_801A2FF8(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i = arg2 - 1;

    if (arg2 != 0) {
        do {
            *arg0++ = *arg1++;
            i--;
        } while (i != -1);
    }
}
