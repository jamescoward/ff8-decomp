/**
 * @file effect_071.c
 * @brief Laser Eye (Quistis)
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_071.h"
#include "effect/effect_071_9AE0.h"

#define EFFECT_BANK_SIZE 0x6000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D6978 = 0;
    D_801D697C = 0;
    func_800B2A00(&D_801D7538, D_801D7468, 100, 2);
    entity = effectSpawnTask(&D_801D7538, func_801AAC5C, 100, NULL);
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
        func_800C3BE0(D_801AB05C);
        func_800BB084(D_801AB1B0);
    }
    D_801D6988 = D_801AB1B0;
    D_801D7450 = D_801D6988;
    D_801D6988 += EFFECT_BANK_SIZE;
    D_801D7458 = D_801D6988;
    D_801D7454 = D_801D6988;
    D_801D6988 += EFFECT_BANK_SIZE;
    D_801D745C = D_801D6988;
    func_800B2A00(&D_801D76A8, D_801D7548, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801D6C48, 676, 3);
    func_800B2A00(&D_801D7C88, D_801D76B8, 148, 10);
    func_800B2A00(&D_801D9318, D_801D7C98, 96, 60);
    func_800B2A00(&D_801D6C18, D_801D6998, 64, 10);
    return &D_801D7538;
}
