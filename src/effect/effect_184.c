/**
 * @file effect_184.c
 * @brief Ultra Waves (Quistis)
 */
#include "common.h"
#include "battle/bc_object10.h"
#include "battle/bc_object14.h"

extern u8 *D_801C1B9C;

extern func_800B2A84_List D_801A9B8C;

extern func_800B2A84_List D_801A8D6C;

#define FUNC_801A1F7C_COUNT 35

extern u32 D_801A8B50[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} D_801A9B8C_Node;

void func_801A1DE0(u8 arg0, u32 arg1);

void func_801A1BC0(s32 arg0, s32 arg1);

void func_801A1580(void);

void func_801A154C(void);

void func_801A151C(void);

#define D_801A9B9C_SIZE 0xC000

extern u8 D_801A9B9C[2][D_801A9B9C_SIZE];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801A8D6C_Node;

static s32 func_801A2840(D_801A8D6C_Node *arg0);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A0488);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A0878);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A0D88);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1398);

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

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1580);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1834);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1998);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1BC0);

static void func_801A1DBC(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A1DE0);

static s32 func_801A1F7C(D_801A9B8C_Node *arg0) {
    if (arg0->unkC < FUNC_801A1F7C_COUNT) {
        func_801A1580();
        func_801A1BC0(arg0->unkC, FUNC_801A1F7C_COUNT);
        func_801A1DE0(D_800E3F78, D_801A8B50[arg0->unkC]);
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_801A154C();
    }
    if (arg0->unkC == FUNC_801A1F7C_COUNT) {
        func_801A151C();
    }
    arg0->unkC++;
    return arg0->unkC > FUNC_801A1F7C_COUNT ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A2054);

INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A2518);

static s32 func_801A2840(D_801A8D6C_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A9B9C[0], (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

static s32 func_801A2898(D_801A8D6C_Node *arg0) {
    D_801A8D6C_Node *task;
    s32 count;

    D_801C1B9C = (arg0->unkC & 1) ? D_801A9B9C[1] : D_801A9B9C[0];
    count = func_800B2B68(&D_801A9B8C);
    if (count == 0) {
        task = func_800B2A84(&D_801A8D6C, func_801A2840);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return count == 0 ? 2 : 0;
}
