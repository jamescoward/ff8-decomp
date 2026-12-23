/**
 * @file effect_170.c
 * @brief Acid
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"

extern s32 D_801CE9A8;

extern u8 *D_801CE9A4;

extern func_800B2A84_List D_801CE994;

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
} D_801CE994_Node;

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A0108);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A0498);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A088C);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A0C5C);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A10B8);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A1248);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A15EC);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A18B8);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A1D70);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A1F0C);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A202C);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A21E0);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A252C);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A2918);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A2AB8);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A2DCC);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A350C);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A3B34);

static s32 func_801A3CD8(D_801CE994_Node *arg0) {
    s32 done;

    D_801CE9A8 = (s32)((arg0->unkC & 1) ? D_801CE9A4 + 0x8000 : D_801CE9A4);
    done = (func_800B2B68(&D_801CE994) == 0) * 2;
    arg0->unkC++;
    return done;
}
