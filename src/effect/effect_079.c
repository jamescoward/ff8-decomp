/**
 * @file effect_079.c
 * @brief Griever Death
 */
#include "common.h"
#include "effect/effect_079_B544.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_079_C6E4.h"
#include "effect/effect_079.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "effect/lib/entity.h"
#include "effect/effect_079_1F2C.h"
#include "effect/effect_079_6404.h"
#include "effect/effect_079_6D04.h"
#include "effect/effect_079_90C8.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"

#define EFFECT_BANK_SIZE 0x8000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801DE14C = 0;
    D_801DE150 = 0;
    func_800B2A00(&D_801DF04C, D_801DEF7C, 100, 2);
    entity = effectSpawnTask(&D_801DF04C, func_801B30A4, 100, NULL);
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
        func_800C3BE0(D_801B4968);
        func_800BB084(D_801B4C8C);
    }
    D_801DE15C = D_801B4C8C;
    D_801DEF64 = D_801DE15C;
    D_801DE15C += EFFECT_BANK_SIZE;
    D_801DEF6C = D_801DE15C;
    D_801DEF68 = D_801DE15C;
    D_801DE15C += EFFECT_BANK_SIZE;
    D_801DEF70 = D_801DE15C;
    func_800B2A00(&D_801DF1BC, D_801DF05C, 88, 4);
    func_800B2A00(&D_801DE49C, D_801DE3BC, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801DE75C, 676, 3);
    func_800B2A00(&D_801E472C, D_801E3C2C, 704, 4);
    func_800B2A00(&D_801E37FC, D_801DFFBC, 180, 80);
    func_800B2A00(&D_801E3ACC, D_801E380C, 88, 8);
    func_800B2A00(&D_801DE72C, D_801DE4AC, 64, 10);
    func_800B2A00(&D_801E3C1C, D_801E3ADC, 320, 1);
    func_800B2A00(&D_801DE34C, D_801DE2EC, 48, 2);
    return &D_801DF04C;
}

s32 func_801A0298(s16 arg0) {
    s32 changed = 0;

    if (D_801B34CC->unk44 == D_801B34CC->unk40 && D_801B34CC->unk44 == arg0 - 1) {
        D_801B34CC->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02DC(EffectEntity *entity) {
    D_801B34CC->unk46++;
    if (D_801B34CC->unk40 != D_801B34CC->unk42) {
        D_801B34CC->unk40 = D_801B34CC->unk42;
        D_801B34CC->unk46 = 0;
        func_801B29DC(entity);
    }
    if (D_801B34CC->unk42 != D_801B34CC->unk44) {
        D_801B34CC->unk42 = D_801B34CC->unk44;
        func_801B29D4(entity);
    }
}

s32 func_801A0360(s16 arg0) {
    return D_801B34CC->unk40 >= arg0;
}

s32 func_801A0380(s16 arg0) {
    return D_801B34CC->unk42 >= arg0;
}

void func_801A03A0(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A03D4(void) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A0414(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801B34CC_Struct *state = D_801B34CC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0474(void) {
    // The match needs a pointer walk here: neither D_800EF2D0[i] nor slot[i] compiles to the same code.
    BattleEffectSlot *slot = D_800EF2D0;
    D_801B34CC_Struct *state = D_801B34CC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A04D0(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801B34CC_Struct *state = D_801B34CC;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0538(void) {
    // The match needs this pointer: using D_800EF2D0[i] directly loads the two globals in the other order.
    BattleEffectSlot *slots = D_800EF2D0;
    D_801B34CC_Struct *state = D_801B34CC;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A059C(void) {
    D_801B34CC_Struct *state = D_801B34CC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05FC(void) {
    D_801B34CC_Struct *state = D_801B34CC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0658(s16 arg0) {
    D_801B34CC_Struct *state = D_801B34CC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06C8(s16 arg0) {
    D_801B34CC_Struct *state = D_801B34CC;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0734(s16 arg0) {
    D_801B34CC_Struct *state = D_801B34CC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A07A4(s16 arg0) {
    D_801B34CC_Struct *state = D_801B34CC;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
