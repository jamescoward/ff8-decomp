/**
 * @file effect_156.c
 * @brief Wild Cannon Blow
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
} func_801A1800_arg0;

typedef struct {
    /** 0x00 */ POLY_FT3 unk0;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u32 unk24;
} func_801A1800_prim;

func_801A1800_prim *func_801A1198(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3);

func_801A1800_prim *func_801A0C50(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3);

func_801A1800_prim *func_801A0650(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3);

func_801A1800_prim *func_801A0148(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A0148);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A0650);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A0C50);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A1198);

static func_801A1800_prim *func_801A1800(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3) {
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
        arg3 = func_801A0148(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0650(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0C50(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A1198(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A1A98);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A1BB8);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A1D5C);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A21F0);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A2350);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A2468);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A2744);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A2AEC);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A2CE4);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A2E94);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A31B8);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A3CE8);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A3E00);

INCLUDE_ASM("asm/ovl/effect_156/nonmatchings/effect_156", func_801A3E58);
