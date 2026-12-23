/**
 * @file effect_067.c
 * @brief Remedy/Remedy+
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_067.h"
#include "effect/effect_067_9B14.h"

#define EFFECT_BANK_SIZE 0xA000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D45DC = 0;
    D_801D45E0 = 0;
    func_800B2A00(&D_801D519C, D_801D50CC, 100, 2);
    entity = effectSpawnTask(&D_801D519C, func_801AA320, 100, NULL);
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
        func_800C3BE0(D_801AA694);
        func_800BB084(D_801AB1BC);
    }
    D_801D45EC = D_801AB1BC;
    D_801D50B4 = D_801D45EC;
    D_801D45EC += EFFECT_BANK_SIZE;
    D_801D50BC = D_801D45EC;
    D_801D50B8 = D_801D45EC;
    D_801D45EC += EFFECT_BANK_SIZE;
    D_801D50C0 = D_801D45EC;
    func_800B2A00(&D_801D530C, D_801D51AC, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801D48AC, 676, 3);
    func_800B2A00(&D_801D487C, D_801D45FC, 64, 10);
    return &D_801D519C;
}
