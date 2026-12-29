/**
 * @file effect_021.c
 * @brief Triple
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_021.h"
#include "effect/lib/common.h"

extern s16 D_801C9B7C[];

extern s16 D_801C9B64[];

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0000);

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

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0544);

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

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0768);

INCLUDE_ASM("asm/ovl/effect_021/nonmatchings/effect_021", func_801A0804);
