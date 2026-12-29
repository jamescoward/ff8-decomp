/**
 * @file effect_041.c
 * @brief Dribble
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/lib/entity.h"
#include "effect/effect_041.h"
#include "effect/effect_041_8E60.h"
#include "effect/effect_041_96A4.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"
#include "battle.h"

#define EFFECT_BANK_SIZE 0x5000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801DA23C = 0;
    D_801DA240 = 0;
    func_800B2A00(&D_801DAB5C, D_801DAA8C, 100, 2);
    entity = effectSpawnTask(&D_801DAB5C, func_801ABCDC, 100, NULL);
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
        func_800C3BE0(D_801B0DFC);
        func_800BB084(D_801B10C4);
    }
    D_801DA24C = D_801B10C4;
    D_801DAA74 = D_801DA24C;
    D_801DA24C += EFFECT_BANK_SIZE;
    D_801DAA7C = D_801DA24C;
    D_801DAA78 = D_801DA24C;
    D_801DA24C += EFFECT_BANK_SIZE;
    D_801DAA80 = D_801DA24C;
    func_800B2A00(&D_801DACCC, D_801DAB6C, 88, 4);
    func_800B2A00(&g_effectChildPool, D_801DA26C, 676, 3);
    func_800B2A00(&D_801DBE0C, D_801DACDC, 220, 20);
    return &D_801DAB5C;
}
