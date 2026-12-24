/**
 * @file effect_144.c
 * @brief Blizzard
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"

extern s32 D_801CE000;

extern u8 *D_801CDFFC;

extern func_800B2A84_List D_801CDFEC;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
} D_801CDFEC_Node;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u8 pad4[0x1C - 0x4];
    /** 0x1C */ s32 *unk1C;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ u8 pad24[0xD0 - 0x24];
} func_801A0EDC_arg0;

static void func_801A0EDC(func_801A0EDC_arg0 *arg0);

void func_801A0B40(func_801A0EDC_arg0 *arg0, s32 *arg1);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A012C);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A0A90);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A0B40);

static void func_801A0EDC(func_801A0EDC_arg0 *arg0) {
    s32 *data;
    s32 *cursor;

    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk0;
    data = cursor;
    cursor += 2;
    arg0->unk1C = cursor;
    arg0->unk20 = (s32 *)((u8 *)data + data[0]) + 2; // data[0] is an offset in bytes
    func_801A0B40(arg0, arg0->unk1C);
}

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A0F20);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A10C4);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A11D0);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A12BC);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A1410);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A1698);

static s32 func_801A1F80(D_801CDFEC_Node *arg0) {
    s32 done;

    D_801CE000 = (s32)((arg0->unkC & 1) ? D_801CDFFC + 0xC000 : D_801CDFFC);
    done = (func_800B2B68(&D_801CDFEC) == 0) * 2;
    arg0->unkC++;
    return done;
}
