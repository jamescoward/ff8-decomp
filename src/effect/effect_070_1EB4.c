#include "common.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit.h"
#include "effect/effect_070_1EB4.h"

EffectTri *func_801A3890(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A350C(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A30C8(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A2D04(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A2960(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A2614(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A2238(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A1EB4(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_1EB4", func_801A1EB4);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_1EB4", func_801A2238);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_1EB4", func_801A2614);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_1EB4", func_801A2960);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_1EB4", func_801A2D04);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_1EB4", func_801A30C8);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_1EB4", func_801A350C);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_1EB4", func_801A3890);

EffectTri *func_801A3C9C(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    if (!(prim->flags & EFFECT_EMIT_VERTS_SET)) {
        prim->verts = (u32 *)(prim->stream + 2);
    }
    prim->cursor = (s32 *)((u8 *)prim->stream + prim->stream[0]);
    gte_SetFarColor(prim->color.r, prim->color.g, prim->color.b);
    if (*prim->cursor != 0) {
        head = func_801A1EB4(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A2238(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A2614(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A2960(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A2D04(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A30C8(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A350C(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A3890(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    return head;
}
