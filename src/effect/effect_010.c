/**
 * @file effect_010.c
 * @brief Ray-Bomb
 */
#include "common.h"
#include "effect.h"

typedef struct {
    /** 0x00000 */ u8 unk0[2][0x8000];
    /** 0x10000 */ u8 unk10000[1]; // the real length isn't known
} D_801D71E0_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D6834_Node;

extern D_801D71E0_Struct *D_801D71E0;

static s32 func_801A1730(D_801D6834_Node *arg0);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A02D8);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A047C);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A0644);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A0724);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A0D3C);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A0EB0);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A1060);

static s32 func_801A1730(D_801D6834_Node *arg0) {
    if (arg0->unkC == 0) {
        arg0->unkE = 0;
        func_800B2FF8(D_801D71E0->unk10000, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A1794);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A2458);

INCLUDE_ASM("asm/ovl/effect_010/nonmatchings/effect_010", func_801A2600);
