/**
 * @file effect_030.c
 * @brief Counter Laser-Eye
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_030_9AE0.h"
#include "effect/effect_030.h"

#define EFFECT_BANK_SIZE 0x6000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D4B54 = 0;
    D_801D4B58 = 0;
    func_800B2A00(&D_801D5714, D_801D5644, 100, 2);
    entity = effectSpawnTask(&D_801D5714, func_801AA9B4, 100, NULL);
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
        func_800C3BE0(D_801AADB4);
        func_800BB084(D_801AAF00);
    }
    D_801D4B64 = D_801AAF00;
    D_801D562C = D_801D4B64;
    D_801D4B64 += EFFECT_BANK_SIZE;
    D_801D5634 = D_801D4B64;
    D_801D5630 = D_801D4B64;
    D_801D4B64 += EFFECT_BANK_SIZE;
    D_801D5638 = D_801D4B64;
    func_800B2A00(&D_801D5884, D_801D5724, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801D4E24, 676, 3);
    func_800B2A00(&D_801D5E34, D_801D5894, 144, 10);
    func_800B2A00(&D_801D74C4, D_801D5E44, 96, 60);
    func_800B2A00(&D_801D4DF4, D_801D4B74, 64, 10);
    return &D_801D5714;
}
