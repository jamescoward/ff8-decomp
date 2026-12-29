/**
 * @file effect_031.c
 * @brief Heartbreak
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_031.h"
#include "effect/effect_031_1BA8.h"
#include "effect/effect_031_B7D0.h"

#define EFFECT_BANK_SIZE 0xD000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801EB130 = 0;
    D_801EB134 = 0;
    func_800B2A00(&D_801EBCF0, D_801EBC20, 100, 2);
    entity = effectSpawnTask(&D_801EBCF0, func_801ACF18, 100, NULL);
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
        func_800C3BE0(D_801C25B8);
        func_800BB084(D_801C26E0);
    }
    D_801EB140 = D_801C26E0;
    D_801EBC08 = D_801EB140;
    D_801EB140 += EFFECT_BANK_SIZE;
    D_801EBC10 = D_801EB140;
    D_801EBC0C = D_801EB140;
    D_801EB140 += EFFECT_BANK_SIZE;
    D_801EBC14 = D_801EB140;
    func_800B2A00(&D_801EBE60, D_801EBD00, 88, 4);
    func_800B2A00(&D_801EBF30, D_801EBE70, 60, 3);
    func_800B2A00(&g_effectChildPool, D_801EB400, 676, 3);
    func_800B2A00(&D_801F0840, D_801EF760, 432, 10);
    func_800B2A00(&D_801EF750, D_801EC550, 128, 100);
    func_800B2A00(&D_801EB3D0, D_801EB150, 64, 10);
    return &D_801EBCF0;
}
