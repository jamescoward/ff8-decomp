/**
 * @file effect_292.c
 * @brief Soft
 */
#include "common.h"
#include "effect/effect_292.h"
#include "effect/effect_292_3038.h"

EffectTri *func_801A0020(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A0308(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A0648(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A09D4(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A0DB8(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A10DC(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A1480(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A1840(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);

static void func_801A0000(s32 arg0) {
    func_801A3280(arg0);
}

INCLUDE_ASM("asm/ovl/effect_292/nonmatchings/effect_292", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_292/nonmatchings/effect_292", func_801A0308);

INCLUDE_ASM("asm/ovl/effect_292/nonmatchings/effect_292", func_801A0648);

INCLUDE_ASM("asm/ovl/effect_292/nonmatchings/effect_292", func_801A09D4);

INCLUDE_ASM("asm/ovl/effect_292/nonmatchings/effect_292", func_801A0DB8);

INCLUDE_ASM("asm/ovl/effect_292/nonmatchings/effect_292", func_801A10DC);

INCLUDE_ASM("asm/ovl/effect_292/nonmatchings/effect_292", func_801A1480);

INCLUDE_ASM("asm/ovl/effect_292/nonmatchings/effect_292", func_801A1840);

EffectTri *func_801A1C88(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    if (!(prim->flags & EFFECT_EMIT_VERTS_SET)) {
        prim->verts = (u32 *)(prim->stream + 2);
    }
    prim->cursor = (s32 *)((u8 *)prim->stream + prim->stream[0]);
    gte_SetFarColor(prim->color.r, prim->color.g, prim->color.b);
    if (*prim->cursor != 0) {
        head = func_801A0020(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A0308(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A0648(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A09D4(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A0DB8(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A10DC(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A1480(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A1840(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    return head;
}
