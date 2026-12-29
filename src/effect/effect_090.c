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

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090", func_80190000);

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
