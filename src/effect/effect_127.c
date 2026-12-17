/**
 * @file effect_127.c
 * @brief Petrify Stare
 */
#include "common.h"
#include "effect/effect_127.h"
#include "effect/effect_127_3028.h"

EffectTri *func_801A0020(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A0308(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A0648(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A09D4(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A0DB8(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A10DC(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A1480(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A1840(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);

static void func_801A0000(s32 arg0) {
    func_801A3444(arg0);
}

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A0308);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A0648);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A09D4);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A0DB8);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A10DC);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A1480);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A1840);

EffectTri *func_801A1C88(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    if (!(prim->flags & EFFECT_EMIT_UNK2000)) {
        prim->verts = (u32 *)(prim->stream + 2);
    }
    prim->cursor = (s32 *)((u8 *)prim->stream + prim->stream[0]);
    gte_SetFarColor(prim->r, prim->g, prim->b);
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
