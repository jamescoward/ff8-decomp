/**
 * @file effect_097.c
 * @brief ChocoFire
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_097_97A0.h"
#include "effect/effect_097.h"
#include "effect.h"
#include "effect/effect_097_A944.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"

#define EFFECT_BANK_SIZE 4096

#define D_801CA9DC_ENTRY_SIZE 100

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801C9D6C = 0;
    D_801C9D70 = 0;
    func_800B2A00(&D_801CA9DC, D_801CA90C, D_801CA9DC_ENTRY_SIZE, 2);
    entity = effectSpawnTask(&D_801CA9DC, func_801A0148, D_801CA9DC_ENTRY_SIZE, NULL);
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
        func_800BB084(D_801A0D00);
    }
    D_801C9D7C = D_801A0D00;
    D_801CA8F4 = D_801C9D7C;
    D_801C9D7C += EFFECT_BANK_SIZE;
    D_801CA8FC = D_801C9D7C;
    D_801CA8F8 = D_801C9D7C;
    D_801C9D7C += EFFECT_BANK_SIZE;
    D_801CA900 = D_801C9D7C;
    func_800B2A00(&D_801CAB4C, D_801CA9EC, 88, 4);
    func_800B2A00(&D_801CA0BC, D_801C9FDC, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801CA0EC, sizeof(EffectDrawScript), 3);
    func_800B2A00(&D_801D013C, D_801CEC3C, sizeof(func_8019B8E8_task), 4);
    func_800B2A00(&D_801CEADC, D_801CBF1C, 112, 100);
    func_800B2A00(&D_801CEC2C, D_801CEAEC, sizeof(func_8019DFC4_arg0), 1);
    func_800B2A00(&D_801C9F6C, D_801C9F0C, 48, 2);
    return &D_801CA9DC;
}

s32 func_80190250(s16 arg0) {
    s32 changed = 0;

    if (D_801A053C->unk44 == D_801A053C->unk40 && D_801A053C->unk44 == arg0 - 1) {
        D_801A053C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_80190294(EffectEntity *entity) {
    D_801A053C->unk46++;
    if (D_801A053C->unk40 != D_801A053C->unk42) {
        D_801A053C->unk40 = D_801A053C->unk42;
        D_801A053C->unk46 = 0;
        func_8019FB7C(entity);
    }
    if (D_801A053C->unk42 != D_801A053C->unk44) {
        D_801A053C->unk42 = D_801A053C->unk44;
        func_8019FB74(entity);
    }
}

s32 func_80190318(s16 arg0) {
    return D_801A053C->unk40 >= arg0;
}

s32 func_80190338(s16 arg0) {
    return D_801A053C->unk42 >= arg0;
}
