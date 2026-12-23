/**
 * @file effect_287.c
 * @brief Mega Pulse Cannon
 */
#include "common.h"
#include "effect.h"
#include "battle.h"
#include "effect/effect_287.h"
#include "effect/effect_287_3C54.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801B192C_Struct;

extern D_801B192C_Struct *D_801B192C;

void func_801A0160(void);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A5AD4(arg0);
}

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A0058);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A0128);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A0160);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A020C);

s32 func_801A0294(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B192C->unk4 && D_801B192C->unk2 != 0 && D_801B192C->unk1 == 0) || arg0 + 1 < D_801B192C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}

s32 func_801A0328(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B192C->unk4 && D_801B192C->unk2 != 0 && D_801B192C->unk1 == 0) || arg0 + 1 < D_801B192C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A03BC);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A06AC);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A09F4);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A0F7C);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A15A4);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A18D0);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A1C7C);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A2244);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287", func_801A28D4);
