/**
 * @file effect_054.c
 * @brief Everyone's Grudge
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_054.h"
#include "effect/effect_054_91BC.h"

#define EFFECT_BANK_SIZE 0x8000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D2400 = 0;
    D_801D2404 = 0;
    func_800B2A00(&D_801D2FC0, D_801D2EF0, 100, 2);
    entity = effectSpawnTask(&D_801D2FC0, func_801A99C4, 100, NULL);
    entity->animSet = arg0;
    entity->unk02C = arg0->anims[entity->unk02A].unk000;
    entity->unk02D =
        entity->animSet->anims[entity->unk02A].parts[entity->unk02B].half[0].unk0;
    entity->pc = 0;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    entity->unk02F = entity->unk05A - 1;
    if (entity->unk02F < entity->unk058) {
        entity->unk02F = entity->unk058;
    }
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A9D30);
        func_800BB084(D_801A9DE0);
    }
    D_801D2410 = D_801A9DE0;
    D_801D2ED8 = D_801D2410;
    D_801D2410 += EFFECT_BANK_SIZE;
    D_801D2EE0 = D_801D2410;
    D_801D2EDC = D_801D2410;
    D_801D2410 += EFFECT_BANK_SIZE;
    D_801D2EE4 = D_801D2410;
    func_800B2A00(&D_801D3130, D_801D2FD0, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801D26D0, 676, 3);
    func_800B2A00(&D_801D26A0, D_801D2420, 64, 10);
    return &D_801D2FC0;
}
