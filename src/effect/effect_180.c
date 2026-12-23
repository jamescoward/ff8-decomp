/**
 * @file effect_180.c
 * @brief Suicide
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"

extern s32 D_801CECB8;

extern u8 *D_801CECB4;

extern func_800B2A84_List D_801CECA4;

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
} D_801CECA4_Node;

INCLUDE_ASM("asm/ovl/effect_180/nonmatchings/effect_180", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_180/nonmatchings/effect_180", func_801A0104);

INCLUDE_ASM("asm/ovl/effect_180/nonmatchings/effect_180", func_801A0588);

INCLUDE_ASM("asm/ovl/effect_180/nonmatchings/effect_180", func_801A07D4);

INCLUDE_ASM("asm/ovl/effect_180/nonmatchings/effect_180", func_801A097C);

INCLUDE_ASM("asm/ovl/effect_180/nonmatchings/effect_180", func_801A0ACC);

INCLUDE_ASM("asm/ovl/effect_180/nonmatchings/effect_180", func_801A1090);

INCLUDE_ASM("asm/ovl/effect_180/nonmatchings/effect_180", func_801A124C);

INCLUDE_ASM("asm/ovl/effect_180/nonmatchings/effect_180", func_801A13E4);

INCLUDE_ASM("asm/ovl/effect_180/nonmatchings/effect_180", func_801A1838);

INCLUDE_ASM("asm/ovl/effect_180/nonmatchings/effect_180", func_801A1B5C);

INCLUDE_ASM("asm/ovl/effect_180/nonmatchings/effect_180", func_801A1F8C);

static s32 func_801A2388(D_801CECA4_Node *arg0) {
    s32 done;

    D_801CECB8 = (s32)((arg0->unkC & 1) ? D_801CECB4 + 0xC000 : D_801CECB4);
    done = (func_800B2B68(&D_801CECA4) == 0) * 2;
    arg0->unkC++;
    return done;
}
