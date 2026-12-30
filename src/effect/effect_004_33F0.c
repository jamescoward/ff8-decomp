/**
 * @file effect_004_33F0.c
 * @brief Double
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object16.h"
#include "effect/lib/common.h"
#include "effect/effect_004_33F0.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/particle.h"
#include "effect/lib/entity.h"
#include "psxsdk/libgpu.h"

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
} func_801A385C_work;

// EffectEntity's unk040 is an SVECTOR, but this function reads a rotation vector at 0x44.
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
} func_801A3760_arg0;

s32 func_801A33F0(EffectEntity *entity) {
    DVECTOR screen;
    POLY_FT4 *prim;
    u32 *ot;

    switch (entity->pc) {
    case 0:
        entity->unk030.vy = -0x90;
        entity->pc++;
        break;
    case 1:
        entity->unk030.vy += 0x28;
        entity->pos.vy += entity->unk030.vy;
        if (entity->pos.vy >= entity->unk038.vy) {
            entity->pos.vy = entity->unk038.vy;
            entity->pc++;
        }
        break;
    case 2:
        if (entity->unk024 >= 15) {
            entity->flags |= EFFECT_FLAG_STOP;
            entity->pc++;
        }
        break;
    }
    prim = g_effectPrimCursor;
    ot = D_800FA5E8->unk0000;
    setlen(prim, 9);
    setcode(prim, 0x2F);
    prim->tpage = getTPage(1, 1, ((func_801A33F0_task *)entity)->unk40, ((func_801A33F0_task *)entity)->unk42);
    prim->clut = getClut(((func_801A33F0_task *)entity)->unk44, ((func_801A33F0_task *)entity)->unk46);
    prim->u0 = ((func_801A33F0_task *)entity)->unk48;
    prim->v0 = ((func_801A33F0_task *)entity)->unk4A;
    prim->u1 = ((func_801A33F0_task *)entity)->unk48 + ((func_801A33F0_task *)entity)->unk4C;
    prim->v1 = ((func_801A33F0_task *)entity)->unk4A;
    prim->u2 = ((func_801A33F0_task *)entity)->unk48;
    prim->v2 = ((func_801A33F0_task *)entity)->unk4A + ((func_801A33F0_task *)entity)->unk4E;
    prim->u3 = ((func_801A33F0_task *)entity)->unk48 + ((func_801A33F0_task *)entity)->unk4C;
    prim->v3 = ((func_801A33F0_task *)entity)->unk4A + ((func_801A33F0_task *)entity)->unk4E;
    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(&entity->pos);
    gte_rtps();
    gte_stsxy(&screen);
    prim->x0 = screen.vx - ((func_801A33F0_task *)entity)->unk4C / 2;
    prim->y0 = screen.vy - ((func_801A33F0_task *)entity)->unk4E;
    prim->x1 = screen.vx + ((func_801A33F0_task *)entity)->unk4C / 2;
    prim->y1 = screen.vy - ((func_801A33F0_task *)entity)->unk4E;
    prim->x2 = screen.vx - ((func_801A33F0_task *)entity)->unk4C / 2;
    prim->y2 = screen.vy;
    prim->x3 = screen.vx + ((func_801A33F0_task *)entity)->unk4C / 2;
    prim->y3 = screen.vy;
    AddPrim(ot, prim);
    g_effectPrimCursor = prim + 1;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A3760(EffectEntity *entity) {
    func_801A3760_arg0 *arg0 = (func_801A3760_arg0 *)entity;
    MATRIX mtx;
    BattleEffectPrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    RotMatrix(&arg0->unk44, &mtx);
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

void func_801A385C(EffectPointSet *arg0, EffectPointSet *arg1, EffectPointSet *arg2, s16 arg3) {
    SVECTOR *a = arg0->points;
    SVECTOR *b = arg1->points;
    SVECTOR *out = arg2->points;
    s32 count = arg0->count;
    func_801A385C_work *work = func_800B3698(sizeof(func_801A385C_work));
    s32 i;

    work->unk0 = ONE - arg3;
    work->unk4 = arg3;
    for (i = 0; i < count; i++) {
        gte_lddp(work->unk0);
        gte_ldsv(a);
        gte_gpf1();
        a++;
        gte_lddp(work->unk4);
        gte_ldsv(b);
        gte_gpl1();
        b++;
        gte_stsv(out);
        out++;
    }
    func_800B36B8(sizeof(func_801A385C_work));
}
