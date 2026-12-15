/**
 * @file effect_095_6D80.c
 * @brief Siren Summon (Silent Voice)
 */
#include "common.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit.h"

EffectTri *func_80196D80(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    if (!(prim->flags & EFFECT_EMIT_VERTS_SET)) {
        prim->verts = (u32 *)&prim->stream[2];
    }
    prim->cursor = (s32 *)((u8 *)prim->stream + prim->stream[0]);
    if (!(prim->flags & EFFECT_EMIT_KEEP_DEPTH)) {
        prim->unk018 = 0;
    }
    gte_ldfcb(prim->color.r, prim->color.g, prim->color.b);
    prim->cursor += 8;
    return head;
}

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_6D80", effectBuildMeshPacket);
