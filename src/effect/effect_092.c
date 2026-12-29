/**
 * @file effect_092.c
 * @brief Angelo Search
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_092.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_092_1EF4.h"
#include "effect/effect_092_7864.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"

#define EFFECT_BANK_SIZE 0x8000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D9330 = 0;
    D_801D9334 = 0;
    func_800B2A00(&D_801D9820, D_801D9750, 100, 2);
    entity = effectSpawnTask(&D_801D9820, func_801AA494, 100, NULL);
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
        func_800C3BE0(D_801AAB54);
        func_800BB084(D_801AADCC);
    }
    D_801D9340 = D_801AADCC;
    D_801D9738 = D_801D9340;
    D_801D9340 += EFFECT_BANK_SIZE;
    D_801D9740 = D_801D9340;
    D_801D973C = D_801D9340;
    D_801D9340 += EFFECT_BANK_SIZE;
    D_801D9744 = D_801D9340;
    func_800B2A00(&D_801D9990, D_801D9830, 88, 4);
    func_800B2A00(&D_801D9490, D_801D93B0, 72, 3);
    func_800B2A00(&D_801DD490, D_801DD190, 380, 2);
    func_800B2A00(&D_801DBA20, D_801DA3A0, 144, 40);
    func_800B2A00(&D_801DD010, D_801DBA30, 140, 40);
    func_800B2A00(&D_801D9720, D_801D94A0, 64, 10);
    func_800B2A00(&D_801DD180, D_801DD020, 340, 1);
    return &D_801D9820;
}

s32 func_801A0260(s16 arg0) {
    s32 changed = 0;

    if (D_801AA7A0->unk44 == D_801AA7A0->unk40 && D_801AA7A0->unk44 == arg0 - 1) {
        D_801AA7A0->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02A4(EffectEntity *entity) {
    D_801AA7A0->unk46++;
    if (D_801AA7A0->unk40 != D_801AA7A0->unk42) {
        D_801AA7A0->unk40 = D_801AA7A0->unk42;
        D_801AA7A0->unk46 = 0;
        func_801AA060(entity);
    }
    if (D_801AA7A0->unk42 != D_801AA7A0->unk44) {
        D_801AA7A0->unk42 = D_801AA7A0->unk44;
        func_801AA058(entity);
    }
}

s32 func_801A0328(s16 arg0) {
    return D_801AA7A0->unk40 >= arg0;
}

s32 func_801A0348(s16 arg0) {
    return D_801AA7A0->unk42 >= arg0;
}

void func_801A0368(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A039C(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03DC(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801AA7A0_Struct *state = D_801AA7A0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A043C(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801AA7A0_Struct *state = D_801AA7A0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0498(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801AA7A0_Struct *state = D_801AA7A0;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0500(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801AA7A0_Struct *state = D_801AA7A0;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0564(void) {
    D_801AA7A0_Struct *state = D_801AA7A0;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05C4(void) {
    D_801AA7A0_Struct *state = D_801AA7A0;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0620(s16 arg0) {
    D_801AA7A0_Struct *state = D_801AA7A0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0690(s16 arg0) {
    D_801AA7A0_Struct *state = D_801AA7A0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06FC(s16 arg0) {
    D_801AA7A0_Struct *state = D_801AA7A0;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A076C(s16 arg0) {
    D_801AA7A0_Struct *state = D_801AA7A0;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
