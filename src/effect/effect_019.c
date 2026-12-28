/**
 * @file effect_019.c
 * @brief Raldo Ball
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_019_C118.h"
#include "effect/effect_019.h"
#include "character.h"
#include "battle/bc_object11.h"
#include "effect/effect_019_1C38.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"

#define EFFECT_BANK_SIZE 0x4000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D8840 = 0;
    D_801D8844 = 0;
    func_800B2A00(&D_801D9010, D_801D8F40, 100, 2);
    entity = effectSpawnTask(&D_801D9010, func_801AEF1C, 100, NULL);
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
        func_800C3BE0(D_801AF5A0);
        func_800BB084(D_801AF80C);
    }
    D_801D8850 = D_801AF80C;
    D_801D8F28 = D_801D8850;
    D_801D8850 += EFFECT_BANK_SIZE;
    D_801D8F30 = D_801D8850;
    D_801D8F2C = D_801D8850;
    D_801D8850 += EFFECT_BANK_SIZE;
    D_801D8F34 = D_801D8850;
    func_800B2A00(&D_801D9180, D_801D9020, 88, 4);
    func_800B2A00(&D_801D89A0, D_801D88C0, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801D8C60, 676, 1);
    func_800B2A00(&D_801DB580, D_801D9190, 184, 50);
    func_800B2A00(&D_801D8C30, D_801D89B0, 64, 10);
    return &D_801D9010;
}

s32 func_801A0224(s16 arg0) {
    s32 changed = 0;

    if (D_801AF23C->unk44 == D_801AF23C->unk40 && D_801AF23C->unk44 == arg0 - 1) {
        D_801AF23C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A0268(EffectEntity *entity) {
    D_801AF23C->unk46++;
    if (D_801AF23C->unk40 != D_801AF23C->unk42) {
        D_801AF23C->unk40 = D_801AF23C->unk42;
        D_801AF23C->unk46 = 0;
        func_801AEA30(entity);
    }
    if (D_801AF23C->unk42 != D_801AF23C->unk44) {
        D_801AF23C->unk42 = D_801AF23C->unk44;
        func_801AEA28(entity);
    }
}

s32 func_801A02EC(s16 arg0) {
    return D_801AF23C->unk40 >= arg0;
}

s32 func_801A030C(s16 arg0) {
    return D_801AF23C->unk42 >= arg0;
}

void func_801A032C(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A0360(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03A0(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801AF23C_Struct *state = D_801AF23C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0400(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801AF23C_Struct *state = D_801AF23C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A045C(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801AF23C_Struct *state = D_801AF23C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A04C4(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801AF23C_Struct *state = D_801AF23C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0528(void) {
    D_801AF23C_Struct *state = D_801AF23C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0588(void) {
    D_801AF23C_Struct *state = D_801AF23C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05E4(s16 arg0) {
    D_801AF23C_Struct *state = D_801AF23C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0654(s16 arg0) {
    D_801AF23C_Struct *state = D_801AF23C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06C0(s16 arg0) {
    D_801AF23C_Struct *state = D_801AF23C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0730(s16 arg0) {
    D_801AF23C_Struct *state = D_801AF23C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
