/**
 * @file effect_312.c
 * @brief Megiddo Flame (Mobile Type 8)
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
} func_801A5B80_arg0;

typedef struct {
    /** 0x00 */ POLY_FT3 unk0;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u32 unk24;
} func_801A5B80_prim;

func_801A5B80_prim *func_801A5518(func_801A5B80_arg0 *arg0, u32 *arg1, s32 arg2, func_801A5B80_prim *arg3);

func_801A5B80_prim *func_801A4FD0(func_801A5B80_arg0 *arg0, u32 *arg1, s32 arg2, func_801A5B80_prim *arg3);

func_801A5B80_prim *func_801A49D0(func_801A5B80_arg0 *arg0, u32 *arg1, s32 arg2, func_801A5B80_prim *arg3);

func_801A5B80_prim *func_801A44C8(func_801A5B80_arg0 *arg0, u32 *arg1, s32 arg2, func_801A5B80_prim *arg3);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A0124);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A03FC);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A072C);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A0AC0);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A0EB0);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A130C);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A185C);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A1D6C);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A237C);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A25C0);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A28A8);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A2BE8);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A2F84);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A3384);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A36AC);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A3A54);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A3E30);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A4298);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A44C8);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A49D0);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A4FD0);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A5518);

static func_801A5B80_prim *func_801A5B80(func_801A5B80_arg0 *arg0, u32 *arg1, s32 arg2, func_801A5B80_prim *arg3) {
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
        arg3 = func_801A44C8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A49D0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A4FD0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A5518(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A5E18);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A5EA4);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A63B8);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A6580);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A673C);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A68E4);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A6BA0);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A71B8);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A7884);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A7E80);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A7FE4);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A8160);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A82F8);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A8510);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A88F8);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A8E88);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A9088);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A9234);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801A96FC);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801AA1AC);

INCLUDE_ASM("asm/ovl/effect_312/nonmatchings/effect_312", func_801AA204);
