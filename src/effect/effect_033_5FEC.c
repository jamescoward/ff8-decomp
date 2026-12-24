/**
 * @file effect_033_5FEC.c
 * @brief Shell
 */
#include "common.h"
#include "effect/lib/list.h"
#include "effect/lib/spawn.h"
#include "effect/effect_033_5FEC.h"

void func_801A5FEC(EffectEmitter *emitter) {
    emitter->life--;
    if (emitter->life <= 0) {
        effectListRemove((EffectParticle *)emitter);
        emitter->inUse = 0;
        g_effectDrawList->count--;
    }
}

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_5FEC", func_801A6054);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_5FEC", func_801A6B18);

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
    func_801A6B18(emitter);
    emitter->unk060++;
    func_801A5FEC(emitter);
}

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_5FEC", effectEmitterOnStrand);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_5FEC", effectEmitterOnTrail);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_5FEC", effectEmitterOnOwner);

INCLUDE_ASM("asm/ovl/effect_033/nonmatchings/effect_033_5FEC", effectEmitterSlide);
