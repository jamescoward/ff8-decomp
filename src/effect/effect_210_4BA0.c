/**
 * @file effect_210_4BA0.c
 * @brief Bloodfest
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_210_4BA0.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801BD0F4_Struct;

extern D_801BD0F4_Struct *D_801BD0F4;

void func_801A5EA0(void);

void func_801A4BA0(MATRIX *arg0, MATRIX *arg1) {
    VECTOR side;
    VECTOR up;
    VECTOR forward;

    up.vx = arg0->m[0][1];
    up.vy = arg0->m[1][1];
    up.vz = arg0->m[2][1];
    VectorNormal(&up, &up);
    arg1->m[0][1] = up.vx;
    arg1->m[1][1] = up.vy;
    arg1->m[2][1] = up.vz;
    side.vx = up.vy;
    side.vy = -up.vx;
    side.vz = 0;
    VectorNormal(&side, &side);
    arg1->m[0][0] = side.vx;
    arg1->m[1][0] = side.vy;
    arg1->m[2][0] = side.vz;
    OuterProduct12(&side, &up, &forward);
    VectorNormal(&forward, &forward);
    arg1->m[0][2] = forward.vx;
    arg1->m[1][2] = forward.vy;
    arg1->m[2][2] = forward.vz;
    arg1->t[0] = arg0->t[0];
    arg1->t[1] = arg0->t[1];
    arg1->t[2] = arg0->t[2];
}

void func_801A4CC4(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A4DC8);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A529C);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A541C);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A5484);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A54EC);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A56F8);

static void func_801A5D18(void) {
    func_800C5338(0x1);
}

void func_801A5D38(void) {
    func_800C5338(0);
}

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A5D58);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A5D98);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A5E68);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A5EA0);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A5F4C);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A6004);

s32 func_801A60C4(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801BD0F4->unk4 && D_801BD0F4->unk2 != 0 && D_801BD0F4->unk1 == 0) || arg0 + 1 < D_801BD0F4->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A5EA0();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A6158);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A61C4);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A6270);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A62A4);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A62D4);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A6A20);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A6A58);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A6DB0);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A6EA8);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A72F0);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A7514);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A76DC);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A7798);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A790C);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A79D4);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A7A90);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A7B44);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A893C);

INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210_4BA0", func_801A8DE4);
