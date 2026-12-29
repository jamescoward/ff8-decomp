/**
 * @file effect_087.c
 * @brief Angelo Strike
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_087_DB98.h"
#include "effect/effect_087.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_087_ED38.h"

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087", func_801A0000);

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
