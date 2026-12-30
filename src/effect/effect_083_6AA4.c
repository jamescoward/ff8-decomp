/**
 * @file effect_083_6AA4.c
 * @brief Absorbed into time...
 */
#include "common.h"
#include "effect/effect_083_6AA4.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/draw.h"
#include "effect/lib/emit.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/lib/particle.h"
#include "psxsdk/inline_c.h"

void effectBuildMeshPacket(EffectParticle *particle, EffectPoseStep *step) {
    func_801A4EC0_arg0 *prim;

    g_effectStackTop -= sizeof(func_801A4EC0_arg0);
    prim = (func_801A4EC0_arg0 *)g_effectStackTop;
    prim->unk0 = particle->stream;
    prim->unk14 = 0;
    if (step->unk03A == 0) {
        prim->unk14 = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    }
    if (particle->unk1CE != 0) {
        prim->unk8 = particle->color;
        prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        prim->unkC = particle->unk1CE;
    }
    if (particle->unk1D6 == 4 || particle->unk1D6 == 10) {
        prim->unk10 = 0x100;
    } else {
        prim->unk10 = 0;
    }
    prim->unk1C.y = 0;
    prim->unk1C.x = 0;
    prim->unk1C.h = 0x100;
    prim->unk1C.w = 0x100;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk24.y = 0;
    prim->unk24.x = 0;
    prim->unk24.h = 0x100;
    prim->unk24.w = 0x100;
    if (particle->copies == 1) {
        u32 *ot; // loading the ordering table into a local first is needed for the match

        gte_SetRotMatrix(&particle->mtx);
        gte_SetTransMatrix(&particle->mtx);
        ot = D_800FA5E8->ot;
        D_800FA5F0 = (s32)func_801A4EC0(prim, ot, 2, (EffectTri *)D_800FA5F0);
    } else {
        s32 i;
        u32 *ot;

        for (i = 0; i < particle->copies; i++) {
            particle->mtx.t[0] = particle->offsets[i].vx;
            particle->mtx.t[1] = particle->offsets[i].vy;
            particle->mtx.t[2] = particle->offsets[i].vz;
            gte_SetRotMatrix(&particle->mtx);
            gte_SetTransMatrix(&particle->mtx);
            ot = D_800FA5E8->ot;
            D_800FA5F0 = (s32)func_801A4EC0(prim, ot, 2, (EffectTri *)D_800FA5F0);
        }
    }
    g_effectStackTop += sizeof(func_801A4EC0_arg0);
}
