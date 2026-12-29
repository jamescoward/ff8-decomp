/**
 * @file effect_034.c
 * @brief Pain
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_034_44A8.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"

#define EFFECT_BANK_SIZE 0xB800

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D2E74 = 0;
    D_801D2E78 = 0;
    func_800B2A00(&D_801D2F74, D_801D2EA4, 100, 2);
    entity = effectSpawnTask(&D_801D2F74, func_801A4E50, 100, NULL);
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
        func_800C3BE0(D_801A938C);
        func_800BB084(D_801A9E54);
    }
    D_801D2E84 = D_801A9E54;
    D_801D2E90 = D_801D2E84;
    D_801D2E84 += EFFECT_BANK_SIZE;
    D_801D2E98 = D_801D2E84;
    D_801D2E94 = D_801D2E84;
    D_801D2E84 += EFFECT_BANK_SIZE;
    D_801D2E9C = D_801D2E84;
    func_800B2A00(&D_801D30E4, D_801D2F84, 88, 4);
    func_800B2A00(&D_801D87F4, D_801D31D4, 2204, 10);
    return &D_801D2F74;
}
