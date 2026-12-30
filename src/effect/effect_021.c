/**
 * @file effect_021.c
 * @brief Triple
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_021.h"
#include "effect/lib/common.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "effect/lib/entity.h"
#include "effect/effect_021_3BD8.h"
#include "psxsdk/libc.h"

#define EFFECT_BANK_SIZE 0x8000

extern s16 D_801C9B7C[];

extern s16 D_801C9B64[];

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;
    u8 slot = arg0->anims->parts->half[0].unk0;

    func_800B2A00(&D_801C9DE4, D_801C9D14, 0x64, 2);
    entity = effectSpawnTask(&D_801C9DE4, func_801A5A00, 0x64, NULL);
    entity->animSet = arg0;
    entity->unk02D = slot;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A85B8);
        func_800BB084(D_801A8F44);
    }
    D_801C9D08 = D_801A8F44;
    D_801C9D0C = D_801A8F44 + EFFECT_BANK_SIZE;
    func_800B2A00(&D_801C9F64, D_801C9DF4, 0x5C, 4);
    func_800B2A00(&D_801CA974, D_801C9F74, 0x40, 40);
    func_800B2A00(&D_801D0104, D_801CA984, 0x70, 200);
    func_800B2A00(&D_801D61F4, D_801D0114, 0x7C, 200);
    func_800B2A00(&D_801C9CF4, D_801C9BB4, 0x50, 4);
    return &D_801C9DE4;
}

static void func_801A0184(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 arg4, s32 arg5, s32 arg6) {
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

void func_801A0280(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 arg4, s32 arg5, s32 arg6) {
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

void func_801A037C(MATRIX *m) {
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

void func_801A03B4(MATRIX *m, s32 angle) {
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

void func_801A0544(MATRIX *m, s32 angle) {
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

s32 func_801A06D0(s16 arg0) {
    if (arg0 >= 12) {
        arg0 = 11;
    } else if (arg0 < 0) {
        arg0 = 0;
    }
    return D_801C9B64[arg0];
}

s32 func_801A071C(s16 arg0) {
    if (arg0 >= 12) {
        arg0 = 11;
    } else if (arg0 < 0) {
        arg0 = 0;
    }
    return D_801C9B7C[arg0];
}

void func_801A0768(EffectEntity *entity, s16 arg1, s16 arg2) {
    entity->pos.vx += rsin(arg2) * arg1 / ONE;
    entity->pos.vz += rcos(arg2) * arg1 / ONE;
}

void func_801A0804(EffectEntity *entity, s16 arg1) {
    MATRIX m;
    SVECTOR rot;
    SVECTOR in;
    SVECTOR out;

    if (arg1 == 0) {
        arg1 = 1;
    }
    rot.vy = rand() & 0xFFF;
    rot.vx = rand() & 0xFFF;
    func_801A037C(&m);
    func_801A0544(&m, rot.vy);
    func_801A03B4(&m, rot.vx);
    in.vx = 0;
    in.vy = 0;
    in.vz = rand() % arg1;
    ApplyMatrixSV(&m, &in, &out);
    entity->pos.vx += out.vx;
    entity->pos.vy += out.vy * 2;
    entity->pos.vz += out.vz;
}
