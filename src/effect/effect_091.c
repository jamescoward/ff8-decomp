/**
 * @file effect_091.c
 * @brief Angelo Rush
 */
#include "common.h"
#include "effect/effect_091_D51C.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_091_F4B4.h"
#include "effect/effect_091.h"
#include "effect/effect_091_1F10.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/lib/tables.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"

#define EFFECT_BANK_SIZE 0x8000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801DF258 = 0;
    D_801DF25C = 0;
    func_800B2A00(&D_801DFA28, D_801DF958, 100, 2);
    entity = effectSpawnTask(&D_801DFA28, func_801B20D0, 100, NULL);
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
        func_800C3BE0(D_801B2760);
        func_800BB084(D_801B2D54);
    }
    D_801DF268 = D_801B2D54;
    D_801DF940 = D_801DF268;
    D_801DF268 += EFFECT_BANK_SIZE;
    D_801DF948 = D_801DF268;
    D_801DF944 = D_801DF268;
    D_801DF268 += EFFECT_BANK_SIZE;
    D_801DF94C = D_801DF268;
    func_800B2A00(&D_801DFB98, D_801DFA38, 88, 4);
    func_800B2A00(&D_801DF3B8, D_801DF2D8, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801DF678, 676, 1);
    func_800B2A00(&D_801E51C8, D_801E4FB8, 264, 2);
    func_800B2A00(&D_801E3848, D_801E0B48, 144, 80);
    func_800B2A00(&D_801E4E38, D_801E3858, 140, 40);
    func_800B2A00(&D_801DF648, D_801DF3C8, 64, 10);
    func_800B2A00(&D_801E4FA8, D_801E4E48, 344, 1);
    return &D_801DFA28;
}

s32 func_801A027C(s16 arg0) {
    s32 changed = 0;

    if (D_801B2454->unk44 == D_801B2454->unk40 && D_801B2454->unk44 == arg0 - 1) {
        D_801B2454->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02C0(EffectEntity *entity) {
    D_801B2454->unk46++;
    if (D_801B2454->unk40 != D_801B2454->unk42) {
        D_801B2454->unk40 = D_801B2454->unk42;
        D_801B2454->unk46 = 0;
        func_801B1BDC(entity);
    }
    if (D_801B2454->unk42 != D_801B2454->unk44) {
        D_801B2454->unk42 = D_801B2454->unk44;
        func_801B1BD4(entity);
    }
}

s32 func_801A0344(s16 arg0) {
    return D_801B2454->unk40 >= arg0;
}

s32 func_801A0364(s16 arg0) {
    return D_801B2454->unk42 >= arg0;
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
    D_801B2454_Struct *state = D_801B2454;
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
    D_801B2454_Struct *state = D_801B2454;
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
    D_801B2454_Struct *state = D_801B2454;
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
    D_801B2454_Struct *state = D_801B2454;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0580(void) {
    D_801B2454_Struct *state = D_801B2454;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05E0(void) {
    D_801B2454_Struct *state = D_801B2454;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A063C(s16 arg0) {
    D_801B2454_Struct *state = D_801B2454;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06AC(s16 arg0) {
    D_801B2454_Struct *state = D_801B2454;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0718(s16 arg0) {
    D_801B2454_Struct *state = D_801B2454;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0788(s16 arg0) {
    D_801B2454_Struct *state = D_801B2454;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
