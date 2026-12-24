/**
 * @file effect_149.c
 * @brief Ultima
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object14.h"

extern s32 D_801DD608;

extern func_800B2A84_List D_801DD5F4;

extern func_800B2A84_List D_801DC7D4;

extern u8 *D_801DD604;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801DC7D4_Node;

static s32 func_801A4540(D_801DC7D4_Node *arg0);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A0130);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A015C);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A0188);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A075C);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A0788);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A0DC4);

static void func_801A1010(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A1034);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A1470);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A1A38);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A1F84);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A2504);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A26B4);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A28EC);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A2BAC);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A301C);

void func_801A3468(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A3498(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A34CC);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A3748);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A39DC);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A3AD0);

static void func_801A3BE0(SubEntry *arg0, s32 arg1, SVECTOR *arg2) {
    SVECTOR sum;
    SVECTOR pos;
    s32 i;

    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < arg1; i++) {
        func_800C6DEC(&D_800EF2D0[arg0[i].half[0].unk0], &pos);
        sum.vx += pos.vx;
        sum.vy += pos.vy;
        sum.vz += pos.vz;
    }
    sum.vx /= arg1;
    sum.vy /= arg1;
    sum.vz /= arg1;
    *arg2 = sum;
}

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A3D74);

static s32 func_801A4540(D_801DC7D4_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801DD604, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A4598(D_801DC7D4_Node *arg0) {
    D_801DC7D4_Node *task;
    s32 count;

    D_801DD608 = (s32)((arg0->unkC & 1) ? D_801DD604 + 0xC000 : D_801DD604);
    count = func_800B2B68(&D_801DD5F4);
    if (count == 0) {
        task = func_800B2A84(&D_801DC7D4, func_801A4540);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
