/**
 * @file effect_074.c
 * @brief LV?Death (Quistis)
 */
#include "common.h"
#include "effect/effect_074_BA54.h"
#include "character.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "effect/effect_074_C564.h"
#include "effect/effect_074_1EF4.h"
#include "effect/effect_074.h"

extern u8 D_801E43C0[];

extern u8 D_801E0D00[];

extern u8 D_801E0890[];

extern u8 D_801DFD20[];

extern func_800B2A84_List D_801DFD10;

extern u8 D_801DFC40[];

extern u8 D_801DF180[];

extern u8 D_801DEED0[];

extern u8 D_801DEDE0[];

extern s32 D_801DED64;

extern u8 D_801B0188[];

void *func_801A0000(EffectAnimSet *animSet) {
    u8 *bank0;
    EffectEntity *entity;
    u8 *bank1;
    u8 *frames;

    D_801DED60 = 0;
    D_801DED64 = 0;
    func_800B2A00(&D_801DFD10, D_801DFC40, 0x64, 2);
    entity = effectSpawnTask(&D_801DFD10, func_801AFB84, 0x64, NULL);
    entity->animSet = animSet;
    entity->unk02C = animSet->anims[entity->unk02A].unk000;
    entity->unk02D =
        entity->animSet->anims[entity->unk02A].parts[entity->unk02B].half[0].unk0;
    entity->pc = 0;
    entity->unk05A = animSet->anims->unk010;
    entity->unk058 = animSet->anims->unk011;
    entity->unk02F = entity->unk05A - 1;
    if (entity->unk02F < entity->unk058) {
        entity->unk02F = entity->unk058;
    }
    if (!(animSet->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801B0188);
        func_800BB084(D_801B0340);
    }
    D_801DED70 = D_801B0340;
    bank0 = D_801B0340;
    D_801DFC28 = bank0;
    bank1 = bank0 + 0xE000;
    D_801DFC30 = (s32)(bank0 + 0xE000);
    D_801DED70 = bank0 + 0xE000;
    frames = bank1;
    D_801DFC2C = frames;
    frames += 0xE000;
    D_801DED70 = frames;
    D_801DFC34 = (s32)frames;
    func_800B2A00(&D_801DFE80, D_801DFD20, 0x58, 4);
    func_800B2A00(&D_801DEEC0, D_801DEDE0, 0x48, 3);
    func_800B2A00(&g_effectChildPool, D_801DF180, 0x2A4, 4);
    func_800B2A00(&D_801E0CF0, D_801E0890, 0x70, 0xA);
    func_800B2A00(&D_801E43B0, D_801E0D00, 0x118, 0x32);
    func_800B2A00(&D_801DF150, D_801DEED0, 0x40, 0xA);
    func_800B2A00(&D_801E4780, D_801E43C0, 0x140, 3);
    return &D_801DFD10;
}

s32 func_801A0260(s16 arg0) {
    s32 changed = 0;

    if (D_801AFED4->unk44 == D_801AFED4->unk40 && D_801AFED4->unk44 == arg0 - 1) {
        D_801AFED4->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

INCLUDE_ASM("asm/ovl/effect_074/nonmatchings/effect_074", func_801A02A4);

s32 func_801A0328(s16 arg0) {
    return D_801AFED4->unk40 >= arg0;
}

s32 func_801A0348(s16 arg0) {
    return D_801AFED4->unk42 >= arg0;
}

void func_801A0368(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A039C(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03DC(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801AFED4_Struct *state = D_801AFED4;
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
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801AFED4_Struct *state = D_801AFED4;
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
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801AFED4_Struct *state = D_801AFED4;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0500(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801AFED4_Struct *state = D_801AFED4;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0564(void) {
    D_801AFED4_Struct *state = D_801AFED4;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05C4(void) {
    D_801AFED4_Struct *state = D_801AFED4;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0620(s16 arg0) {
    D_801AFED4_Struct *state = D_801AFED4;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0690(s16 arg0) {
    D_801AFED4_Struct *state = D_801AFED4;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06FC(s16 arg0) {
    D_801AFED4_Struct *state = D_801AFED4;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A076C(s16 arg0) {
    D_801AFED4_Struct *state = D_801AFED4;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
