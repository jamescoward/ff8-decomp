/**
 * @file effect_013.c
 * @brief Dark Mist/Poison Mist
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "effect/lib/entity.h"
#include "effect/effect_013.h"
#include "effect/effect_013_4AD4.h"

#define EFFECT_BANK_SIZE 0x4000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;
    u8 slot;

    slot = arg0->anims->parts->half[0].unk0;
    func_800B2A00(&D_801D3810, D_801D3740, 100, 2);
    entity = effectSpawnTask(&D_801D3810, func_801A6A20, 100, NULL);
    entity->animSet = arg0;
    entity->unk02D = slot;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    func_800C3BE0(D_801AADE0);
    func_800BB084(D_801AAEB0);
    D_801D3738 = D_801AAEB0;
    D_801D373C = D_801AAEB0 + EFFECT_BANK_SIZE;
    func_800B2A00(&D_801D3980, D_801D3820, 88, 4);
    func_800B2A00(&D_801D3D50, D_801D3990, 48, 20);
    func_800B2A00(&D_801D4C60, D_801D3D60, 96, 40);
    func_800B2A00(&D_801D8960, D_801D4C70, 104, 150);
    return &D_801D3810;
}
