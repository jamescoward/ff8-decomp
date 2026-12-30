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

INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095", func_80190000);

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
