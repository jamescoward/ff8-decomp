/**
 * @file effect_004.c
 * @brief Double
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "effect/lib/entity.h"
#include "effect/effect_004_3A14.h"
#include "effect/effect_004.h"

#define EFFECT_BANK_SIZE 0x6000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;
    u8 slot = arg0->anims->parts->half[0].unk0;

    func_800B2A00(&D_801C9944, D_801C9874, 0x64, 2);
    entity = effectSpawnTask(&D_801C9944, func_801A5748, 0x64, NULL);
    entity->animSet = arg0;
    entity->unk02D = slot;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A82A4);
        func_800BB084(D_801A88D4);
    }
    D_801C9868 = D_801A88D4;
    D_801C986C = D_801A88D4 + EFFECT_BANK_SIZE;
    func_800B2A00(&D_801C9AC4, D_801C9954, 0x5C, 4);
    func_800B2A00(&D_801CA4D4, D_801C9AD4, 0x40, 40);
    func_800B2A00(&D_801CF624, D_801CA4E4, 0x68, 200);
    func_800B2A00(&D_801D4A94, D_801CF634, 0x6C, 200);
    func_800B2A00(&D_801C9854, D_801C9714, 0x50, 4);
    return &D_801C9944;
}
