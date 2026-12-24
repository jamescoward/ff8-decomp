/**
 * @file effect_078_44FC.c
 * @brief Mighty Guard
 */
#include "common.h"
#include "effect/lib/particlestep.h"
#include "effect/effect_078_44FC.h"

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_44FC", func_801A44FC);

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
