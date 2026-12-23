/**
 * @file effect_287_3C54.c
 * @brief Mega Pulse Cannon
 */
#include "common.h"
#include "effect/effect_287_3C54.h"

extern s32 D_801B17E4;

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A3C54);

static void func_801A3CE4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A3D6C);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A3E70);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A3F50);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A406C);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A4100);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A4310);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A4558);

static s32 func_801A4900(void) {

    D_801B17E4 = (D_801B17E4 * 128 - D_801B17E4 - D_801B17E4 - D_801B17E4 + 14) & 0x7FFF;
    return D_801B17E4;
}

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A492C);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A4FC0);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A5094);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A5780);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A5AD4);
