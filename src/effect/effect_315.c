/**
 * @file effect_315.c
 * @brief Fake President Death
 */
#include "common.h"
#include "battle/bc_object10.h"

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 unk9;
    /** 0x0A */ u8 unkA;
    /** 0x0B */ u8 padB[0xC - 0xB];
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x6C - 0x28];
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ u32 unk74;
    /** 0x78 */ u32 unk78;
} func_801A36C4_arg0;

typedef struct {
    /** 0x00 */ POLY_FT3 unk0;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u32 unk24;
} func_801A36C4_prim;

func_801A36C4_prim *func_801A305C(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A2B14(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A2514(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A200C(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A0104);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A03EC);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A072C);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A0AC8);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A0EC8);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A11F0);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A1598);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A1974);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A1DDC);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A200C);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A2514);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A2B14);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A305C);

static func_801A36C4_prim *func_801A36C4(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    RECT rect;

    arg0->unk4 = arg0->unk0 + 2;
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // the first word is an offset in bytes
    rect.x = rect.y = 0;
    rect.w = rect.h = 0;
    arg0->unk74 = _get_tw(&arg0->unk18);
    arg0->unk78 = _get_tw(&rect);
    arg0->unk6C = arg0->unk10 % arg0->unk18.w;
    arg0->unk70 = arg0->unk14 % arg0->unk18.h;
    gte_SetFarColor(arg0->unk8, arg0->unk9, arg0->unkA);
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A200C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A2514(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A2B14(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A305C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A395C);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A3EF4);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A41C0);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A4570);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A4700);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A4DC0);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A51D0);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A55E8);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A5784);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A5950);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A5B2C);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A5D14);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A62A0);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A6498);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A6614);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A6830);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A6A44);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A73F4);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A744C);
