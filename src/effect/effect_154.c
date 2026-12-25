/**
 * @file effect_154.c
 * @brief Ultra Waves
 */
#include "common.h"
#include "battle/bc_object10.h"

extern u8 D_801A7FE4[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801A7FD4_Node;

static s32 func_801A27D0(D_801A7FD4_Node *arg0);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A0488);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A0878);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A0D88);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1398);

void func_801A151C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A154C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1580);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1834);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1998);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1BC0);

static void func_801A1DBC(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1DE0);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1F7C);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A2054);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A2514);

static s32 func_801A27D0(D_801A7FD4_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A7FE4, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A2828);
