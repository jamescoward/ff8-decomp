/**
 * @file effect_013_4570.c
 * @brief Dark Mist/Poison Mist
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object16.h"
#include "effect/effect_013_4570.h"
#include "effect/lib/common.h"
#include "effect/lib/rotz.h"
#include "effect/lib/emit_mode.h"

void func_801A4570(func_801A4570_arg0 *arg0) {
    MATRIX mtx;
    BattleEffectPrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    mtx.t[0] = arg0->pos.vx;
    mtx.t[1] = arg0->pos.vy;
    mtx.t[2] = arg0->pos.vz;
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

void func_801A4690(s32 *arg0) {
    EffectEmitGouraudTexQuad *e;
    u32 keep[3];
    u32 ch[4];
    u32 uv23;
    s32 count;
    s32 i;

    arg0 = (s32 *)((u8 *)arg0 + arg0[0] / 4 * 4);
    arg0 += 7;
    count = *arg0;
    arg0++;
    for (i = 0; i < count; i++) {
        e = (EffectEmitGouraudTexQuad *)arg0;
        ch[0] = e->uv0;
        keep[0] = ch[0] & 0xFFFF00FF;
        ch[0] &= 0xFF00;
        ch[1] = e->uv1;
        keep[1] = ch[1] & 0xFFFF00FF;
        ch[1] &= 0xFF00;
        uv23 = e->uv23;
        ch[3] = uv23;
        ch[2] = uv23;
        keep[2] = uv23 & 0x00FF00FF;
        ch[2] &= 0xFF00;
        ch[3] = (ch[3] >> 16) & 0xFF00;
        ch[0] -= 0x400;
        ch[1] -= 0x400;
        ch[2] -= 0x400;
        ch[3] -= 0x400;
        if (ch[0] > 0xFF00 || ch[1] > 0xFF00 || ch[2] > 0xFF00 || ch[3] > 0xFF00) {
            ch[0] += 0x4000;
            ch[1] += 0x4000;
            ch[2] += 0x4000;
            ch[3] += 0x4000;
        }
        ch[0] &= 0x7F00;
        ch[1] &= 0x7F00;
        ch[2] &= 0x7F00;
        ch[3] = (ch[3] & 0x7F00) << 16;
        e->uv0 = keep[0] | ch[0];
        e->uv1 = keep[1] | ch[1];
        e->uv23 = keep[2] | ch[2] | ch[3];
        arg0 += sizeof(EffectEmitGouraudTexQuad) / sizeof(s32);
    }
}

#ifdef NON_MATCHING
void func_801A482C(s32 *arg0, s32 *arg1, s16 arg2) {
    s32 count = arg0[1];
    SVECTOR *src = (SVECTOR *)&arg0[2];
    SVECTOR *dst = (SVECTOR *)&arg1[2];
    s32 angle;
    s32 i;

    for (i = 0; i < count; i++) {
        angle = (src[i].vz + arg2) & 0xFFF;
        dst[i].vx = src[i].vx + abs(src[i].vx) * rcos(angle) / ONE;
        dst[i].vy = src[i].vy + abs(src[i].vy) * rsin(angle) / ONE;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_4570", func_801A482C);
#endif
