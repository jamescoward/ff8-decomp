/**
 * @file effect_095.c
 * @brief Siren Summon (Silent Voice)
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_095_B568.h"
#include "effect/effect_095.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_095_C708.h"
#include "effect/effect_095_18058.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"

#define EFFECT_BANK_SIZE 0xC00

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801C3720 = 0;
    D_801C3724 = 0;
    func_800B2A00(&D_801C5BC0, D_801C5AF0, 100, 2);
    entity = effectSpawnTask(&D_801C5BC0, func_801A8AF8, 100, NULL);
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
        func_800BB084(D_801A9EE0);
    }
    D_801C3730 = D_801A9EE0;
    D_801C5AD8 = D_801C3730;
    D_801C3730 += EFFECT_BANK_SIZE;
    D_801C5AE0 = D_801C3730;
    D_801C5ADC = D_801C3730;
    D_801C3730 += EFFECT_BANK_SIZE;
    D_801C5AE4 = D_801C3730;
    func_800B2A00(&D_801C5D30, D_801C5BD0, 88, 4);
    func_800B2A00(&D_801C3A70, D_801C3990, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801C4050, sizeof(EffectDrawScript), 10);
    func_800B2A00(&D_801D33B0, D_801D0A10, 0x534, 8);
    func_800B2A00(&D_801CF130, D_801C90F0, 224, 110);
    func_800B2A00(&D_801D08B0, D_801CF140, 100, 60);
    func_800B2A00(&D_801C3D00, D_801C3A80, 64, 10);
    func_800B2A00(&D_801D0A00, D_801D08C0, sizeof(func_801A1788_arg0), 1);
    func_800B2A00(&D_801C3920, D_801C38C0, 48, 2);
    return &D_801C5BC0;
}

s32 func_80190288(s16 arg0) {
    s32 changed = 0;

    if (D_801A9128->unk44 == D_801A9128->unk40 && D_801A9128->unk44 == arg0 - 1) {
        D_801A9128->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801902CC(EffectEntity *entity) {
    D_801A9128->unk46++;
    if (D_801A9128->unk40 != D_801A9128->unk42) {
        D_801A9128->unk40 = D_801A9128->unk42;
        D_801A9128->unk46 = 0;
        func_801A8058(entity);
    }
    if (D_801A9128->unk42 != D_801A9128->unk44) {
        D_801A9128->unk42 = D_801A9128->unk44;
        func_801A8050(entity);
    }
}

s32 func_80190350(s16 arg0) {
    return D_801A9128->unk40 >= arg0;
}

s32 func_80190370(s16 arg0) {
    return D_801A9128->unk42 >= arg0;
}

void func_80190390(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801903C4(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_80190404(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801A9128_Struct *state = D_801A9128;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_80190464(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801A9128_Struct *state = D_801A9128;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801904C0(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801A9128_Struct *state = D_801A9128;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190528(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801A9128_Struct *state = D_801A9128;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_8019058C(void) {
    D_801A9128_Struct *state = D_801A9128;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801905EC(void) {
    D_801A9128_Struct *state = D_801A9128;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190648(s16 arg0) {
    D_801A9128_Struct *state = D_801A9128;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801906B8(s16 arg0) {
    D_801A9128_Struct *state = D_801A9128;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190724(s16 arg0) {
    D_801A9128_Struct *state = D_801A9128;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190794(s16 arg0) {
    D_801A9128_Struct *state = D_801A9128;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
