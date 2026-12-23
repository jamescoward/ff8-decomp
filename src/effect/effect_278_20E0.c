/**
 * @file effect_278_20E0.c
 * @brief Carbuncle Summon (Ruby Light)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_278_20E0.h"

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
} D_801B8C44_Struct;

extern D_801B8C44_Struct *D_801B8C44;

void func_801A3404(void);

void func_801A20E0(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801A2170(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A2274);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A25FC);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A277C);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A27E4);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A284C);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A2A58);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A3078);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A30F4);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A3124);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A3184);

static void func_801A327C(void) {
    func_800C5338(0x1);
}

void func_801A329C(void) {
    func_800C5338(0);
}

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A32BC);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A32FC);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A33CC);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A3404);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A34B0);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A3568);

static s32 func_801A3628(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B8C44->unk4 && D_801B8C44->unk2 != 0 && D_801B8C44->unk1 == 0) || arg0 + 1 < D_801B8C44->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A3404();
    }
    return ready;
}

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A36BC);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A3798);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A388C);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A3F6C);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A4590);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A4CD8);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A4D74);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A4E14);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A4FE0);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A53EC);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A546C);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A5498);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A56A4);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A5754);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A57F4);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A5A28);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A5AF8);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A60DC);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A6110);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A6144);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A623C);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A663C);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A697C);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A69B4);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A6A70);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A6BA4);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A6CA8);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A6D64);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A78F4);

INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A7DB8);
