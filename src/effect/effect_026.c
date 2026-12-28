/**
 * @file effect_026.c
 * @brief Clash
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "effect/lib/entity.h"
#include "effect/effect_026.h"
#include "effect/effect_026_3978.h"

#define EFFECT_BANK_SIZE 0xC000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;
    u8 slot;

    slot = arg0->anims->parts->half[0].unk0;
    func_800B2A00(&D_801C7D74, D_801C7CA4, 100, 2);
    entity = effectSpawnTask(&D_801C7D74, func_801A5C9C, 100, NULL);
    entity->animSet = arg0;
    entity->unk02D = slot;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    func_800BB084(D_801A7034);
    D_801C7C9C = D_801A7034;
    D_801C7CA0 = D_801A7034 + EFFECT_BANK_SIZE;
    func_800B2A00(&D_801C7EE4, D_801C7D84, 88, 4);
    func_800B2A00(&D_801C96F4, D_801C7EF4, 96, 64);
    func_800B2A00(&D_801D1A44, D_801C9704, 112, 300);
    func_800B2A00(&D_801D4484, D_801D1A54, 108, 100);
    func_800B2A00(&D_801D4514, D_801D4494, 60, 2);
    return &D_801C7D74;
}
