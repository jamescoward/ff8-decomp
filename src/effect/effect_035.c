/**
 * @file effect_035.c
 * @brief Life
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_035.h"
#include "effect/effect_035_1944.h"
#include "effect/lib/common.h"
#include "ui/font.h"

#define EFFECT_BANK_SIZE 0x2000

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;
    u8 slot;

    slot = arg0->anims->parts->half[0].unk0;
    func_800B2A00(&D_801C4504, D_801C4434, 100, 2);
    entity = effectSpawnTask(&D_801C4504, func_801A28BC, 100, NULL);
    entity->animSet = arg0;
    entity->pc = 0;
    entity->unk02D = slot;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A31C4);
        func_800BB084(D_801A37F4);
    }
    D_801C442C = D_801A37F4;
    D_801C4430 = D_801A37F4 + EFFECT_BANK_SIZE;
    func_800B2A00(&D_801C46A4, D_801C4514, 100, 4);
    func_800B2A00(&D_801C7EF4, D_801C46B4, 48, 300);
    func_800B2A00(&D_801D0244, D_801C7F04, 112, 300);
    func_800B2A00(&D_801D2644, D_801D0254, 92, 100);
    return &D_801C4504;
}

INCLUDE_ASM("asm/ovl/effect_035/nonmatchings/effect_035", func_801A0168);

void func_801A02B8(u32 arg0) {
    u32 *ot = D_800FA5E8->frontOT;
    u8 text[9];
    s32 i;

    for (i = 7; i >= 0; i--) {
        text[i] = D_801D2654[arg0 & 0xF];
        arg0 >>= 4;
    }
    text[8] = 0;
    g_effectPrimCursor = func_8002C56C(ot, g_effectPrimCursor, D_801D2668,
                                       D_801D266C, text, D_801D2670);
    D_801D2668 += 0x48;
}

void func_801A0364(void) {
    D_801D2668 = 10;
    D_801D266C += 10;
}

void func_801A0384(void) {
}

static void func_801A038C(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 arg4, s32 arg5, s32 arg6) {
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

void func_801A0488(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 arg4, s32 arg5, s32 arg6) {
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
