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

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A012C);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A0A90);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A0B40);

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A0EDC);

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
