/**
 * @file effect_040.c
 * @brief Scan
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "effect/lib/entity.h"
#include "effect/effect_040_382C.h"

extern func_800B2A84_List D_801DAD88;
extern u8 D_801AD298[];
extern u8 D_801DACB8[];
extern u8 D_801DAD98[];
extern u8 D_801DAF08[];
extern u8 D_801DB878[];
extern u8 D_801DDAE8[];

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    u8 slot = arg0->anims->parts->half[0].unk0;
    EffectEntity *entity;

    func_800B2A00(&D_801DAD88, D_801DACB8, 0x64, 2);
    entity = effectSpawnTask(&D_801DAD88, func_801A985C, 0x64, NULL);
    entity->animSet = arg0;
    entity->unk02D = slot;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800BB084(D_801AD298);
    }
    D_801DACA4 = D_801AD298;
    D_801DACA8 = D_801AD298 + 0x4000;
    func_800B2A00(&D_801DAEF8, D_801DAD98, 0x58, 4);
    func_800B2A00(&D_801DB868, D_801DAF08, 0x78, 20);
    func_800B2A00(&D_801DDAD8, D_801DB878, 0x58, 100);
    func_800B2A00(&D_801DE358, D_801DDAE8, 0x6C, 20);
    return &D_801DAD88;
}
