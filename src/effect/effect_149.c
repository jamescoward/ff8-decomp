/**
 * @file effect_149.c
 * @brief Ultima
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object14.h"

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

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A3468);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A3498);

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

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A4540);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A4598);
