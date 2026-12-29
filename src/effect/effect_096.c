/**
 * @file effect_096.c
 * @brief Moogle Dance
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_096_9C10.h"
#include "effect/effect_096.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_096_ADB4.h"

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096", func_80190000);

s32 func_8019026C(s16 arg0) {
    s32 changed = 0;

    if (D_801A088C->unk44 == D_801A088C->unk40 && D_801A088C->unk44 == arg0 - 1) {
        D_801A088C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801902B0(EffectEntity *entity) {
    D_801A088C->unk46++;
    if (D_801A088C->unk40 != D_801A088C->unk42) {
        D_801A088C->unk40 = D_801A088C->unk42;
        D_801A088C->unk46 = 0;
        func_8019FF08(entity);
    }
    if (D_801A088C->unk42 != D_801A088C->unk44) {
        D_801A088C->unk42 = D_801A088C->unk44;
        func_8019FF00(entity);
    }
}

s32 func_80190334(s16 arg0) {
    return D_801A088C->unk40 >= arg0;
}

s32 func_80190354(s16 arg0) {
    return D_801A088C->unk42 >= arg0;
}

void func_80190374(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801903A8(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801903E8(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801A088C_Struct *state = D_801A088C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_80190448(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801A088C_Struct *state = D_801A088C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801904A4(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801A088C_Struct *state = D_801A088C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_8019050C(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801A088C_Struct *state = D_801A088C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190570(void) {
    D_801A088C_Struct *state = D_801A088C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801905D0(void) {
    D_801A088C_Struct *state = D_801A088C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_8019062C(s16 arg0) {
    D_801A088C_Struct *state = D_801A088C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_8019069C(s16 arg0) {
    D_801A088C_Struct *state = D_801A088C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190708(s16 arg0) {
    D_801A088C_Struct *state = D_801A088C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80190778(s16 arg0) {
    D_801A088C_Struct *state = D_801A088C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
