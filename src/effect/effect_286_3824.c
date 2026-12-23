/**
 * @file effect_286_3824.c
 * @brief Mini Pulse Cannon
 */
#include "common.h"
#include "effect/effect_286_3824.h"

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A3824);

static void func_801A38B4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A393C);

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A3A2C);

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A3B0C);

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A401C);

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A424C);
