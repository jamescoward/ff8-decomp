/**
 * @file effect_089_37B4.c
 * @brief Wishing Star
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_089_37B4.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
} D_801C8410_Struct;

extern D_801C8410_Struct *D_801C8410;

void func_801A38F4(void);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A37B4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A37EC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A38BC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A38F4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A39A0);

s32 func_801A3A28(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C8410->unk4 && D_801C8410->unk2 != 0 && D_801C8410->unk1 == 0) || arg0 + 1 < D_801C8410->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A38F4();
    }
    return passed;
}

s32 func_801A3ABC(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C8410->unk4 && D_801C8410->unk2 != 0 && D_801C8410->unk1 == 0) || arg0 + 1 < D_801C8410->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A38F4();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3B50);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3BCC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3BFC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3C5C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3D54);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3D8C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3DCC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3E2C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3E68);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3EC0);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3F9C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4248);

static void func_801A4494(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A451C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4608);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4748);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A486C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A49C0);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4A40);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4AFC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4BCC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4C04);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5080);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5100);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5334);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A536C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A57E4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A59BC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5A3C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5AEC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5E24);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5EC0);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5F8C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6188);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6314);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6860);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6918);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6AA4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6BF8);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A72C4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A73A4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A78D8);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A79A0);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A7C88);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A93E8);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A9A00);
