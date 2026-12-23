/**
 * @file effect_260_53B8.c
 * @brief Shockwave Pulsar (Quistis)
 */
#include "common.h"
#include "effect/effect_260_53B8.h"

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
} D_801BA920_Struct;

extern D_801BA920_Struct *D_801BA920;

void func_801A54F8(void);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A53B8);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A53F0);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A54C0);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A54F8);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A55A4);

static s32 func_801A562C(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801BA920->unk4 && D_801BA920->unk2 != 0 && D_801BA920->unk1 == 0) || arg0 + 1 < D_801BA920->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A54F8();
    }
    return ready;
}

static s32 func_801A56C0(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801BA920->unk4 && D_801BA920->unk2 != 0 && D_801BA920->unk1 == 0) || arg0 + 1 < D_801BA920->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A54F8();
    }
    return ready;
}

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5754);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A578C);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A57C8);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5820);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5870);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A589C);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5958);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5A28);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5A60);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5ED8);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A60B0);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6130);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A61B0);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A61E8);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A62AC);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6414);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6494);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A64F4);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6724);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A691C);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6988);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6C28);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6F8C);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A7084);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A7E0C);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A8468);
