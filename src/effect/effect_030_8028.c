/**
 * @file effect_030_8028.c
 * @brief Counter Laser-Eye
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/draw.h"
#include "effect/lib/spawn.h"
#include "effect/lib/particle.h"
#include "effect/effect_030_8028.h"

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_8028", effectListAppend);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_8028", effectListRemove);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_8028", func_801A80A4);

void effectListRun(void) {
    EffectParticle *particle = g_effectDrawList->head;

    while (particle != NULL) {
        switch (particle->unk008) {
        case 0:
            effectEmitterStep((EffectEmitter *)particle);
            break;
        case 1:
            effectParticleStep(particle);
            break;
        }
        particle = particle->next;
    }
}

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_8028", effectEmitterSetup);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_8028", effectStepFireSlots);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_8028", effectEmittersOnCue);

INCLUDE_ASM("asm/ovl/effect_030/nonmatchings/effect_030_8028", effectTrailPush);
