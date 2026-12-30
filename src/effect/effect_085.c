/**
 * @file effect_085.c
 * @brief The End
 */
#include "common.h"
#include "effect/effect_085_C130.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_085_D2D0.h"
#include "effect/effect_085_131D4.h"
#include "effect/effect_085.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/lib/entity.h"
#include "effect/effect_085_1F10.h"
#include "effect/effect_085_799C.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"
#include "battle.h"

#define EFFECT_BANK_SIZE 0x8000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801E2B30 = 0;
    D_801E2B34 = 0;
    func_800B2A00(&D_801E3A30, D_801E3960, 100, 2);
    entity = effectSpawnTask(&D_801E3A30, func_801B3848, 100, NULL);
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
        func_800C3BE0(D_801B9534);
        func_800BB084(D_801B96E4);
    }
    D_801E2B40 = D_801B96E4;
    D_801E3948 = D_801E2B40;
    D_801E2B40 += EFFECT_BANK_SIZE;
    D_801E3950 = D_801E2B40;
    D_801E394C = D_801E2B40;
    D_801E2B40 += EFFECT_BANK_SIZE;
    D_801E3954 = D_801E2B40;
    func_800B2A00(&D_801E3BA0, D_801E3A40, 88, 4);
    func_800B2A00(&D_801E2E80, D_801E2DA0, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801E3140, 676, 3);
    func_800B2A00(&D_801E8A00, D_801E78D0, 732, 6);
    func_800B2A00(&D_801E4340, D_801E4040, 96, 8);
    func_800B2A00(&D_801E78C0, D_801E4350, 228, 60);
    func_800B2A00(&D_801E3110, D_801E2E90, 64, 10);
    func_800B2A00(&D_801E2D30, D_801E2CD0, 48, 2);
    return &D_801E3A30;
}

s32 func_801A027C(s16 arg0) {
    s32 changed = 0;

    if (D_801B3CCC->unk44 == D_801B3CCC->unk40 && D_801B3CCC->unk44 == arg0 - 1) {
        D_801B3CCC->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02C0(EffectEntity *entity) {
    D_801B3CCC->unk46++;
    if (D_801B3CCC->unk40 != D_801B3CCC->unk42) {
        D_801B3CCC->unk40 = D_801B3CCC->unk42;
        D_801B3CCC->unk46 = 0;
        func_801B31D4(entity);
    }
    if (D_801B3CCC->unk42 != D_801B3CCC->unk44) {
        D_801B3CCC->unk42 = D_801B3CCC->unk44;
        func_801B31CC(entity);
    }
}

s32 func_801A0344(s16 arg0) {
    return D_801B3CCC->unk40 >= arg0;
}

s32 func_801A0364(s16 arg0) {
    return D_801B3CCC->unk42 >= arg0;
}

void func_801A0384(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A03B8(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03F8(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801B3CCC_Struct *state = D_801B3CCC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0458(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801B3CCC_Struct *state = D_801B3CCC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A04B4(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801B3CCC_Struct *state = D_801B3CCC;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A051C(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801B3CCC_Struct *state = D_801B3CCC;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0580(void) {
    D_801B3CCC_Struct *state = D_801B3CCC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05E0(void) {
    D_801B3CCC_Struct *state = D_801B3CCC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A063C(s16 arg0) {
    D_801B3CCC_Struct *state = D_801B3CCC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06AC(s16 arg0) {
    D_801B3CCC_Struct *state = D_801B3CCC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0718(s16 arg0) {
    D_801B3CCC_Struct *state = D_801B3CCC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0788(s16 arg0) {
    D_801B3CCC_Struct *state = D_801B3CCC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
