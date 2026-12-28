/**
 * @file effect_032.c
 * @brief Protect
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_032.h"
#include "effect/effect_032_299C.h"
#include "effect/effect_032_2FC0.h"

#define EFFECT_BANK_SIZE 0xB800

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D2240 = 0;
    D_801D2244 = 0;
    func_800B2A00(&D_801D25E0, D_801D2510, 100, 2);
    entity = effectSpawnTask(&D_801D25E0, func_801A3BD4, 100, NULL);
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
        func_800C3BE0(D_801A86DC);
        func_800BB084(D_801A90C8);
    }
    D_801D2250 = D_801A90C8;
    D_801D24F8 = D_801D2250;
    D_801D2250 += EFFECT_BANK_SIZE;
    D_801D2500 = D_801D2250;
    D_801D24FC = D_801D2250;
    D_801D2250 += EFFECT_BANK_SIZE;
    D_801D2504 = D_801D2250;
    func_800B2A00(&D_801D2750, D_801D25F0, 88, 4);
    func_800B2A00(&D_801D2820, D_801D2760, 60, 3);
    func_800B2A00(&D_801DC670, D_801D9440, 1284, 10);
    func_800B2A00(&D_801D9430, D_801D29F0, 136, 200);
    func_800B2A00(&D_801D24E0, D_801D2260, 64, 10);
    return &D_801D25E0;
}
