/**
 * @file effect_079_90C8.c
 * @brief Griever Death
 */
#include "common.h"
#include "effect/lib/list.h"
#include "effect/lib/spawn.h"
#include "effect/effect_079_90C8.h"

void func_801A90C8(EffectEmitter *emitter) {
    emitter->life--;
    if (emitter->life <= 0) {
        effectListRemove((EffectParticle *)emitter);
        emitter->inUse = 0;
        g_effectDrawList->count--;
    }
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_90C8", func_801A9130);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_90C8", func_801A9BCC);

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
    func_801A9BCC(emitter);
    emitter->unk060++;
    func_801A90C8(emitter);
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_90C8", effectEmitterOnStrand);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_90C8", effectEmitterOnTrail);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_90C8", effectEmitterOnOwner);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_90C8", effectEmitterSlide);
