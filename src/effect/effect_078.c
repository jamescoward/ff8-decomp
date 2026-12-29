/**
 * @file effect_078.c
 * @brief Mighty Guard
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/lib/entity.h"
#include "effect/effect_078.h"
#include "effect/effect_078_44FC.h"
#include "effect/effect_078_6924.h"
#include "effect/effect_078_9718.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"
#include "battle.h"

#define EFFECT_BANK_SIZE 0x9000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D3284 = 0;
    D_801D3288 = 0;
    func_800B2A00(&D_801D40E4, D_801D4014, 100, 2);
    entity = effectSpawnTask(&D_801D40E4, func_801AA36C, 100, NULL);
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
        func_800C3BE0(D_801AA7A8);
        func_800BB084(D_801AA864);
    }
    D_801D3294 = D_801AA864;
    D_801D3FFC = D_801D3294;
    D_801D3294 += EFFECT_BANK_SIZE;
    D_801D4004 = D_801D3294;
    D_801D4000 = D_801D3294;
    D_801D3294 += EFFECT_BANK_SIZE;
    D_801D4008 = D_801D3294;
    func_800B2A00(&D_801D4254, D_801D40F4, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801D3554, 676, 4);
    func_800B2A00(&D_801D3524, D_801D32A4, 64, 10);
    return &D_801D40E4;
}
