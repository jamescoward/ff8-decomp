#ifndef EFFECT_EFFECT_097_5020_H
#define EFFECT_EFFECT_097_5020_H

#include "common.h"
#include "effect/lib/particle.h"

void effectParticleAgeHold(EffectParticle *particle, EffectPoseStep *step);
void effectParticleLateStep(void);
void effectParticleAdvance(EffectParticle *particle, EffectPoseStep *step);
void effectParticlePose(EffectParticle *particle, EffectPoseStep *step);

#endif /* EFFECT_EFFECT_097_5020_H */
