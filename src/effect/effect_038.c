/**
 * @file effect_038.c
 * @brief Quake
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "effect/lib/entity.h"
#include "effect/effect_038.h"
#include "effect/effect_038_335C.h"
#include "effect/effect_038_67C0.h"

#define EFFECT_BANK_SIZE 0x14000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;
    u8 slot;

    slot = arg0->anims->parts->half[0].unk0;
    func_800B2A00(&D_801AB4A4, D_801AB3D4, 100, 2);
    entity = effectSpawnTask(&D_801AB4A4, func_801A9D50, 100, NULL);
    entity->animSet = arg0;
    entity->unk02D = slot;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    func_800C3BE0(D_801AAA7C);
    func_800BB084(D_801B1940);
    D_801AB3B4 = D_801B1940;
    D_801AB3BC = D_801AB3B4;
    D_801AB3B4 += EFFECT_BANK_SIZE;
    D_801AB3C0 = D_801AB3B4;
    D_801AB3B4 += EFFECT_BANK_SIZE;
    D_801B177C = (D_801B177C_entry *)D_801AB3B4;
    D_801B1780 = (D_801B1780_entry *)(D_801B177C + D_801B177C_COUNT);
    D_801AB3C4 = (u8 *)(D_801B1780 + D_801B1780_COUNT);
    func_800B2A00(&D_801AB614, D_801AB4B4, 88, 4);
    func_800B2A00(&D_801AB834, D_801AB624, 52, 10);
    func_800B2A00(&D_801AFB74, D_801AB844, sizeof(func_801A7644_task), 100);
    func_800B2A00(&D_801B1704, D_801AFB84, sizeof(func_801A6CFC_task), 40);
    return &D_801AB4A4;
}
