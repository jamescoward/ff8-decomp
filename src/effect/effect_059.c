/**
 * @file effect_059.c
 * @brief Megalixir
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_059.h"
#include "effect/effect_059_9178.h"

#define EFFECT_BANK_SIZE 0x9000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D8254 = 0;
    D_801D8258 = 0;
    func_800B2A00(&D_801D90B4, D_801D8FE4, 100, 2);
    entity = effectSpawnTask(&D_801D90B4, func_801A9980, 100, NULL);
    entity->animSet = arg0;
    entity->unk02C = arg0->anims[entity->unk02A].unk000;
    entity->unk02D = entity->animSet->anims[entity->unk02A].parts[entity->unk02B].half[0].unk0;
    entity->pc = 0;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    entity->unk02F = entity->unk05A - 1;
    if (entity->unk02F < entity->unk058) {
        entity->unk02F = entity->unk058;
    }
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800BB084(D_801AF634);
    }
    D_801D8264 = D_801AF634;
    D_801D8FCC = D_801D8264;
    D_801D8264 += EFFECT_BANK_SIZE;
    D_801D8FD4 = D_801D8264;
    D_801D8FD0 = D_801D8264;
    D_801D8264 += EFFECT_BANK_SIZE;
    D_801D8FD8 = D_801D8264;
    func_800B2A00(&D_801D9224, D_801D90C4, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801D8524, 676, 4);
    func_800B2A00(&D_801D84F4, D_801D8274, 64, 10);
    return &D_801D90B4;
}
