/**
 * @file effect_338_2FF8.c
 * @brief Friendship (MoombaMoomba)
 */
#include "common.h"
#include "effect/effect_338_2FF8.h"

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
} D_801B0240_Struct;

extern D_801B0240_Struct *D_801B0240;

void func_801A333C(void);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A2FF8);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3074);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A30A4);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3104);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A31FC);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3234);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3304);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A333C);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A33E8);

static s32 func_801A3470(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B0240->unk4 && D_801B0240->unk2 != 0 && D_801B0240->unk1 == 0) || arg0 + 1 < D_801B0240->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A333C();
    }
    return ready;
}

static s32 func_801A3504(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B0240->unk4 && D_801B0240->unk2 != 0 && D_801B0240->unk1 == 0) || arg0 + 1 < D_801B0240->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A333C();
    }
    return ready;
}

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3598);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A368C);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3780);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A37B0);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3C28);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3E00);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3E80);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3F30);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A40DC);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A4188);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A4344);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A43D4);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A4480);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A45CC);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A4D6C);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A4F90);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A5294);
