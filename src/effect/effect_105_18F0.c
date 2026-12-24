/**
 * @file effect_105_18F0.c
 * @brief Thundaga
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_105_18F0.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_801A2E5C_arg1;

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A18F0);

static void func_801A1C84(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = ONE;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = -sin;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = sin;
    arg1->m[2][2] = cos;
}

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A1CF8);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A20D8);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2294);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2698);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A29EC);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2ACC);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2BAC);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2CB4);

void func_801A2E5C(s32 *arg0, func_801A2E5C_arg1 *arg1) {
    SVECTOR *vertex;
    s32 count;
    s16 x;
    s16 y;
    s16 z;
    s32 total;

    arg0++;
    total = *arg0++;
    vertex = (SVECTOR *)arg0;
    count = total - 1; // the match needs the count to go down
    arg1->unk0 = arg1->unk6 = vertex->vx;
    arg1->unk2 = arg1->unk8 = vertex->vy;
    arg1->unk4 = arg1->unkA = vertex->vz;
    do {
        vertex++;
        x = vertex->vx;
        if (arg1->unk0 > x) {
            arg1->unk0 = x;
        } else if (arg1->unk6 < x) {
            arg1->unk6 = x;
        }
        y = vertex->vy;
        if (arg1->unk2 > y) {
            arg1->unk2 = y;
        } else if (arg1->unk8 < y) {
            arg1->unk8 = y;
        }
        z = vertex->vz;
        if (arg1->unk4 > z) {
            arg1->unk4 = z;
        } else if (arg1->unkA < z) {
            arg1->unkA = z;
        }
        count--;
    } while (count != 0);
}

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A2F54);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A30F8);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A32A4);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A33B8);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A346C);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A34FC);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A3B94);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A3BF4);

INCLUDE_ASM("asm/ovl/effect_105/nonmatchings/effect_105_18F0", func_801A3F94);
