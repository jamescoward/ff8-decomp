/**
 * @file effect_043_5FA4.c
 * @brief Melting Bubble
 */
#include "common.h"
#include "effect/lib/list.h"
#include "effect/lib/spawn.h"
#include "effect/effect_043_5FA4.h"

void func_801A5FA4(EffectEmitter *emitter) {
    emitter->life--;
    if (emitter->life <= 0) {
        effectListRemove((EffectParticle *)emitter);
        emitter->inUse = 0;
        g_effectDrawList->count--;
    }
}

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_5FA4", func_801A600C);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_5FA4", func_801A6B44);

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
    func_801A6B44(emitter);
    emitter->unk060++;
    func_801A5FA4(emitter);
}

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_5FA4", effectEmitterOnStrand);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_5FA4", effectEmitterOnTrail);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_5FA4", effectEmitterOnOwner);

INCLUDE_ASM("asm/ovl/effect_043/nonmatchings/effect_043_5FA4", effectEmitterSlide);
