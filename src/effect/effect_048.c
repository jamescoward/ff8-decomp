/**
 * @file effect_048.c
 * @brief Magma Breath
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_048.h"
#include "effect/effect_048_9C10.h"

#define EFFECT_BANK_SIZE 0x6000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801DFB60 = 0;
    D_801DFB64 = 0;
    func_800B2A00(&D_801E0720, D_801E0650, 100, 2);
    entity = effectSpawnTask(&D_801E0720, func_801AA528, 100, NULL);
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
        func_800C3BE0(D_801B68B0);
        func_800BB084(D_801B6B40);
    }
    D_801DFB70 = D_801B6B40;
    D_801E0638 = D_801DFB70;
    D_801DFB70 += EFFECT_BANK_SIZE;
    D_801E0640 = D_801DFB70;
    D_801E063C = D_801DFB70;
    D_801DFB70 += EFFECT_BANK_SIZE;
    D_801E0644 = D_801DFB70;
    func_800B2A00(&D_801E0890, D_801E0730, 88, 4);
    func_800B2A00(&D_801E0960, D_801E08A0, 60, 3);
    func_800B2A00(&g_effectChildPool, D_801DFE30, 676, 3);
    func_800B2A00(&D_801E1050, D_801E0970, 88, 20);
    func_800B2A00(&D_801DFE00, D_801DFB80, 64, 10);
    return &D_801E0720;
}
