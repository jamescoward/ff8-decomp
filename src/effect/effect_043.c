/**
 * @file effect_043.c
 * @brief Melting Bubble
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_043.h"
#include "effect/effect_043_92C4.h"

#define EFFECT_BANK_SIZE 0xA000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D880C = 0;
    D_801D8810 = 0;
    func_800B2A00(&D_801D912C, D_801D905C, 100, 2);
    entity = effectSpawnTask(&D_801D912C, func_801A97E4, 100, NULL);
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
        func_800C3BE0(D_801AF6C4);
        func_800BB084(D_801AF7EC);
    }
    D_801D881C = D_801AF7EC;
    D_801D9044 = D_801D881C;
    D_801D881C += EFFECT_BANK_SIZE;
    D_801D904C = D_801D881C;
    D_801D9048 = D_801D881C;
    D_801D881C += EFFECT_BANK_SIZE;
    D_801D9050 = D_801D881C;
    func_800B2A00(&D_801D929C, D_801D913C, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801D883C, 676, 3);
    return &D_801D912C;
}
