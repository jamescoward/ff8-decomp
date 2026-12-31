/**
 * @file effect_087.c
 * @brief Angelo Strike
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_087_12D2C.h"
#include "effect/effect_087_13FF8.h"
#include "effect/effect_087_DB98.h"
#include "effect/effect_087.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_087_ED38.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/lib/entity.h"
#include "effect/effect_087_1F20.h"
#include "effect/effect_087_5150.h"
#include "effect/effect_087_9434.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"

#define EFFECT_BANK_SIZE 0xA000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801E979C = 0;
    D_801E97A0 = 0;
    func_800B2A00(&D_801EA93C, D_801EA86C, 100, 2);
    entity = effectSpawnTask(&D_801EA93C, func_801B650C, 100, NULL);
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
        func_800BB084(D_801BA1A0);
    }
    D_801E97AC = D_801BA1A0;
    D_801EA854 = D_801E97AC;
    D_801E97AC += EFFECT_BANK_SIZE;
    D_801EA85C = D_801E97AC;
    D_801EA858 = D_801E97AC;
    D_801E97AC += EFFECT_BANK_SIZE;
    D_801EA860 = D_801E97AC;
    func_800B2A00(&D_801EAAAC, D_801EA94C, 88, 4);
    func_800B2A00(&D_801E9AEC, D_801E9A0C, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801E9DAC, 676, 4);
    func_800B2A00(&D_801F0A9C, D_801EFC6C, 604, 6);
    func_800B2A00(&D_801ECB3C, D_801EAF1C, 144, 50);
    func_800B2A00(&D_801EFACC, D_801ECB4C, 152, 80);
    func_800B2A00(&D_801E9D7C, D_801E9AFC, 64, 10);
    func_800B2A00(&D_801EFC5C, D_801EFADC, 376, 1);
    func_800B2A00(&D_801E999C, D_801E993C, 48, 2);
    return &D_801EA93C;
}

s32 func_801A028C(s16 arg0) {
    s32 changed = 0;

    if (D_801B6958->unk44 == D_801B6958->unk40 && D_801B6958->unk44 == arg0 - 1) {
        D_801B6958->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02D0(EffectEntity *entity) {
    D_801B6958->unk46++;
    if (D_801B6958->unk40 != D_801B6958->unk42) {
        D_801B6958->unk40 = D_801B6958->unk42;
        D_801B6958->unk46 = 0;
        func_801B606C(entity);
    }
    if (D_801B6958->unk42 != D_801B6958->unk44) {
        D_801B6958->unk42 = D_801B6958->unk44;
        func_801B6064(entity);
    }
}

s32 func_801A0354(s16 arg0) {
    return D_801B6958->unk40 >= arg0;
}

s32 func_801A0374(s16 arg0) {
    return D_801B6958->unk42 >= arg0;
}

void func_801A0394(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A03C8(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A0408(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801B6958_Struct *state = D_801B6958;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0468(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801B6958_Struct *state = D_801B6958;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A04C4(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801B6958_Struct *state = D_801B6958;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A052C(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801B6958_Struct *state = D_801B6958;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0590(void) {
    D_801B6958_Struct *state = D_801B6958;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05F0(void) {
    D_801B6958_Struct *state = D_801B6958;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A064C(s16 arg0) {
    D_801B6958_Struct *state = D_801B6958;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06BC(s16 arg0) {
    D_801B6958_Struct *state = D_801B6958;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0728(s16 arg0) {
    D_801B6958_Struct *state = D_801B6958;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0798(s16 arg0) {
    D_801B6958_Struct *state = D_801B6958;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
