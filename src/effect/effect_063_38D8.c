#include "common.h"
#include "effect/effect_063_38D8.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_801A46EC_arg0;

POLY_F4 *func_801A3E48(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

extern EffectAnimSet *D_801AD570;
extern BattleEffectSlot *D_801AD574;
extern BattleEffectSlot *D_801AD578;
extern func_800B2A84_List D_801AD59C;
extern func_801A46EC_arg0 D_801AD5AC;
extern void *D_801AD5EC;
extern u8 D_801AD5F0[];
extern u8 D_801A49A0[];

s32 func_801A46EC(func_801A46EC_arg0 *arg0);

static void func_801A39CC(s32 arg0, s32 arg1, s32 arg2, SVECTOR *arg3);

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

static void func_801A39CC(s32 arg0, s32 arg1, s32 arg2, SVECTOR *arg3) {
    arg3->vy = -ratan2(arg0, arg2);
    arg3->vx = ratan2(arg1, SquareRoot0(arg0 * arg0 + arg2 * arg2)) & 0xFFF;
    arg3->vz = 0;
}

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

void func_801A3F04(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 end;
    s32 last;

    if (arg0 < arg4) {
        D_801AD5BC = func_801A3E48(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, D_801AD5BC);
    } else {
        end = arg5 + arg4;
        if (arg0 < end) {
            D_801AD5BC = func_801A3E48(arg1, arg2, arg3, ONE, D_801AD5BC);
        } else {
            last = end - 1;
            D_801AD5BC = func_801A3E48(arg1, arg2, arg3, ONE - ((arg0 - last) << 12) / arg6, D_801AD5BC);
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_063/nonmatchings/effect_063_38D8", func_801A3FD4);

INCLUDE_ASM("asm/ovl/effect_063/nonmatchings/effect_063_38D8", func_801A46EC);

func_800B2A84_List *func_801A489C(EffectAnimSet *arg0) {
    func_801A46EC_arg0 *task;

    func_800BB084(&D_801AD5F0);
    D_801AD5EC = &D_801AD5F0;
    D_801AD570 = arg0;
    D_801AD574 = &D_800EF2D0[arg0->slot];
    D_801AD578 = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    func_800B2A00(&D_801AD59C, &D_801AD5AC, sizeof(D_801AD5AC), 1);
    task = func_800B2A84(&D_801AD59C, func_801A46EC);
    effectFillWords((s32 *)&task->unkC, 0, 1);
    func_800C3BE0(D_801A49A0);
    return &D_801AD59C;
}
