/**
 * @file effect_033_3E4C.c
 * @brief Shell
 */
#include "common.h"
#include "effect/lib/particlestep.h"
#include "effect/effect_033_3E4C.h"

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_3E4C", func_801A3E4C);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_3E4C", effectParticleAdvance);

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

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_3E4C", effectParticlePose);
