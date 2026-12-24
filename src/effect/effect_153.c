/**
 * @file effect_153.c
 * @brief Sticky Web
 */
#include "common.h"
#include "battle/bc_object10.h"

static void func_801A00F4(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A0000);

static void func_801A00F4(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_801A0188(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_801A00F4(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_801A028C(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801A02E0(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A048C);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A05CC);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A06E0);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A07D0);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A091C);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A0BDC);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A10A4);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A11C4);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A195C);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A1C18);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A1DC8);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A1E6C);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A1F8C);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A2620);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A2844);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A2C80);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A3014);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A31AC);

INCLUDE_ASM("asm/ovl/effect_153/nonmatchings/effect_153", func_801A352C);
