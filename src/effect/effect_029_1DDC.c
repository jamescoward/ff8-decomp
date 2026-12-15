/**
 * @file effect_029_1DDC.c
 * @brief Wind Blast
 */
#include "common.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit.h"
#include "effect/effect_029_1DDC.h"

EffectTri *func_801A1DDC(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A21C0(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A24C8(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_1DDC", func_801A1DDC);

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_1DDC", func_801A21C0);

INCLUDE_ASM("asm/ovl/effect_029/nonmatchings/effect_029_1DDC", func_801A24C8);

EffectTri *effectEmitStream(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    if (!(prim->flags & EFFECT_EMIT_VERTS_SET)) {
        prim->verts = (u32 *)(prim->stream + 2);
    }
    prim->cursor = (s32 *)((u8 *)prim->stream + prim->stream[0]);
    if (!(prim->flags & EFFECT_EMIT_KEEP_DEPTH)) {
        prim->unk018 = 0;
    }
    gte_ldfcb(prim->color.r, prim->color.g, prim->color.b);
    prim->cursor += 3;
    if (*prim->cursor != 0) {
        head = func_801A1DDC(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A21C0(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    prim->cursor += 2;
    if (*prim->cursor != 0) {
        head = func_801A24C8(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    return head;
}
