/**
 * @file effect_020.c
 * @brief NORG Pod Opening
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_020.h"
#include "effect/effect_020_2830.h"
#include "effect/effect_020_5704.h"

#define EFFECT_BANK_SIZE 0xA000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D0300 = 0;
    D_801D0304 = 0;
    func_800B2A00(&D_801D06A0, D_801D05D0, 100, 2);
    entity = effectSpawnTask(&D_801D06A0, func_801A6B90, 100, NULL);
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
        func_800C3BE0(D_801A71A8);
        func_800BB084(D_801A725C);
    }
    D_801D0310 = D_801A725C;
    D_801D05B8 = D_801D0310;
    D_801D0310 += EFFECT_BANK_SIZE;
    D_801D05C0 = D_801D0310;
    D_801D05BC = D_801D0310;
    D_801D0310 += EFFECT_BANK_SIZE;
    D_801D05C4 = D_801D0310;
    func_800B2A00(&D_801D0810, D_801D06B0, 88, 4);
    func_800B2A00(&D_801D1AE0, D_801D0820, 120, 40);
    func_800B2A00(&D_801D5650, D_801D1AF0, 152, 100);
    func_800B2A00(&D_801D05A0, D_801D0320, 64, 10);
    return &D_801D06A0;
}
