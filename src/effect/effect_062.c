/**
 * @file effect_062.c
 * @brief Devour
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "effect/effect_062.h"
#include "effect/effect_062_18EC.h"
#include "effect/lib/common.h"
#include "effect/lib/entity.h"

#define EFFECT_BANK_SIZE 0x6000

extern s32 D_801FC494;
extern s32 D_801FC498;
extern u8 *D_801FC4A4;
extern u8 D_801A4044[];
extern u8 D_801A47F4[];
extern func_800B2A84_List D_801FC594;
extern u8 D_801FC4C4[];
extern u8 D_801FC5A4[];
extern u8 D_801FC714[];

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801FC494 = 0;
    D_801FC498 = 0;
    func_800B2A00(&D_801FC594, D_801FC4C4, 100, 2);
    entity = effectSpawnTask(&D_801FC594, func_801A2C48, 100, NULL);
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
        func_800C3BE0(D_801A4044);
        func_800BB084(D_801A47F4);
    }
    D_801FC4A4 = D_801A47F4;
    D_801FC4B0 = D_801FC4A4;
    D_801FC4A4 += EFFECT_BANK_SIZE;
    D_801FC4B8 = D_801FC4A4;
    D_801FC4B4 = D_801FC4A4;
    D_801FC4A4 += EFFECT_BANK_SIZE;
    D_801FC4BC = D_801FC4A4;
    func_800B2A00(&D_801FC704, D_801FC5A4, 88, 4);
    func_800B2A00(&D_801FCA64, D_801FC714, 84, 10);
    return &D_801FC594;
}
