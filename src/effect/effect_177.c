/**
 * @file effect_177.c
 * @brief 1,000 Needles
 */
#include "common.h"
#include "battle.h"
#include "effect.h"

extern u8 *D_801C2288;

extern u8 D_801A2288[2][0x10000];

extern func_800B2A84_List D_801A2278;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} func_801A0FA8_arg0;

INCLUDE_ASM("asm/ovl/effect_177/nonmatchings/effect_177", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_177/nonmatchings/effect_177", func_801A0114);

INCLUDE_ASM("asm/ovl/effect_177/nonmatchings/effect_177", func_801A0318);

INCLUDE_ASM("asm/ovl/effect_177/nonmatchings/effect_177", func_801A03D4);

INCLUDE_ASM("asm/ovl/effect_177/nonmatchings/effect_177", func_801A0E70);

static s32 func_801A0FA8(func_801A0FA8_arg0 *arg0) {
    s32 done;

    D_801C2288 = (arg0->unkC & 1) ? D_801A2288[1] : D_801A2288[0];
    done = func_800B2B68(&D_801A2278) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
