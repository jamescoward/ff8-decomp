/**
 * @file effect_005.c
 * @brief Phoenix Down
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "effect/lib/entity.h"
#include "effect/effect_005.h"
#include "effect/effect_005_10C8.h"
#include "effect/effect_005_1880.h"

#define EFFECT_BANK_SIZE 0x2000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;
    u8 slot;

    slot = arg0->anims->parts->half[0].unk0;
    func_800B2A00(&D_801C3EA8, D_801C3DD8, 0x64, 2);
    entity = effectSpawnTask(&D_801C3EA8, func_801A2890, 0x64, NULL);
    entity->animSet = arg0;
    entity->pc = 0;
    entity->unk02D = slot;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    func_800BB084(D_801A3198);
    D_801C3DD0 = D_801A3198;
    D_801C3DD4 = D_801A3198 + EFFECT_BANK_SIZE;
    func_800B2A00(&D_801C4048, D_801C3EB8, 0x64, 4);
    func_800B2A00(&D_801C7898, D_801C4058, 0x30, 300);
    func_800B2A00(&D_801CFBE8, D_801C78A8, 0x70, 300);
    func_800B2A00(&D_801D1FE8, D_801CFBF8, sizeof(EffectSpark), 100);
    return &D_801C3EA8;
}

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005", func_801A013C);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005", func_801A028C);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005", func_801A0338);

void func_801A0358(void) {
}

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005", func_801A0360);

INCLUDE_ASM("asm/ovl/effect_005/nonmatchings/effect_005", func_801A045C);
