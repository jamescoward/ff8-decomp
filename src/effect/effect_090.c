/**
 * @file effect_090.c
 * @brief Tonberry Summon (Chef's Knife)
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_090.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_090_6E64.h"
#include "effect/effect_090_D1E8.h"
#include "effect/lib/entity.h"

#define EFFECT_BANK_SIZE 0x6000

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801A5CB0 = 0;
    D_801A5CB4 = 0;
    func_800B2A00(&D_801A6108, D_801A6038, 100, 2);
    entity = effectSpawnTask(&D_801A6108, func_8019D70C, 100, NULL);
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
        func_800BB084(D_801CEDC0);
        func_800BB084(D_801DF1E0);
        func_800BB084(D_801E7600);
    }
    D_801A5CC0 = D_801CEDC0;
    D_801A6020 = D_801A5CC0;
    D_801A5CC0 += EFFECT_BANK_SIZE;
    D_801A6028 = D_801A5CC0;
    D_801A6024 = D_801A5CC0;
    D_801A5CC0 += EFFECT_BANK_SIZE;
    D_801A602C = D_801A5CC0;
    func_800B2A00(&D_801A6278, D_801A6118, 88, 4);
    func_800B2A00(&D_801A5FF8, D_801A5F18, 72, 3);
    func_800B2A00(&D_801ABA98, D_801AB058, sizeof(func_80197DD0_task), 2);
    func_800B2A00(&D_801AAEE8, D_801A7E78, 124, 100);
    func_800B2A00(&D_801AB048, D_801AAEF8, sizeof(func_8019A568_arg0), 1);
    func_800B2A00(&D_801A5EA8, D_801A5E48, 48, 2);
    return &D_801A6108;
}

s32 func_8019024C(s16 arg0) {
    s32 changed = 0;

    if (D_8019DADC->unk44 == D_8019DADC->unk40 && D_8019DADC->unk44 == arg0 - 1) {
        D_8019DADC->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_80190290(EffectEntity *entity) {
    D_8019DADC->unk46++;
    if (D_8019DADC->unk40 != D_8019DADC->unk42) {
        D_8019DADC->unk40 = D_8019DADC->unk42;
        D_8019DADC->unk46 = 0;
        func_8019D1E8(entity);
    }
    if (D_8019DADC->unk42 != D_8019DADC->unk44) {
        D_8019DADC->unk42 = D_8019DADC->unk44;
        func_8019D1E0(entity);
    }
}

s32 func_80190314(s16 arg0) {
    return D_8019DADC->unk40 >= arg0;
}

s32 func_80190334(s16 arg0) {
    return D_8019DADC->unk42 >= arg0;
}

void func_80190354(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_80190388(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801903C8(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_8019DADC_Struct *state = D_8019DADC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_80190428(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_8019DADC_Struct *state = D_8019DADC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_80190484(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_8019DADC_Struct *state = D_8019DADC;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801904EC(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_8019DADC_Struct *state = D_8019DADC;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190550(void) {
    D_8019DADC_Struct *state = D_8019DADC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801905B0(void) {
    D_8019DADC_Struct *state = D_8019DADC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_8019060C(s16 arg0) {
    D_8019DADC_Struct *state = D_8019DADC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_8019067C(s16 arg0) {
    D_8019DADC_Struct *state = D_8019DADC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801906E8(s16 arg0) {
    D_8019DADC_Struct *state = D_8019DADC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190758(s16 arg0) {
    D_8019DADC_Struct *state = D_8019DADC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
