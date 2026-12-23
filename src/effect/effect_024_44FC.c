/**
 * @file effect_024_44FC.c
 * @brief Esuna
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/common.h"
#include "effect/lib/pose.h"
#include "effect/lib/emit.h"
#include "effect/lib/particle.h"
#include "effect/effect_024_0B1C.h"
#include "effect/effect_024_44FC.h"

void effectBuildMeshPacket(EffectParticle *particle, EffectPoseStep *step) {
    func_801A2FF4_arg0 *prim;

    g_effectStackTop -= sizeof(func_801A2FF4_arg0);
    prim = (func_801A2FF4_arg0 *)g_effectStackTop;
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
    if (particle->unk1D6 == 1) {
        // gcc merges this branch with the next; testing both values with || gives a range check instead.
        prim->unk24 = 0;
        prim->unk26 = 0;
        prim->unk28 = 0x80;
        prim->unk2A = 0x80;
        prim->unk18 = 0;
        g_effectDrawList->unk02A = (g_effectDrawList->unk02A + 2) & 0x7F;
        prim->unk1A = g_effectDrawList->unk02A;
    } else if (particle->unk1D6 == 2) {
        prim->unk24 = 0;
        prim->unk26 = 0;
        prim->unk28 = 0x80;
        prim->unk2A = 0x80;
        prim->unk18 = 0;
        g_effectDrawList->unk02A = (g_effectDrawList->unk02A + 2) & 0x7F;
        prim->unk1A = g_effectDrawList->unk02A;
    } else {
        prim->unk18 = 0;
        prim->unk1A = 0;
        prim->unk26 = 0;
        prim->unk24 = 0;
        prim->unk2A = 0x100;
        prim->unk28 = 0x100;
    }
    if (particle->copies == 1) {
        gte_SetRotMatrix(&particle->mtx);
        gte_SetTransMatrix(&particle->mtx);
        g_effectPrimCursor = func_801A2FF4(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    } else {
        s32 i;

        for (i = 0; i < particle->copies; i++) {
            particle->mtx.t[0] = particle->offsets[i].vx;
            particle->mtx.t[1] = particle->offsets[i].vy;
            particle->mtx.t[2] = particle->offsets[i].vz;
            gte_SetRotMatrix(&particle->mtx);
            gte_SetTransMatrix(&particle->mtx);
            g_effectPrimCursor = func_801A2FF4(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
        }
    }
    g_effectStackTop += sizeof(func_801A2FF4_arg0);
}
