/**
 * @file effect_048_4738.c
 * @brief Magma Breath
 */
#include "common.h"
#include "effect/lib/particlestep.h"
#include "effect/effect_048_4738.h"

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_4738", func_801A4738);

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_4738", effectParticleAdvance);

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

INCLUDE_ASM("asm/ovl/effect_048/nonmatchings/effect_048_4738", effectParticlePose);
