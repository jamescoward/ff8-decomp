/**
 * @file effect_189.c
 * @brief Wall
 */
#include "common.h"
#include "battle/bc_object10.h"

static void func_801A0114(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A0000);

static void func_801A0114(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_801A01A8(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_801A0114(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_801A02AC(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801A0300(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    s32 dx; // dx and dy also hold the u and v differences, which the match needs
    s32 dy;
    s32 dz;
    s32 value; // the divisor, then arg0's u and v: the match needs one variable for all of them
    s32 t;

    dx = arg1->vx - arg0->vx;
    dy = arg1->vy - arg0->vy;
    dz = arg1->vz - arg0->vz;
    value = (arg2->vx * dx + arg2->vy * dy + arg2->vz * dz) >> 12;
    if (value == 0) {
        value = 1;
    }
    t = -(arg2->vx * arg0->vx + arg2->vy * arg0->vy + arg2->vz * arg0->vz + (arg2->pad << 12)) / value;
    arg3->vx = arg0->vx + (t * dx >> 12);
    arg3->vy = arg0->vy + (t * dy >> 12);
    arg3->vz = arg0->vz + (t * dz >> 12);

    // The pads of arg0, arg1 and arg3 hold u in the low byte and v in the high byte.
    value = arg0->pad & 0xFF;
    dx = (arg1->pad & 0xFF) - value;
    arg3->pad = value + (t * dx >> 12);
    value = arg0->pad & 0xFF00;
    dy = (arg1->pad & 0xFF00) - value;
    arg3->pad |= (value + (t * dy >> 12)) & 0xFF00;
}

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A04AC);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A05EC);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A0700);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A07F0);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A093C);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A0BFC);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A10C4);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A11E4);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A197C);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A1C38);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A1DE8);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A1E8C);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A2174);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A24B4);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A2850);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A2C50);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A2F78);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A3320);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A36FC);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A3B64);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A3D94);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A4348);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A4618);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A47CC);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A4BBC);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A512C);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A5530);

INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A5588);
