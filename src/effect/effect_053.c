/**
 * @file effect_053.c
 * @brief Mega-Potion
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_053.h"
#include "effect/effect_053_9178.h"

#define EFFECT_BANK_SIZE 0x6000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D5338 = 0;
    D_801D533C = 0;
    func_800B2A00(&D_801D6198, D_801D60C8, 100, 2);
    entity = effectSpawnTask(&D_801D6198, func_801A9984, 100, NULL);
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
        func_800BB084(D_801ACB18);
    }
    D_801D5348 = D_801ACB18;
    D_801D60B0 = D_801D5348;
    D_801D5348 += EFFECT_BANK_SIZE;
    D_801D60B8 = D_801D5348;
    D_801D60B4 = D_801D5348;
    D_801D5348 += EFFECT_BANK_SIZE;
    D_801D60BC = D_801D5348;
    func_800B2A00(&D_801D6308, D_801D61A8, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801D5608, 676, 4);
    func_800B2A00(&D_801D55D8, D_801D5358, 64, 10);
    return &D_801D6198;
}
