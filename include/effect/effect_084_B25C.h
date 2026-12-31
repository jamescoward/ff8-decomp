#ifndef EFFECT_EFFECT_084_B25C_H
#define EFFECT_EFFECT_084_B25C_H

#include "common.h"
#include "effect/lib/particle.h"

void func_801AB25C(EffectEmitter *emitter);
void func_801ABDFC(EffectEmitter *emitter);
void effectEmitterStep(EffectEmitter *emitter);
void effectEmitterOnOwner(EffectEmitter *emitter);

void effectEmitterOnStrand(EffectEmitter *emitter);

void effectEmitterOnTrail(EffectEmitter *emitter);

void effectEmitterSlide(EffectEmitter *emitter);

#endif /* EFFECT_EFFECT_084_B25C_H */
