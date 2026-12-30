/**
 * @file effect_037.c
 * @brief Drink Magic
 */
#include "common.h"
#include "battle.h"
#include "character.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "effect.h"
#include "effect/effect_037.h"
#include "effect/effect_037_C26C.h"
#include "effect/lib/entity.h"
#include "effect/lib/packet.h"
#include "effect/lib/tables.h"

#define EFFECT_BANK_SIZE 0x9000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801DB1A8 = 0;
    D_801DB1AC = 0;
    func_800B2A00(&D_801DBD68, D_801DBC98, 100, 2);
    entity = effectSpawnTask(&D_801DBD68, func_801AE49C, 100, NULL);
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
        func_800C3BE0(D_801B1468);
        func_800BB084(D_801B18A8);
    }
    D_801DB1B8 = D_801B18A8;
    D_801DBC80 = D_801DB1B8;
    D_801DB1B8 += EFFECT_BANK_SIZE;
    D_801DBC88 = D_801DB1B8;
    D_801DBC84 = D_801DB1B8;
    D_801DB1B8 += EFFECT_BANK_SIZE;
    D_801DBC8C = D_801DB1B8;
    func_800B2A00(&D_801DBED8, D_801DBD78, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801DB478, 676, 3);
    func_800B2A00(&D_801E35A8, D_801DBEE8, 304, 100);
    func_800B2A00(&D_801E3978, D_801E35B8, 96, 10);
    func_800B2A00(&D_801DB448, D_801DB1C8, 64, 10);
    return &D_801DBD68;
}
