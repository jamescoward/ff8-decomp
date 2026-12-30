/**
 * @file effect_078_44FC.c
 * @brief Mighty Guard
 */
#include "common.h"
#include "effect/lib/particlestep.h"
#include "effect/effect_078_44FC.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A29E8.h"

void func_801A44FC(EffectParticle *particle, EffectPoseStep *step) {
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
    prim->unk10 = 0;
    prim->unk1C.x = prim->unk1C.y = 0;
    prim->unk1C.w = prim->unk1C.h = 256;
    if (particle->unk1D6 == 4 || particle->unk1D6 == 5) {
        prim->unk24.x = 0;
        prim->unk24.y = 0;
        prim->unk24.w = 128;
        prim->unk24.h = 256;
        prim->unk18 = g_effectDrawList->unk028 = (g_effectDrawList->unk028 + 2) & 0x7F;
        prim->unk1A = 0;
    } else {
        prim->unk18 = 0;
        prim->unk1A = 0;
        prim->unk24.x = prim->unk24.y = 0;
        prim->unk24.w = prim->unk24.h = 256;
    }
    if (particle->copies == 1) {
        gte_SetRotMatrix(&particle->mtx);
        gte_SetTransMatrix(&particle->mtx);
        g_effectPrimCursor = func_801A4EC0(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    } else {
        s32 i;

        for (i = 0; i < particle->copies; i++) {
            particle->mtx.t[0] = particle->offsets[i].vx;
            particle->mtx.t[1] = particle->offsets[i].vy;
            particle->mtx.t[2] = particle->offsets[i].vz;
            gte_SetRotMatrix(&particle->mtx);
            gte_SetTransMatrix(&particle->mtx);
            g_effectPrimCursor = func_801A4EC0(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
        }
    }
    g_effectStackTop += sizeof(func_801A4EC0_arg0);
}

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_44FC", func_801A4784);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_44FC", effectParticleAdvance);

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

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_44FC", effectParticlePose);
