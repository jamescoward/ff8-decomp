/**
 * @file effect_140_2990.c
 * @brief Phoenix Pinion (Rebirth Flame)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_140_2990.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801B28C0_Struct;

extern D_801B28C0_Struct *D_801B28C0;

void func_80194968(void);

void func_80192990(MATRIX *arg0, MATRIX *arg1) {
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

void func_80192AB4(SVECTOR *arg0, MATRIX *arg1) {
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

void func_80192B44(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80192C48);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801930EC);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_8019326C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801932D4);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_8019333C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193548);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193B68);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193BE4);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193C14);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193C74);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193D6C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801942F8);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801944A8);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801946B4);

static void func_8019478C(void) {
    func_800C5338(0x1);
}

void func_801947AC(void) {
    func_800C5338(0);
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801947CC);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_8019480C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194930);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194968);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194A14);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194ACC);

s32 func_80194B8C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B28C0->unk4 && D_801B28C0->unk2 != 0 && D_801B28C0->unk1 == 0) || arg0 + 1 < D_801B28C0->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80194968();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194C20);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194CD8);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194DFC);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194F6C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195064);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801953D4);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195830);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195868);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195970);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195B5C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195BB0);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80196D5C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80197050);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801973F4);
