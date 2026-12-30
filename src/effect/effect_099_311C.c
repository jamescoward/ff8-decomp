/**
 * @file effect_099_311C.c
 * @brief ChocoMeteor
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_099_311C.h"
#include "effect/lib/common.h"
#include "character.h"
#include "effect/lib/tint.h"
#include "effect/effect_099_1DA4.h"
#include "effect/lib/func_801A199C.h"
#include "effect/lib/emit.h"

void func_8019311C(s32 *arg0, s32 arg1) {
    EffectEmitTexTri *texTri;
    EffectEmitTexQuad *texQuad;
    EffectEmitGouraudTexTri *gouraudTexTri;
    EffectEmitGouraudTexQuad *gouraudTexQuad;
    u32 keep[3];
    u32 ch[4];
    u32 uv23;
    s32 count;
    s32 i;

    arg0 += arg0[0] / 4;
    count = *arg0++;
    arg0 += count * (sizeof(EffectEmitTri) / sizeof(s32));
    count = *arg0++;
    arg0 += count * (sizeof(EffectEmitQuad) / sizeof(s32));

    count = *arg0++;
    for (i = 0; i < count; i++) {
        texTri = (EffectEmitTexTri *)arg0;
        ch[0] = texTri->uv0;
        keep[0] = ch[0] & 0xFFFFFF00;
        ch[0] &= 0x7F;
        ch[1] = texTri->uv1;
        keep[1] = ch[1] & 0xFFFFFF00;
        ch[1] &= 0x7F;
        ch[2] = texTri->idx2uv2;
        keep[2] = ch[2] & 0xFF00FFFF;
        ch[2] = (ch[2] >> 16) & 0x7F;
        ch[0] += arg1;
        ch[1] += arg1;
        ch[2] += arg1;
        if (ch[0] >= 0x80 || ch[1] >= 0x80 || ch[2] >= 0x80) {
            ch[0] -= 0x40;
            ch[1] -= 0x40;
            ch[2] -= 0x40;
        }
        ch[0] &= 0x7F;
        ch[1] &= 0x7F;
        ch[2] = (ch[2] & 0x7F) << 16;
        texTri->uv0 = keep[0] | ch[0];
        texTri->uv1 = keep[1] | ch[1];
        texTri->idx2uv2 = keep[2] | ch[2];
        arg0 += sizeof(EffectEmitTexTri) / sizeof(s32);
    }

    count = *arg0++;
    for (i = 0; i < count; i++) {
        texQuad = (EffectEmitTexQuad *)arg0;
        ch[0] = texQuad->uv0;
        keep[0] = ch[0] & 0xFFFFFF00;
        ch[0] &= 0x7F;
        ch[1] = texQuad->uv1;
        keep[1] = ch[1] & 0xFFFFFF00;
        ch[1] &= 0x7F;
        uv23 = texQuad->uv23;
        ch[3] = uv23;
        ch[2] = uv23;
        keep[2] = uv23 & 0xFF00FF00;
        ch[2] &= 0x7F;
        ch[3] = (ch[3] >> 16) & 0x7F;
        ch[0] += arg1;
        ch[1] += arg1;
        ch[2] += arg1;
        ch[3] += arg1;
        if (ch[0] >= 0x80 || ch[1] >= 0x80 || ch[2] >= 0x80 || ch[3] >= 0x80) {
            ch[0] -= 0x40;
            ch[1] -= 0x40;
            ch[2] -= 0x40;
            ch[3] -= 0x40;
        }
        ch[0] &= 0x7F;
        ch[1] &= 0x7F;
        ch[2] &= 0x7F;
        ch[3] = (ch[3] & 0x7F) << 16;
        texQuad->uv0 = keep[0] | ch[0];
        texQuad->uv1 = keep[1] | ch[1];
        texQuad->uv23 = keep[2] | ch[2] | ch[3];
        arg0 += sizeof(EffectEmitTexQuad) / sizeof(s32);
    }

    count = *arg0++;
    arg0 += count * (sizeof(EffectEmitGouraudTri) / sizeof(s32));
    count = *arg0++;
    arg0 += count * (sizeof(EffectEmitGouraudQuad) / sizeof(s32));

    count = *arg0++;
    for (i = 0; i < count; i++) {
        gouraudTexTri = (EffectEmitGouraudTexTri *)arg0;
        ch[0] = gouraudTexTri->uv0;
        keep[0] = ch[0] & 0xFFFFFF00;
        ch[0] &= 0x7F;
        ch[1] = gouraudTexTri->uv1;
        keep[1] = ch[1] & 0xFFFFFF00;
        ch[1] &= 0x7F;
        ch[2] = gouraudTexTri->idx2uv2;
        keep[2] = ch[2] & 0xFF00FFFF;
        ch[2] = (ch[2] >> 16) & 0x7F;
        ch[0] += arg1;
        ch[1] += arg1;
        ch[2] += arg1;
        if (ch[0] >= 0x80 || ch[1] >= 0x80 || ch[2] >= 0x80) {
            ch[0] -= 0x40;
            ch[1] -= 0x40;
            ch[2] -= 0x40;
        }
        ch[0] &= 0x7F;
        ch[1] &= 0x7F;
        ch[2] = (ch[2] & 0x7F) << 16;
        gouraudTexTri->uv0 = keep[0] | ch[0];
        gouraudTexTri->uv1 = keep[1] | ch[1];
        gouraudTexTri->idx2uv2 = keep[2] | ch[2];
        arg0 += sizeof(EffectEmitGouraudTexTri) / sizeof(s32);
    }

    count = *arg0++;
    for (i = 0; i < count; i++) {
        gouraudTexQuad = (EffectEmitGouraudTexQuad *)arg0;
        ch[0] = gouraudTexQuad->uv0;
        keep[0] = ch[0] & 0xFFFFFF00;
        ch[0] &= 0x7F;
        ch[1] = gouraudTexQuad->uv1;
        keep[1] = ch[1] & 0xFFFFFF00;
        ch[1] &= 0x7F;
        uv23 = gouraudTexQuad->uv23;
        ch[3] = uv23;
        ch[2] = uv23;
        keep[2] = uv23 & 0xFF00FF00;
        ch[2] &= 0x7F;
        ch[3] = (ch[3] >> 16) & 0x7F;
        ch[0] += arg1;
        ch[1] += arg1;
        ch[2] += arg1;
        ch[3] += arg1;
        if (ch[0] >= 0x80 || ch[1] >= 0x80 || ch[2] >= 0x80 || ch[3] >= 0x80) {
            ch[0] -= 0x40;
            ch[1] -= 0x40;
            ch[2] -= 0x40;
            ch[3] -= 0x40;
        }
        ch[0] &= 0x7F;
        ch[1] &= 0x7F;
        ch[2] &= 0x7F;
        ch[3] = (ch[3] & 0x7F) << 16;
        gouraudTexQuad->uv0 = keep[0] | ch[0];
        gouraudTexQuad->uv1 = keep[1] | ch[1];
        gouraudTexQuad->uv23 = keep[2] | ch[2] | ch[3];
        arg0 += sizeof(EffectEmitGouraudTexQuad) / sizeof(s32);
    }
}

void func_801936DC(EffectEntity *arg0, s16 arg1) {
    s16 count;
    BattleSpritePrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    func_800C96E4(&arg0->pos, arg1, arg0->unk054);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk04C;
    count = arg0->unk050;
    prim->flags = 0;
    prim->frame = count;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}
