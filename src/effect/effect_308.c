#include "common.h"
#include "battle.h"
#include "effect/effect_308.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801AFE3C_Struct;

extern D_801AFE3C_Struct *D_801AFE3C;

void func_801A0160(void);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A0058);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A0128);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A0160);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A020C);

s32 func_801A0294(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801AFE3C->unk4 && D_801AFE3C->unk2 != 0 && D_801AFE3C->unk1 == 0) || arg0 + 1 < D_801AFE3C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}

s32 func_801A0328(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801AFE3C->unk4 && D_801AFE3C->unk2 != 0 && D_801AFE3C->unk1 == 0) || arg0 + 1 < D_801AFE3C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A0160();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A03BC);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A06A4);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A09E4);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A0D70);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A1154);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A1478);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A181C);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A1BDC);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308", func_801A2024);
