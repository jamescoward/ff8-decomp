/**
 * @file effect_007.c
 * @brief Mega Phoenix
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_007.h"
#include "effect/effect_007_9AC0.h"

#define EFFECT_BANK_SIZE 0xA000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D79E4 = 0;
    D_801D79E8 = 0;
    func_800B2A00(&D_801D8844, D_801D8774, 100, 2);
    entity = effectSpawnTask(&D_801D8844, func_801AA2C8, 100, NULL);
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
        func_800BB084(D_801AE9C4);
    }
    D_801D79F4 = D_801AE9C4;
    D_801D875C = D_801D79F4;
    D_801D79F4 += EFFECT_BANK_SIZE;
    D_801D8764 = D_801D79F4;
    D_801D8760 = D_801D79F4;
    D_801D79F4 += EFFECT_BANK_SIZE;
    D_801D8768 = D_801D79F4;
    func_800B2A00(&D_801D89B4, D_801D8854, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801D7CB4, 676, 4);
    func_800B2A00(&D_801D7C84, D_801D7A04, 64, 10);
    return &D_801D8844;
}
