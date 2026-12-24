/**
 * @file effect_084_B25C.c
 * @brief Angel Wing
 */
#include "common.h"
#include "effect/lib/list.h"
#include "effect/lib/spawn.h"
#include "effect/effect_084_B25C.h"

void func_801AB25C(EffectEmitter *emitter) {
    emitter->life--;
    if (emitter->life <= 0) {
        effectListRemove((EffectParticle *)emitter);
        emitter->inUse = 0;
        g_effectDrawList->count--;
    }
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_B25C", func_801AB2C4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_B25C", func_801ABDFC);

void effectEmitterStep(EffectEmitter *emitter) {
    if (emitter->unk062 == 0) {
        effectEmitterSetup(emitter);
        emitter->unk062++;
    }
    switch (emitter->kind) {
    case EMITTER_KIND_3:
        effectEmitterOnOwner(emitter);
        break;
    case EMITTER_KIND_4:
        effectEmitterSlide(emitter);
        break;
    }
    func_801ABDFC(emitter);
    emitter->unk060++;
    func_801AB25C(emitter);
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_B25C", effectEmitterOnStrand);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_B25C", effectEmitterOnTrail);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_B25C", effectEmitterOnOwner);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_B25C", effectEmitterSlide);
