/**
 * @file effect_015.c
 * @brief Draw
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_015.h"
#include "effect/effect_015_9778.h"

#define EFFECT_BANK_SIZE 0x9000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801DA7EC = 0;
    D_801DA7F0 = 0;
    func_800B2A00(&D_801DB3AC, D_801DB2DC, 100, 2);
    entity = effectSpawnTask(&D_801DB3AC, func_801AAAB0, 100, NULL);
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
        func_800C3BE0(D_801AAD8C);
        func_800BB084(D_801AB558);
    }
    D_801DA7FC = D_801AB558;
    D_801DB2C4 = D_801DA7FC;
    D_801DA7FC += EFFECT_BANK_SIZE;
    D_801DB2CC = D_801DA7FC;
    D_801DB2C8 = D_801DA7FC;
    D_801DA7FC += EFFECT_BANK_SIZE;
    D_801DB2D0 = D_801DA7FC;
    func_800B2A00(&D_801DB51C, D_801DB3BC, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801DAABC, 676, 3);
    func_800B2A00(&D_801E2A5C, D_801DB52C, 300, 100);
    func_800B2A00(&D_801DAA8C, D_801DA80C, 64, 10);
    return &D_801DB3AC;
}
