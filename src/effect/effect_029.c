/**
 * @file effect_029.c
 * @brief Wind Blast
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "effect/effect_029_7FF0.h"

#define EFFECT_BANK_SIZE 0x8000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D144C = 0;
    D_801D1450 = 0;
    func_800B2A00(&D_801D1D6C, D_801D1C9C, 100, 2);
    entity = effectSpawnTask(&D_801D1D6C, func_801A856C, 100, NULL);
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
        func_800C3BE0(D_801A8918);
        func_800BB084(D_801A8A2C);
    }
    D_801D145C = D_801A8A2C;
    D_801D1C84 = D_801D145C;
    D_801D145C += EFFECT_BANK_SIZE;
    D_801D1C8C = D_801D145C;
    D_801D1C88 = D_801D145C;
    D_801D145C += EFFECT_BANK_SIZE;
    D_801D1C90 = D_801D145C;
    func_800B2A00(&D_801D1EDC, D_801D1D7C, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801D147C, 676, 3);
    return &D_801D1D6C;
}
