/**
 * @file effect_080.c
 * @brief Ultimecia Junctioning to Griever
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_080_B658.h"
#include "effect/effect_080.h"
#include "character.h"
#include "effect.h"
#include "effect/effect_080_D638.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "effect/effect_080_1EDC.h"

extern s32 D_801DA75C;

extern func_800B2A84_List D_801DB468;

extern u8 D_801DB398[];

extern u8 D_801B3824[];

#define EFFECT_BANK_SIZE 0x8000

extern u8 D_801DB478[];

extern u8 D_801DA7D8[];

extern u8 D_801DAB78[];

extern u8 D_801DE628[];

extern u8 D_801DC2B8[];

extern u8 D_801DE208[];

extern u8 D_801DA8C8[];

extern u8 D_801DE4D8[];

extern s16 D_801D54DC[];

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801DA758 = 0;
    D_801DA75C = 0;
    func_800B2A00(&D_801DB468, D_801DB398, 100, 2);
    entity = effectSpawnTask(&D_801DB468, func_801B2DA4, 100, NULL);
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
        func_800C3BE0(D_801B3824);
        func_800BB084(D_801B3ABC);
    }
    D_801DA768 = D_801B3ABC;
    D_801DB380 = D_801DA768;
    D_801DA768 += EFFECT_BANK_SIZE;
    D_801DB388 = D_801DA768;
    D_801DB384 = D_801DA768;
    D_801DA768 += EFFECT_BANK_SIZE;
    D_801DB38C = D_801DA768;
    func_800B2A00(&D_801DB5D8, D_801DB478, 88, 4);
    func_800B2A00(&D_801DA8B8, D_801DA7D8, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801DAB78, 676, 3);
    func_800B2A00(&D_801DEC28, D_801DE628, 384, 4);
    func_800B2A00(&D_801DE1F8, D_801DC2B8, 160, 50);
    func_800B2A00(&D_801DE4C8, D_801DE208, 88, 8);
    func_800B2A00(&D_801DAB48, D_801DA8C8, 64, 10);
    func_800B2A00(&D_801DE618, D_801DE4D8, 320, 1);
    return &D_801DB468;
}

void func_801A027C(EffectEntity *entity, SVECTOR *arg1, s16 arg2) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];

    if (arg2 >= 120) {
        arg2 = 119;
    }
    *arg1 = slot->pos;
    arg1->vy += D_801D54DC[arg2];
}

s16 func_801A0308(s16 arg0) {
    if (arg0 >= 120) {
        arg0 = 119;
    }
    return -D_801D54DC[arg0];
}

s32 func_801A0350(s16 arg0) {
    s32 changed = 0;

    if (D_801B3164->unk44 == D_801B3164->unk40 && D_801B3164->unk44 == arg0 - 1) {
        D_801B3164->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A0394(EffectEntity *entity) {
    D_801B3164->unk46++;
    if (D_801B3164->unk40 != D_801B3164->unk42) {
        D_801B3164->unk40 = D_801B3164->unk42;
        D_801B3164->unk46 = 0;
        func_801B27F0(entity);
    }
    if (D_801B3164->unk42 != D_801B3164->unk44) {
        D_801B3164->unk42 = D_801B3164->unk44;
        func_801B27E8(entity);
    }
}

s32 func_801A0418(s16 arg0) {
    return D_801B3164->unk40 >= arg0;
}

s32 func_801A0438(s16 arg0) {
    return D_801B3164->unk42 >= arg0;
}

void func_801A0458(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A048C(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A04CC(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A052C(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0588(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05F0(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0654(void) {
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06B4(void) {
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0710(s16 arg0) {
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0780(s16 arg0) {
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A07EC(s16 arg0) {
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A085C(s16 arg0) {
    D_801B3164_Struct *state = D_801B3164;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}
