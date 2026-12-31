/**
 * @file effect_100.c
 * @brief ChocoBocle
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_100_B938.h"
#include "effect/effect_100.h"
#include "effect.h"
#include "effect/effect_100_CADC.h"
#include "effect/effect_100_138BC.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"

#define EFFECT_BANK_SIZE 4096

#define D_801CF280_ENTRY_SIZE 100

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801CE0E0 = 0;
    D_801CE0E4 = 0;
    func_800B2A00(&D_801CF280, D_801CF1B0, D_801CF280_ENTRY_SIZE, 2);
    entity = effectSpawnTask(&D_801CF280, func_801A4010, D_801CF280_ENTRY_SIZE, NULL);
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
        func_800BB084(D_801A4EA8);
    }
    D_801CE0F0 = D_801A4EA8;
    D_801CF198 = D_801CE0F0;
    D_801CE0F0 += EFFECT_BANK_SIZE;
    D_801CF1A0 = D_801CE0F0;
    D_801CF19C = D_801CE0F0;
    D_801CE0F0 += EFFECT_BANK_SIZE;
    D_801CF1A4 = D_801CE0F0;
    func_800B2A00(&D_801CF3F0, D_801CF290, 88, 4);
    func_800B2A00(&D_801CE430, D_801CE350, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801CE6F0, sizeof(EffectDrawScript), 4);
    func_800B2A00(&D_801D4F10, D_801D3A10, 0x540, 4);
    func_800B2A00(&D_801D30E0, D_801D0520, 112, 100);
    func_800B2A00(&D_801D3770, D_801D30F0, 0xD0, 8);
    func_800B2A00(&D_801CE6C0, D_801CE440, 64, 10);
    func_800B2A00(&D_801D3A00, D_801D3780, 0x140, 2);
    func_800B2A00(&D_801CE2E0, D_801CE280, 48, 2);
    return &D_801CF280;
}

s32 func_80190288(s16 arg0) {
    s32 changed = 0;

    if (D_801A44D0->unk44 == D_801A44D0->unk40 && D_801A44D0->unk44 == arg0 - 1) {
        D_801A44D0->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801902CC(EffectEntity *entity) {
    D_801A44D0->unk46++;
    if (D_801A44D0->unk40 != D_801A44D0->unk42) {
        D_801A44D0->unk40 = D_801A44D0->unk42;
        D_801A44D0->unk46 = 0;
        func_801A38BC(entity);
    }
    if (D_801A44D0->unk42 != D_801A44D0->unk44) {
        D_801A44D0->unk42 = D_801A44D0->unk44;
        func_801A38B4(entity);
    }
}

s32 func_80190350(s16 arg0) {
    return D_801A44D0->unk40 >= arg0;
}

s32 func_80190370(s16 arg0) {
    return D_801A44D0->unk42 >= arg0;
}
