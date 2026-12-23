/**
 * @file effect_251_4158.c
 * @brief Demon Slice
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/effect_251_4158.h"
#include "effect/lib/func_801A0370.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801B6D20_Struct;

extern D_801B6D20_Struct *D_801B6D20;

void func_801A5528(void);

void func_801A4158(MATRIX *arg0, MATRIX *arg1) {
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

void func_801A427C(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX ry;
    MATRIX rx;
    MATRIX rz;
    MATRIX yx;

    effectMatrixSetRotY(arg0->vy, &ry);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&ry, &rx, &yx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&yx, &rz, arg1);
}

void func_801A430C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4410);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4924);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4AA4);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4B0C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4B74);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A4D80);

static void func_801A53A0(void) {
    func_800C5338(0x1);
}

void func_801A53C0(void) {
    func_800C5338(0);
}

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A53E0);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5420);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A54F0);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5528);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A55D4);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A568C);

s32 func_801A574C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B6D20->unk4 && D_801B6D20->unk2 != 0 && D_801B6D20->unk1 == 0) || arg0 + 1 < D_801B6D20->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A5528();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A57E0);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A584C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A58F8);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A592C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A595C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5A18);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5B28);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5C20);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A5E0C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A603C);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A6D88);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_4158", func_801A716C);
