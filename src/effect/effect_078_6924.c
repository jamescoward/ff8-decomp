/**
 * @file effect_078_6924.c
 * @brief Mighty Guard
 */
#include "common.h"
#include "effect/lib/list.h"
#include "effect/lib/spawn.h"
#include "effect/effect_078_6924.h"

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_6924", func_801A6924);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_6924", func_801A698C);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_6924", func_801A7450);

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
    func_801A7450(emitter);
    emitter->unk060++;
    func_801A6924(emitter);
}

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_6924", effectEmitterOnStrand);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_6924", effectEmitterOnTrail);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_6924", effectEmitterOnOwner);

INCLUDE_ASM("asm/ovl/effect_078/nonmatchings/effect_078_6924", effectEmitterSlide);
