/**
 * @file effect_251_3BEC.c
 * @brief Demon Slice
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "effect/effect_251_3BEC.h"
#include "effect/effect_251_4158.h"

// Pairs of a sine and a cosine.
extern s16 D_801B2CFC[];

POLY_F4 *func_801A3BEC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

void func_801A3DFC(func_801A2ABC_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

POLY_F4 *func_801A3BEC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

void func_801A3CA8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 end;
    s32 last;

    if (arg0 < arg4) {
        D_801B2724 = func_801A3BEC(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, D_801B2724);
    } else {
        end = arg5 + arg4;
        if (arg0 < end) {
            D_801B2724 = func_801A3BEC(arg1, arg2, arg3, ONE, D_801B2724);
        } else {
            last = end - 1;
            D_801B2724 = func_801A3BEC(arg1, arg2, arg3, ONE - ((arg0 - last) << 12) / arg6, D_801B2724);
        }
    }
}

void func_801A3D78(EffectVertexAnim *arg0) {
    SVECTOR *vert = arg0->frames;
    s32 low = vert->vy;
    s32 high = low;
    s32 y;
    s32 i = arg0->count;

    i--;
    // Ascending loops don't match.
    do {
        y = vert->vy;
        if (y < low) {
            low = y;
        } else if (y > high) {
            high = y;
        }
        vert++;
    } while (--i != 0);
    low = high - low;
    i = arg0->count;
    vert = arg0->frames;
    do {
        vert->pad = ((vert->vy - high) << 12) / low;
        vert++;
    } while (--i != 0);
}

#ifdef NON_MATCHING
void func_801A3DFC(func_801A2ABC_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    EffectVertexAnim *anim = (EffectVertexAnim *)arg0->unk0;
    SVECTOR *vert = anim->frames;
    SVECTOR *out = D_801B6CFC->unkA880;
    s16 *pair;
    s32 count = anim->count;
    s32 level;
    s32 x;
    s32 value;

    // An ascending loop doesn't match.
    do {
        level = (D_801B2CFC[vert->pad & 0xFFE] * arg2) >> 12;
        pair = &D_801B2CFC[((vert->pad + arg1) & 0xFFF) * 2];
        value = pair[0] * level;
        x = vert->vx;
        value = (s16)(value >> 12);
        x = x + value;
        x = x * arg3;
        out->vx = x >> 12;
        x = pair[1] * level;
        value = (s16)(x >> 12);
        x = vert->vz;
        x = x + value;
        value = x * arg3;
        out->vz = value >> 12;
        value = vert->vy * arg4;
        out->vy = value >> 12;
        vert++;
        out++;
    } while (--count != 0);
    arg0->unk4 = (u32 *)D_801B6CFC->unkA880;
}
#else
INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_3BEC", func_801A3DFC);
#endif
