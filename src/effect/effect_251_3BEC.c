/**
 * @file effect_251_3BEC.c
 * @brief Demon Slice
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "effect/effect_251_3BEC.h"

POLY_F4 *func_801A3BEC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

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

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_3BEC", func_801A3D78);

INCLUDE_ASM("asm/ovl/effect_251/nonmatchings/effect_251_3BEC", func_801A3DFC);
