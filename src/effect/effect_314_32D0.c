#include "common.h"
#include "effect/effect_314_32D0.h"
#include "psxsdk/inline_c.h"

extern BattleEffectSlot *D_801A8C28;

extern s32 D_801A8C74;

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A32D0);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A3CA0);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A3E50);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A3FF0);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A4120);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A4554);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A4B48);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A4D8C);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A4EE4);

void func_801A50D4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    SVECTOR pos;
    EffectJoint *parent;
    EffectJoint *joints = D_801A8C28->unk060.mesh->skeleton->joints;
    EffectJoint *joint = &joints[arg0];

    *(s32 *)&pos = 0; // vx and vy
    if (joint->unk000 >= 0) {
        parent = joints + joint->unk000;
        pos.vz = parent->unk002 * arg1 >> 12;
    } else {
        pos.vz = 0;
    }
    SetRotMatrix(&joint->mtx);
    SetTransMatrix(&joint->mtx);
    gte_ldv0(&pos);
    gte_rt();
    gte_stsv(arg2);
}

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A51AC);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5258);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5344);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5384);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5758);

static s32 func_801A592C(void) {

    D_801A8C74 = (D_801A8C74 * 128 - D_801A8C74 - D_801A8C74 - D_801A8C74 + 14) & 0x7FFF;
    return D_801A8C74;
}

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5958);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A59C0);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5A28);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5AC8);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A6294);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A64B4);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A657C);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A6718);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A67C8);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A6D18);

POLY_F4 *func_801A6DA4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A6E60);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A6EE8);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A72D4);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A744C);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A74E8);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A7D1C);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A8024);
