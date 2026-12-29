/**
 * @file effect_084.c
 * @brief Angel Wing
 */
#include "common.h"
#include "effect/effect_084_D6C8.h"
#include "effect/effect_084.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_084_F7AC.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/lib/entity.h"
#include "effect/effect_084_1F04.h"
#include "effect/effect_084_B25C.h"
#include "effect/effect_084_E868.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"
#include "battle.h"

#define EFFECT_BANK_SIZE 0xC000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801E3A4C = 0;
    D_801E3A50 = 0;
    func_800B2A00(&D_801E49FC, D_801E492C, 100, 2);
    entity = effectSpawnTask(&D_801E49FC, func_801B4A6C, 100, NULL);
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
        func_800BB084(D_801B5B88);
    }
    D_801E3A5C = D_801B5B88;
    D_801E4914 = D_801E3A5C;
    D_801E3A5C += EFFECT_BANK_SIZE;
    D_801E491C = D_801E3A5C;
    D_801E4918 = D_801E3A5C;
    D_801E3A5C += EFFECT_BANK_SIZE;
    D_801E4920 = D_801E3A5C;
    func_800B2A00(&D_801E4B6C, D_801E4A0C, 88, 4);
    func_800B2A00(&D_801E3BAC, D_801E3ACC, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801E3E6C, 676, 4);
    func_800B2A00(&D_801E85EC, D_801E6D5C, 2096, 3);
    func_800B2A00(&D_801E690C, D_801E557C, 100, 50);
    func_800B2A00(&D_801E6BDC, D_801E691C, 88, 8);
    func_800B2A00(&D_801E3E3C, D_801E3BBC, 64, 10);
    func_800B2A00(&D_801E6D4C, D_801E6BEC, 340, 1);
    return &D_801E49FC;
}

s32 func_801A0270(s16 arg0) {
    s32 changed = 0;

    if (D_801B4E68->unk44 == D_801B4E68->unk40 && D_801B4E68->unk44 == arg0 - 1) {
        D_801B4E68->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02B4(EffectEntity *entity) {
    D_801B4E68->unk46++;
    if (D_801B4E68->unk40 != D_801B4E68->unk42) {
        D_801B4E68->unk40 = D_801B4E68->unk42;
        D_801B4E68->unk46 = 0;
        func_801B4508(entity);
    }
    if (D_801B4E68->unk42 != D_801B4E68->unk44) {
        D_801B4E68->unk42 = D_801B4E68->unk44;
        func_801B4500(entity);
    }
}

s32 func_801A0338(s16 arg0) {
    return D_801B4E68->unk40 >= arg0;
}

s32 func_801A0358(s16 arg0) {
    return D_801B4E68->unk42 >= arg0;
}

void func_801A0378(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A03AC(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A03EC(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801B4E68_Struct *state = D_801B4E68;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A044C(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801B4E68_Struct *state = D_801B4E68;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A04A8(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801B4E68_Struct *state = D_801B4E68;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0510(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801B4E68_Struct *state = D_801B4E68;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0574(void) {
    D_801B4E68_Struct *state = D_801B4E68;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05D4(void) {
    D_801B4E68_Struct *state = D_801B4E68;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0630(s16 arg0) {
    D_801B4E68_Struct *state = D_801B4E68;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06A0(s16 arg0) {
    D_801B4E68_Struct *state = D_801B4E68;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A070C(s16 arg0) {
    D_801B4E68_Struct *state = D_801B4E68;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A077C(s16 arg0) {
    D_801B4E68_Struct *state = D_801B4E68;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
