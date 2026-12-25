/**
 * @file effect_168.c
 * @brief Sleeping Gas
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/emit_mode.h"

#define D_801CF470_OFFSET_14000 0x14000

extern u8 *D_801CF474;

extern u8 *D_801CF470;

extern func_800B2A84_List D_801CF460;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801CF460_Node;

static s32 func_801A214C(D_801CF460_Node *arg0);

EffectTri *func_801A0128(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_168/nonmatchings/effect_168", func_801A0128);

EffectTri *func_801A0514(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->flags & EFFECT_EMIT_UNK2000)) {
        arg0->verts = (u32 *)(arg0->stream + 2);
    }
    arg0->cursor = (s32 *)((u8 *)arg0->stream + arg0->stream[0]);
    if (!(arg0->flags & EFFECT_EMIT_UNK1000)) {
        arg0->unk018 = 0;
    }
    gte_SetFarColor(arg0->r, arg0->g, arg0->b);
    arg0->cursor += 3;
    return func_801A0128(arg0, arg1, arg2, arg3);
}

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
