#include "common.h"
#include "effect/effect_063_38D8.h"
#include "psxsdk/inline_c.h"

extern BattleEffectSlot *D_801AD574;

void func_801A38D8(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801AD574->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801AD574->unk060);
    CompMatrix(&D_801AD574->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

INCLUDE_ASM("asm/ovl/effect_063/nonmatchings/effect_063_38D8", func_801A39CC);

INCLUDE_ASM("asm/ovl/effect_063/nonmatchings/effect_063_38D8", func_801A3A5C);

static void func_801A3C8C(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_063/nonmatchings/effect_063_38D8", func_801A3D14);

POLY_F4 *func_801A3E48(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

INCLUDE_ASM("asm/ovl/effect_063/nonmatchings/effect_063_38D8", func_801A3F04);

INCLUDE_ASM("asm/ovl/effect_063/nonmatchings/effect_063_38D8", func_801A3FD4);

INCLUDE_ASM("asm/ovl/effect_063/nonmatchings/effect_063_38D8", func_801A46EC);

INCLUDE_ASM("asm/ovl/effect_063/nonmatchings/effect_063_38D8", func_801A489C);
