/**
 * @file effect_084_5134.c
 * @brief Angel Wing
 */
#include "common.h"
#include "battle.h"
#include "effect/lib/entity.h"
#include "battle/bc_object16.h"
#include "effect/lib/common.h"
#include "effect/lib/rotz.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/effect_084_5134.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ EffectPrimColor unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
} func_801A5134_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
} func_801A54EC_arg0;

static void func_801A5134(func_801A5134_arg0 *arg0) {
    MATRIX mtx;
    func_801A4EC0_arg0 *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    mtx.t[0] = arg0->unk1C.vx;
    mtx.t[1] = arg0->unk1C.vy;
    mtx.t[2] = arg0->unk1C.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_801A4EC0_arg0));
    prim->unk0 = arg0->unk4C;
    prim->unk8 = arg0->unk40;
    prim->unk14 = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unkC = arg0->unk50;
    prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk1C.y = 0;
    prim->unk1C.x = 0;
    prim->unk1C.h = 0x100;
    prim->unk1C.w = 0x100;
    prim->unk24.y = 0;
    prim->unk24.x = 0;
    prim->unk24.h = 0x100;
    prim->unk24.w = 0x100;
    prim->unk10 = arg0->unk52;
    g_effectPrimCursor = func_801A4EC0(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}

void func_801A528C(EffectEntity *entity) {
    func_801A5134_arg0 *arg0 = (func_801A5134_arg0 *)entity;
    MATRIX mtx;
    func_801A4EC0_arg0 *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    TransposeMatrix(&D_800F02C8, &mtx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    mtx.t[0] = arg0->unk1C.vx;
    mtx.t[1] = arg0->unk1C.vy;
    mtx.t[2] = arg0->unk1C.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_801A4EC0_arg0));
    prim->unk0 = arg0->unk4C;
    prim->unk8 = arg0->unk40;
    prim->unk14 = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unkC = arg0->unk50;
    prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk1C.y = 0;
    prim->unk1C.x = 0;
    prim->unk1C.h = 0x100;
    prim->unk1C.w = 0x100;
    prim->unk24.y = 0;
    prim->unk24.x = 0;
    prim->unk24.h = 0x100;
    prim->unk24.w = 0x100;
    prim->unk10 = arg0->unk52;
    g_effectPrimCursor = func_801A4EC0(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}

void func_801A53D0(EffectEntity *entity) {
    // unk30 and unk40 overlap the SVECTORs unk030, unk038 and unk040 of EffectEntity,
    // and unk4C overlaps its sprite animation pointer unk04C.
    func_801A5134_arg0 *view = (func_801A5134_arg0 *)entity;
    MATRIX mtx;
    func_801A4EC0_arg0 *prim;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    mtx.t[0] = entity->pos.vx;
    mtx.t[1] = entity->pos.vy;
    mtx.t[2] = entity->pos.vz;
    ScaleMatrix(&mtx, &view->unk30);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_801A4EC0_arg0));
    prim->unk0 = view->unk4C;
    prim->unk8 = view->unk40;
    prim->unk14 = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unkC = entity->unk050;
    prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    prim->unk18 = 0;
    prim->unk1A = 0;
    prim->unk1C.y = 0;
    prim->unk1C.x = 0;
    prim->unk1C.h = 256;
    prim->unk1C.w = 256;
    prim->unk24.y = 0;
    prim->unk24.x = 0;
    prim->unk24.h = 256;
    prim->unk24.w = 256;
    prim->unk10 = entity->unk052;
    g_effectPrimCursor = func_801A4EC0(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}

void func_801A54EC(func_801A54EC_arg0 *arg0) {
    MATRIX mtx;
    BattleEffectPrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    mtx.t[0] = arg0->unk1C.vx;
    mtx.t[1] = arg0->unk1C.vy;
    mtx.t[2] = arg0->unk1C.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = arg0->unk4C;
    prim->unk08.cv = arg0->unk40;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->depth = arg0->unk50;
    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    g_effectPrimCursor = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)g_effectPrimCursor);
    func_800B36B8(sizeof(BattleEffectPrim));
}
