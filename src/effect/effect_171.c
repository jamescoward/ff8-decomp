/**
 * @file effect_171.c
 * @brief Poison Gas
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"

extern s32 D_801CF45C;

extern u8 *D_801CF458;

extern func_800B2A84_List D_801CF448;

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
} D_801CF448_Node;

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0124);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0848);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0B14);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0D60);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0FF4);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A1160);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A1720);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A1C54);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A1E0C);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A2130);

static s32 func_801A2574(D_801CF448_Node *arg0) {
    s32 done;

    D_801CF45C = (s32)((arg0->unkC & 1) ? D_801CF458 + 0xC000 : D_801CF458);
    done = (func_800B2B68(&D_801CF448) == 0) * 2;
    arg0->unkC++;
    return done;
}
