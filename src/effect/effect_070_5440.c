/**
 * @file effect_070_5440.c
 * @brief Shockwave Pulsar
 */
#include "common.h"
#include "effect/effect_070_5440.h"

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
} D_801B8CDC_Struct;

extern D_801B8CDC_Struct *D_801B8CDC;

void func_801A5580(void);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5440);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5478);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5548);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5580);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A562C);

static s32 func_801A56B4(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B8CDC->unk4 && D_801B8CDC->unk2 != 0 && D_801B8CDC->unk1 == 0) || arg0 + 1 < D_801B8CDC->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A5580();
    }
    return ready;
}

static s32 func_801A5748(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B8CDC->unk4 && D_801B8CDC->unk2 != 0 && D_801B8CDC->unk1 == 0) || arg0 + 1 < D_801B8CDC->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A5580();
    }
    return ready;
}

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A57DC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5814);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5850);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A58A8);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5964);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5A34);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5A6C);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5EE4);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A60BC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A613C);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A61BC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A61F4);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A62D0);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6394);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A64FC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A657C);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A65DC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6800);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A69F8);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6A68);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6D08);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6F64);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A705C);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A7DB8);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A82A8);
