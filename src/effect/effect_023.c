/**
 * @file effect_023.c
 * @brief Psycho Blast
 */
#include "common.h"
#include "effect/effect_023_D4B0.h"
#include "effect/effect_023.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "effect/lib/entity.h"
#include "effect/lib/spawn.h"
#include "effect/lib/tables.h"
#include "character.h"

#define EFFECT_BANK_SIZE 0x8000

extern s32 D_801D8774;
extern s32 D_801D8778;
extern u8 D_801AF7F4[];
extern u8 D_801D87F4[];
extern u8 D_801D88E4[];
extern u8 D_801D8B94[];
extern u8 D_801D8E74[];
extern u8 D_801D8F54[];
extern u8 D_801D9364[];
extern u8 D_801DB614[];

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801D8774 = 0;
    D_801D8778 = 0;
    func_800B2A00(&D_801D8F44, D_801D8E74, 100, 2);
    entity = effectSpawnTask(&D_801D8F44, func_801AF2C4, 100, NULL);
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
        func_800C3BE0(D_801AF7F4);
        func_800BB084(D_801AFB34);
    }
    D_801D8784 = D_801AFB34;
    D_801D8E5C = D_801D8784;
    D_801D8784 += EFFECT_BANK_SIZE;
    D_801D8E64 = D_801D8784;
    D_801D8E60 = D_801D8784;
    D_801D8784 += EFFECT_BANK_SIZE;
    D_801D8E68 = D_801D8784;
    func_800B2A00(&D_801D90B4, D_801D8F54, 88, 4);
    func_800B2A00(&D_801D88D4, D_801D87F4, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801D8B94, 676, 1);
    func_800B2A00(&D_801DBA94, D_801DB614, 384, 3);
    func_800B2A00(&D_801DB5C4, D_801D9364, 176, 50);
    func_800B2A00(&D_801D8B64, D_801D88E4, 64, 10);
    return &D_801D8F44;
}

s32 func_801A0244(s16 arg0) {
    s32 changed = 0;

    if (D_801AF5F0->unk44 == D_801AF5F0->unk40 && D_801AF5F0->unk44 == arg0 - 1) {
        D_801AF5F0->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A0288(EffectEntity *entity) {
    D_801AF5F0->unk46++;
    if (D_801AF5F0->unk40 != D_801AF5F0->unk42) {
        D_801AF5F0->unk40 = D_801AF5F0->unk42;
        D_801AF5F0->unk46 = 0;
        func_801AEDC4(entity);
    }
    if (D_801AF5F0->unk42 != D_801AF5F0->unk44) {
        D_801AF5F0->unk42 = D_801AF5F0->unk44;
        func_801AEDBC(entity);
    }
}

s32 func_801A030C(s16 arg0) {
    return D_801AF5F0->unk40 >= arg0;
}

s32 func_801A032C(s16 arg0) {
    return D_801AF5F0->unk42 >= arg0;
}

void func_801A034C(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A0380(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03C0(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0420(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A047C(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A04E4(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0548(void) {
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05A8(void) {
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0604(s16 arg0) {
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0674(s16 arg0) {
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06E0(s16 arg0) {
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0750(s16 arg0) {
    D_801AF5F0_Struct *state = D_801AF5F0;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
