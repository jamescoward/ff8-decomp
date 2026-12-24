/**
 * @file effect_104.c
 * @brief Blizzaga
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_104_3048.h"
#include "effect/effect_104.h"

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

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A07C4);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A07F4);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0A08);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0A38);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0A68);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0A98);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0AC8);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0AF8);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0B28);

INCLUDE_ASM("asm/ovl/effect_104/nonmatchings/effect_104", func_801A0D10);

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
