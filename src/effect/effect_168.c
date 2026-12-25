/**
 * @file effect_168.c
 * @brief Sleeping Gas
 */
#include "common.h"
#include "effect.h"

#define D_801CF470_OFFSET_14000 0x14000

extern u8 *D_801CF474;

extern u8 *D_801CF470;

extern func_800B2A84_List D_801CF460;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801CF460_Node;

static s32 func_801A214C(D_801CF460_Node *arg0);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A0128);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A0514);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A05AC);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A06C8);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A07E8);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A09B4);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A0C2C);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A0E10);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A1108);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A1614);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A1A34);

static s32 func_801A214C(D_801CF460_Node *arg0) {
    s32 done;

    D_801CF474 = (arg0->unkC & 1) ? D_801CF470 + D_801CF470_OFFSET_14000 : D_801CF470;
    done = (func_800B2B68(&D_801CF460) == 0) ? 2 : 0;
    arg0->unkC++;
    return done;
}
