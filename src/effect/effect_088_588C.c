/**
 * @file effect_088_588C.c
 * @brief Invincible Moon
 */
#include "common.h"
#include "effect/effect_088_588C.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/lib/rotz.h"

void func_801A588C(func_801A588C_arg0 *arg0) {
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

void func_801A59E4(EffectEntity *entity) {
    // unk30 and unk40 overlap the SVECTORs unk030, unk038 and unk040 of EffectEntity,
    // and unk4C overlaps its sprite animation pointer unk04C.
    func_801A588C_arg0 *view = (func_801A588C_arg0 *)entity;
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
