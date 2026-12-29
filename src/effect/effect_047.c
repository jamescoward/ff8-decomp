/**
 * @file effect_047.c
 * @brief Curse
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_047_B668.h"
#include "effect/effect_047.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_047_C808.h"

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047", func_801A0000);

s32 func_801A025C(s16 arg0) {
    s32 changed = 0;

    if (D_801AFD8C->unk44 == D_801AFD8C->unk40 && D_801AFD8C->unk44 == arg0 - 1) {
        D_801AFD8C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02A0(EffectEntity *entity) {
    D_801AFD8C->unk46++;
    if (D_801AFD8C->unk40 != D_801AFD8C->unk42) {
        D_801AFD8C->unk40 = D_801AFD8C->unk42;
        D_801AFD8C->unk46 = 0;
        func_801AF4C8(entity);
    }
    if (D_801AFD8C->unk42 != D_801AFD8C->unk44) {
        D_801AFD8C->unk42 = D_801AFD8C->unk44;
        func_801AF4C0(entity);
    }
}

s32 func_801A0324(s16 arg0) {
    return D_801AFD8C->unk40 >= arg0;
}

s32 func_801A0344(s16 arg0) {
    return D_801AFD8C->unk42 >= arg0;
}

void func_801A0364(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A0398(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03D8(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0438(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0494(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A04FC(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0560(void) {
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05C0(void) {
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A061C(s16 arg0) {
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A068C(s16 arg0) {
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06F8(s16 arg0) {
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0768(s16 arg0) {
    D_801AFD8C_Struct *state = D_801AFD8C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
