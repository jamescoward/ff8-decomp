/**
 * @file effect_044.c
 * @brief Junk
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_044.h"
#include "effect/effect_044_131C.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801B06B4_Struct;

extern D_801B06B4_Struct *D_801B06B4;

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A25A0(arg0);
}

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044", func_801A0058);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044", func_801A0128);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044", func_801A0160);

INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044", func_801A020C);

s32 func_801A0294(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B06B4->unk4 && D_801B06B4->unk2 != 0 && D_801B06B4->unk1 == 0) || arg0 + 1 < D_801B06B4->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}

s32 func_801A0328(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B06B4->unk4 && D_801B06B4->unk2 != 0 && D_801B06B4->unk1 == 0) || arg0 + 1 < D_801B06B4->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}
