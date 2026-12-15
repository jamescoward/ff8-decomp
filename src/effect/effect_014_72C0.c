/**
 * @file effect_014_72C0.c
 * @brief Death/Death Stone
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/common.h"
#include "effect/lib/pose.h"
#include "effect/lib/emit.h"
#include "effect/lib/particle.h"
#include "effect/effect_014_1EF4.h"
#include "effect/effect_014_72C0.h"

void effectBuildMeshPacket(EffectParticle *particle, EffectPoseStep *step) {
    func_801A5228_arg0 *prim;

    g_effectStackTop -= sizeof(func_801A5228_arg0);
    prim = (func_801A5228_arg0 *)g_effectStackTop;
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
    prim->unk10 = 0;
    prim->unk1E = 0;
    prim->unk1C = 0;
    prim->unk22 = 0x100;
    prim->unk20 = 0x100;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk26 = 0;
    prim->unk24 = 0;
    prim->unk2A = 0x100;
    prim->unk28 = 0x100;
    if (particle->copies == 1) {
        gte_SetRotMatrix(&particle->mtx);
        gte_SetTransMatrix(&particle->mtx);
        g_effectPrimCursor = func_801A5228(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    } else {
        s32 i;

        for (i = 0; i < particle->copies; i++) {
            particle->mtx.t[0] = particle->offsets[i].vx;
            particle->mtx.t[1] = particle->offsets[i].vy;
            particle->mtx.t[2] = particle->offsets[i].vz;
            gte_SetRotMatrix(&particle->mtx);
            gte_SetTransMatrix(&particle->mtx);
            g_effectPrimCursor = func_801A5228(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
        }
    }
    g_effectStackTop += sizeof(func_801A5228_arg0);
}
