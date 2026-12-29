/**
 * @file effect_073.c
 * @brief Mighty Guard (Quistis)
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_073_96AC.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/lib/tables.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"

#define EFFECT_BANK_SIZE 0x9000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D4DC4 = 0;
    D_801D4DC8 = 0;
    func_800B2A00(&D_801D5C44, D_801D5B74, 100, 2);
    entity = effectSpawnTask(&D_801D5C44, func_801AA334, 100, NULL);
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
        func_800C3BE0(D_801AC24C);
        func_800BB084(D_801AC3A4);
    }
    D_801D4DD4 = D_801AC3A4;
    D_801D5B5C = D_801D4DD4;
    D_801D4DD4 += EFFECT_BANK_SIZE;
    D_801D5B64 = D_801D4DD4;
    D_801D5B60 = D_801D4DD4;
    D_801D4DD4 += EFFECT_BANK_SIZE;
    D_801D5B68 = D_801D4DD4;
    func_800B2A00(&D_801D5DB4, D_801D5C54, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801D5094, 676, 4);
    func_800B2A00(&D_801D5064, D_801D4DE4, 64, 10);
    return &D_801D5C44;
}
