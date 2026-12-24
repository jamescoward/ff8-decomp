#include "common.h"
#include "effect/effect_318_32F4.h"
#include "effect/lib/fill.h"

extern func_800B2A84_List D_801AB9CC;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ EffectJoint *unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u8 pad1A[0x2];
} func_801A35FC_arg0;

s32 func_801A35FC(func_801A35FC_arg0 *arg0);

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801ABA34_data;

extern D_801ABA34_data D_801ABA34;

extern D_801ABA34_data *D_801ABA30;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A467C_arg0;

extern func_801A467C_arg0 D_801AB9FC;

extern func_800B2A84_List D_801AB9EC;

extern BattleEffectSlot *D_801AB9B8;

extern EffectAnimSet *D_801AB9B4;

extern u8 D_801A4AD0[];

s32 func_801A467C(func_801A467C_arg0 *arg0);

void func_801A32F4(SVECTOR *arg0, SVECTOR *arg1) {
    s32 scale = rcos(arg0->vx);

    arg1->vy = -rsin(arg0->vx);
    arg1->vx = (rsin(arg0->vy) * scale) >> 12;
    arg1->vz = (-rcos(arg0->vy) * scale) >> 12;
}

void func_801A3384(SVECTOR *arg0, SVECTOR *arg1) {
    s32 scale;

    arg1->vz = rcos(arg0->vx);
    scale = -rsin(arg0->vx);
    arg1->vx = (rsin(arg0->vz) * scale) >> 12;
    arg1->vy = (-rcos(arg0->vz) * scale) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3410);

s32 func_801A35FC(func_801A35FC_arg0 *arg0) {
    VECTOR scale;

    arg0->unk10--;
    if (arg0->unk10 <= 0) {
        arg0->unk10 = 0;
        arg0->unk12 += arg0->unk14;
        if (arg0->unk12 > ONE) {
            arg0->unk12 = ONE;
        }
        arg0->unk16 += arg0->unk18;
        if (arg0->unk16 > ONE) {
            arg0->unk16 = ONE;
        }
        if (arg0->unk16 >= ONE && arg0->unk12 >= ONE) {
            return 2;
        }
    }
    scale.vx = scale.vy = arg0->unk16;
    scale.vz = arg0->unk12;
    ScaleMatrix(&arg0->unkC->mtx, &scale);
    return 0;
}

void func_801A36E0(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    func_801A35FC_arg0 *task = func_800B2A84(&D_801AB9CC, func_801A35FC);
    EffectSkeleton *skeleton = D_801AB9B8->unk060.mesh->skeleton;

    task->unk10 = arg1;
    task->unk18 = arg2;
    task->unk14 = arg3;
    task->unk12 = 0;
    task->unk16 = 0;
    task->unkC = &skeleton->joints[arg0];
}

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3780);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3B90);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3CF4);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3D90);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3EC0);

INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A467C);

func_800B2A84_List *func_801A48BC(EffectAnimSet *arg0) {
    func_801A467C_arg0 *task;

    func_800BB084(&D_801ABA34);
    D_801ABA30 = &D_801ABA34;
    D_801AB9B4 = arg0;
    D_801AB9B8 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AB9EC, &D_801AB9FC, sizeof(D_801AB9FC), 1);
    task = func_800B2A84(&D_801AB9EC, func_801A467C);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A4AD0);
    return &D_801AB9EC;
}
