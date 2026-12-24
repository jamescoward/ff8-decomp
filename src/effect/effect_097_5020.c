/**
 * @file effect_097_5020.c
 * @brief ChocoFire
 */
#include "common.h"
#include "effect/lib/particlestep.h"
#include "effect/effect_097_5020.h"
#include "effect/lib/emit.h"
#include "effect/lib/common.h"

void func_80195020(EffectParticle *particle, EffectPoseStep *step) {
    EffectPrimBuild *prim;

    g_effectStackTop -= sizeof(EffectPrimBuild);
    prim = (EffectPrimBuild *)g_effectStackTop;
    prim->stream = particle->stream;
    prim->flags = 0;
    if (step->unk03A == 0) {
        prim->flags = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    }
    if (particle->unk1CE != 0) {
        prim->color = particle->color;
        prim->flags |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        prim->depth = particle->unk1CE;
    }
    if (particle->copies == 1) {
        u32 *ot;

        gte_SetRotMatrix(&particle->mtx);
        gte_SetTransMatrix(&particle->mtx);
        ot = D_800FA5E8->ot;

        g_effectPrimCursor = effectEmitStream(prim, ot, 2, g_effectPrimCursor);
    } else {
        s32 i;

        for (i = 0; i < particle->copies; i++) {
            particle->mtx.t[0] = particle->offsets[i].vx;
            particle->mtx.t[1] = particle->offsets[i].vy;
            particle->mtx.t[2] = particle->offsets[i].vz;
            gte_SetRotMatrix(&particle->mtx);
            gte_SetTransMatrix(&particle->mtx);
            g_effectPrimCursor = effectEmitStream(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
        }
    }
    g_effectStackTop += sizeof(EffectPrimBuild);
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_5020", effectParticleLateStep);

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_5020", effectParticleAdvance);

void effectParticleAgeHold(EffectParticle *particle, EffectPoseStep *step) {
    switch (step->mode) {
    case 0:
        particle->unk1D0++;
        if (particle->unk1D1 < particle->unk1D0) {
            particle->unk1D0 = 0;
            particle->unk1D2 = 1;
        }
        break;
    case 2:
        particle->unk1D0++;
        if (particle->unk1D4 < particle->unk1D0) {
            if (particle->unk1D5 != 0) {
                particle->unk1D5--;
                particle->unk1D0 = particle->unk1D3;
            }
        }
        if (particle->unk1D0 > particle->unk1D1) {
            particle->unk1D0 = 0;
            particle->unk1D2 = 1;
        }
        break;
    case 1:
        particle->unk1D0++;
        if (particle->unk1D1 < particle->unk1D0) {
            particle->unk1D0 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/ovl/effect_097/nonmatchings/effect_097_5020", effectParticlePose);
