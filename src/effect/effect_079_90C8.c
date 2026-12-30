/**
 * @file effect_079_90C8.c
 * @brief Griever Death
 */
#include "common.h"
#include "effect/lib/list.h"
#include "effect/lib/spawn.h"
#include "effect/effect_079_90C8.h"
#include "psxsdk/libc.h"

extern s16 D_801DE0B4[18];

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

void effectEmitterOnTrail(EffectEmitter *emitter) {
    EffectPoseStep *step = g_effectDrawList->sources[emitter->unk06A];
    SVECTOR offset;
    SVECTOR turned;
    SVECTOR pos;
    BattleEffectSlot *slot;

    switch (step->anchor) {
    case 0:
        emitter->pos = g_effectDrawList->trail[2];
        break;
    case 1:
        emitter->pos = g_effectDrawList->trail[3];
        break;
    case 2:
        slot = &D_800EF2D0[g_effectDrawList->slot];
        func_800B3960(slot, D_801DE0B4[rand() % 18], 0, &pos);
        emitter->pos.vx = pos.vx << 16;
        emitter->pos.vy = pos.vy << 16;
        emitter->pos.vz = pos.vz << 16;
        break;
    case 3:
        emitter->pos = g_effectDrawList->trail[5];
        break;
    }
    offset.vx = step->offsetX / 0x10000;
    offset.vy = step->offsetY / 0x10000;
    offset.vz = step->offsetZ / 0x10000;
    gte_SetRotMatrix(&emitter->mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&turned);
    emitter->pos.vx += turned.vx << 16;
    emitter->pos.vy += turned.vy << 16;
    emitter->pos.vz += turned.vz << 16;
}

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_90C8", effectEmitterOnOwner);

INCLUDE_ASM("asm/ovl/effect_079/nonmatchings/effect_079_90C8", effectEmitterSlide);
