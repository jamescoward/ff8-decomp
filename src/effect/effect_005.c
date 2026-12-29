/**
 * @file effect_005.c
 * @brief Phoenix Down
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "effect/lib/entity.h"
#include "effect/lib/common.h"
#include "effect/effect_005.h"
#include "effect/effect_005_10C8.h"
#include "effect/effect_005_1880.h"
#include "ui/font.h"
#include "game.h"

#define EFFECT_BANK_SIZE 0x2000

static void func_801A0360(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 arg4, s32 arg5, s32 arg6);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;
    u8 slot;

    slot = arg0->anims->parts->half[0].unk0;
    func_800B2A00(&D_801C3EA8, D_801C3DD8, 0x64, 2);
    entity = effectSpawnTask(&D_801C3EA8, func_801A2890, 0x64, NULL);
    entity->animSet = arg0;
    entity->pc = 0;
    entity->unk02D = slot;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    func_800BB084(D_801A3198);
    D_801C3DD0 = D_801A3198;
    D_801C3DD4 = D_801A3198 + EFFECT_BANK_SIZE;
    func_800B2A00(&D_801C4048, D_801C3EB8, 0x64, 4);
    func_800B2A00(&D_801C7898, D_801C4058, 0x30, 300);
    func_800B2A00(&D_801CFBE8, D_801C78A8, 0x70, 300);
    func_800B2A00(&D_801D1FE8, D_801CFBF8, sizeof(EffectSpark), 100);
    return &D_801C3EA8;
}

void func_801A013C(void) {
    D_801D1FF8[0] = getMenuString(11)[1];
    D_801D1FF8[1] = getMenuString(11)[2];
    D_801D1FF8[2] = getMenuString(11)[3];
    D_801D1FF8[3] = getMenuString(11)[4];
    D_801D1FF8[4] = getMenuString(11)[5];
    D_801D1FF8[5] = getMenuString(11)[6];
    D_801D1FF8[6] = getMenuString(11)[7];
    D_801D1FF8[7] = getMenuString(11)[8];
    D_801D1FF8[8] = getMenuString(11)[9];
    D_801D1FF8[9] = getMenuString(11)[10];
    D_801D1FF8[10] = getMenuString(11)[11];
    D_801D1FF8[11] = getMenuString(11)[12];
    D_801D1FF8[12] = getMenuString(11)[13];
    D_801D1FF8[13] = getMenuString(11)[14];
    D_801D1FF8[14] = getMenuString(11)[15];
    D_801D1FF8[15] = getMenuString(11)[16];
    D_801D1FF8[16] = 0;
    D_801D200C = 10;
    D_801D2010 = 20;
    D_801D2014 = 3;
}

void func_801A028C(u32 arg0) {
    u32 *ot = D_800FA5E8->frontOT;
    u8 text[9];
    s32 i;

    for (i = 7; i >= 0; i--) {
        text[i] = D_801D1FF8[arg0 & 0xF];
        arg0 >>= 4;
    }
    text[8] = 0;
    g_effectPrimCursor = func_8002C56C(ot, g_effectPrimCursor, D_801D200C,
                                       D_801D2010, text, D_801D2014);
    D_801D200C += 0x48;
}

void func_801A0338(void) {
    D_801D200C = 10;
    D_801D2010 += 10;
}

void func_801A0358(void) {
}

static void func_801A0360(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 arg4, s32 arg5, s32 arg6) {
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

void func_801A045C(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 arg4, s32 arg5, s32 arg6) {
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
