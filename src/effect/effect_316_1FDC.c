#include "common.h"
#include "effect/effect_316_1FDC.h"
#include "battle/bc_object16.h"

POLY_F4 *func_801A1FDC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

POLY_F4 *func_801A1FDC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

static POLY_F4 *func_801A2098(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, POLY_F4 *arg6) {
    s32 last;

    if (arg0 >= arg4) {
        last = arg4 - 1;
        return func_801A1FDC(arg1, arg2, arg3, ONE - ((arg0 - last) << 12) / arg5, arg6);
    }
    return func_801A1FDC(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg6);
}

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2120);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2530);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2694);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2730);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A27DC);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A28C8);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2908);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2BE8);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2D80);
