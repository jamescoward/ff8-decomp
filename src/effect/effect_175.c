/**
 * @file effect_175.c
 * @brief Holy
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D2B44_Node;

extern u8 *D_801D3974;

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A016C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A0678);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A0C7C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A130C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A1B2C);

void func_801A1DC4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A1DF4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A1E28);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A20E4);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A2620);

static void func_801A2844(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A2868);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A2E9C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A314C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A33E0);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A34DC);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A35F4);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A36F4);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A3B88);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A3E98);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A40BC);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A44E4);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A4650);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A4814);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A498C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A4B8C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A4C50);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A4F40);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A508C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A5218);

static s32 func_801A5BC8(D_801D2B44_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801D3974, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A5C20);
