/**
 * @file effect_088.c
 * @brief Invincible Moon
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_088_DBAC.h"
#include "effect/effect_088.h"
#include "character.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/tables.h"
#include "effect/lib/entity.h"
#include "ui/font.h"
#include "effect/effect_088_1E44.h"
#include "effect/effect_088_ED4C.h"
#include "effect/effect_088_13988.h"
#include "game.h"

#define EFFECT_BANK_SIZE 0xA000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;

    D_801E89F4 = 0;
    D_801E89F8 = 0;
    func_800B2A00(&D_801E9B94, D_801E9AC4, 100, 2);
    entity = effectSpawnTask(&D_801E9B94, func_801B5C8C, 100, NULL);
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
        func_800BB084(D_801B7148);
    }
    D_801E8A04 = D_801B7148;
    D_801E9AAC = D_801E8A04;
    D_801E8A04 += EFFECT_BANK_SIZE;
    D_801E9AB4 = D_801E8A04;
    D_801E9AB0 = D_801E8A04;
    D_801E8A04 += EFFECT_BANK_SIZE;
    D_801E9AB8 = D_801E8A04;
    func_800B2A00(&D_801E9D04, D_801E9BA4, 88, 4);
    func_800B2A00(&D_801E8D44, D_801E8C64, 72, 3);
    func_800B2A00(&g_effectChildPool, D_801E9004, 676, 4);
    func_800B2A00(&D_801EFFE4, D_801EF284, 1140, 3);
    func_800B2A00(&D_801EBED4, D_801EA2B4, 144, 50);
    func_800B2A00(&D_801EEFA4, D_801EBEE4, 156, 80);
    func_800B2A00(&D_801E8FD4, D_801E8D54, 64, 10);
    func_800B2A00(&D_801EF274, D_801EEFB4, 352, 2);
    func_800B2A00(&D_801E8BF4, D_801E8B94, 48, 2);
    return &D_801E9B94;
}

s32 func_801A028C(s16 arg0) {
    s32 changed = 0;

    if (D_801B614C->unk44 == D_801B614C->unk40 && D_801B614C->unk44 == arg0 - 1) {
        D_801B614C->unk44 = arg0;
        changed = 1;
    }
    return changed;
}

void func_801A02D0(EffectEntity *entity) {
    D_801B614C->unk46++;
    if (D_801B614C->unk40 != D_801B614C->unk42) {
        D_801B614C->unk40 = D_801B614C->unk42;
        D_801B614C->unk46 = 0;
        func_801B5688(entity);
    }
    if (D_801B614C->unk42 != D_801B614C->unk44) {
        D_801B614C->unk42 = D_801B614C->unk44;
        func_801B5680(entity);
    }
}

s32 func_801A0354(s16 arg0) {
    return D_801B614C->unk40 >= arg0;
}

s32 func_801A0374(s16 arg0) {
    return D_801B614C->unk42 >= arg0;
}

void func_801A0394(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = 0;
        tint++;
    }
}

void func_801A03C8(void) {

    BattleTint *tint = D_800EF738;
    s32 i;

    for (i = 0; i < 4; i++) {
        tint->unk001_1 = tint->unk001_2;
        tint++;
    }
}

void func_801A0408(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801B614C_Struct *state = D_801B614C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slot->flags;
            slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A0468(void) {

    BattleEffectSlot *slot = D_800EF2D0;
    D_801B614C_Struct *state = D_801B614C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot->flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
        slot++;
    }
}

void func_801A04C4(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801B614C_Struct *state = D_801B614C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = slots[i].flags;
            slots[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A052C(void) {

    BattleEffectSlot *slots = D_800EF2D0;
    D_801B614C_Struct *state = D_801B614C;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        if (slots[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            slots[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slots[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0590(void) {
    D_801B614C_Struct *state = D_801B614C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A05F0(void) {
    D_801B614C_Struct *state = D_801B614C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A064C(s16 arg0) {
    D_801B614C_Struct *state = D_801B614C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A06BC(s16 arg0) {
    D_801B614C_Struct *state = D_801B614C;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0728(s16 arg0) {
    D_801B614C_Struct *state = D_801B614C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            state->unk20[i] = D_800EF2D0[i].flags;
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0798(s16 arg0) {
    D_801B614C_Struct *state = D_801B614C;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (i != arg0 && (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02)) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[i].flags |= state->unk20[i] & BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0804(void) {
    D_801EFFF4[0] = getMenuString(11)[1];
    D_801EFFF4[1] = getMenuString(11)[2];
    D_801EFFF4[2] = getMenuString(11)[3];
    D_801EFFF4[3] = getMenuString(11)[4];
    D_801EFFF4[4] = getMenuString(11)[5];
    D_801EFFF4[5] = getMenuString(11)[6];
    D_801EFFF4[6] = getMenuString(11)[7];
    D_801EFFF4[7] = getMenuString(11)[8];
    D_801EFFF4[8] = getMenuString(11)[9];
    D_801EFFF4[9] = getMenuString(11)[10];
    D_801EFFF4[10] = getMenuString(11)[11];
    D_801EFFF4[11] = getMenuString(11)[12];
    D_801EFFF4[12] = getMenuString(11)[13];
    D_801EFFF4[13] = getMenuString(11)[14];
    D_801EFFF4[14] = getMenuString(11)[15];
    D_801EFFF4[15] = getMenuString(11)[16];
    D_801EFFF4[16] = 0;
    D_801F0008 = 10;
    D_801F000C = 20;
    D_801F0010 = 3;
}

void func_801A0954(u32 arg0) {
    u32 *ot = D_800FA5E8->frontOT;
    u8 text[9];
    s32 i;

    for (i = 7; i >= 0; i--) {
        text[i] = D_801EFFF4[arg0 & 0xF];
        arg0 >>= 4;
    }
    text[8] = 0;
    g_effectPrimCursor = func_8002C56C(ot, g_effectPrimCursor, D_801F0008,
                                       D_801F000C, text, D_801F0010);
    D_801F0008 += 0x48;
}

void func_801A0A00(void) {
    D_801F0008 = 10;
    D_801F000C += 10;
}

void func_801A0A20(void) {
}

static void func_801A0A28(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 arg4, s32 arg5, s32 arg6) {
    POLY_FT4 *poly = g_effectPrimCursor;

    setPolyFT4(poly);
    setSemiTrans(poly, 1);
    setShadeTex(poly, 1);
    poly->tpage = getTPage(1, arg6, arg2, arg3);
    poly->clut = getClut(arg4, arg5);
    poly->u0 = poly->u2 = 0;
    poly->u1 = poly->u3 = 0xFF;
    poly->v0 = poly->v1 = 0;
    poly->v2 = poly->v3 = 0xFF;
    poly->x0 = poly->x2 = arg0;
    poly->x1 = poly->x3 = arg0 + 0x7F;
    poly->y0 = poly->y1 = arg1;
    poly->y2 = poly->y3 = arg1 + 0x7F;
    AddPrim(D_800FA5E8, poly);
    poly++;
    g_effectPrimCursor = poly;
}

void func_801A0B24(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 arg4, s32 arg5, s32 arg6) {
    POLY_FT4 *poly = g_effectPrimCursor;

    setPolyFT4(poly);
    setSemiTrans(poly, 1);
    setShadeTex(poly, 1);
    poly->tpage = getTPage(1, arg6, arg2, arg3);
    poly->clut = getClut(arg4, arg5);
    poly->u0 = poly->u2 = 0;
    poly->u1 = poly->u3 = 0xFF;
    poly->v0 = poly->v1 = 0;
    poly->v2 = poly->v3 = 0xFF;
    poly->x0 = poly->x2 = arg0;
    poly->x1 = poly->x3 = arg0 + 0xFF;
    poly->y0 = poly->y1 = arg1;
    poly->y2 = poly->y3 = arg1 + 0xFF;
    AddPrim(D_800FA5E8, poly);
    poly++;
    g_effectPrimCursor = poly;
}

void effectMatrixIdentity(MATRIX *m) {
    m->m[0][0] = ONE;
    m->m[1][0] = 0;
    m->m[2][0] = 0;
    m->m[0][1] = 0;
    m->m[1][1] = ONE;
    m->m[2][1] = 0;
    m->m[0][2] = 0;
    m->m[1][2] = 0;
    m->m[2][2] = ONE;
    m->t[0] = 0;
    m->t[1] = 0;
    m->t[2] = 0;
}

void func_801A0C58(MATRIX *m) {
    m->m[0][0] = ONE;
    m->m[1][0] = 0;
    m->m[2][0] = 0;
    m->m[0][1] = 0;
    m->m[1][1] = ONE;
    m->m[2][1] = 0;
    m->m[0][2] = 0;
    m->m[1][2] = 0;
    m->m[2][2] = ONE;
}

void effectMatrixRotX(MATRIX *m, s32 angle) {
    EffectRotScratch *rot = func_800B3698(sizeof(EffectRotScratch));

    rot->sin = rsin(angle);
    rot->cos = rsin((angle + 0x400) & 0xFFF);
    rot->m.m[0][0] = ONE;
    rot->m.m[0][1] = 0;
    rot->m.m[0][2] = 0;
    rot->m.m[1][0] = 0;
    rot->m.m[1][1] = rot->cos;
    rot->m.m[1][2] = -rot->sin;
    rot->m.m[2][0] = 0;
    rot->m.m[2][1] = rot->sin;
    rot->m.m[2][2] = rot->cos;
    gte_MulMatrix0(m, &rot->m, m);
    func_800B36B8(sizeof(EffectRotScratch));
}

void effectMatrixRotY(MATRIX *m, s32 angle) {
    EffectRotScratch *rot = func_800B3698(sizeof(EffectRotScratch));

    rot->sin = rsin(angle);
    rot->cos = rsin((angle + 0x400) & 0xFFF);
    rot->m.m[0][0] = rot->cos;
    rot->m.m[0][1] = 0;
    rot->m.m[0][2] = rot->sin;
    rot->m.m[1][0] = 0;
    rot->m.m[1][1] = ONE;
    rot->m.m[1][2] = 0;
    rot->m.m[2][0] = -rot->sin;
    rot->m.m[2][1] = 0;
    rot->m.m[2][2] = rot->cos;
    gte_MulMatrix0(m, &rot->m, m);
    func_800B36B8(sizeof(EffectRotScratch));
}
