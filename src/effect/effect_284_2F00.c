/**
 * @file effect_284_2F00.c
 * @brief Micro Missiles
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_284_2F00.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ u8 pad10[0x4];
} func_801A3084_scratch;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3984_arg0;

extern u8 D_801A9168[];
extern EffectAnimSet *D_801A9500;
extern BattleEffectSlot *D_801A9504;
extern func_800B2A84_List D_801A9538;
extern func_801A3984_arg0 D_801A9548;
extern u8 *D_801A9580;
extern u8 D_801A9584[];

s32 func_801A3984(func_801A3984_arg0 *arg0);

void func_801A2F00(SVECTOR *arg0, VECTOR *arg1) {
    s32 index = arg0->pad;
    EffectJoint *joints = D_801A9504->unk060.mesh->skeleton->joints;
    MATRIX *mtx = &joints[index].mtx;

    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

void func_801A2F90(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 scale = rcos(arg0);

    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * scale) >> 12;
    arg2->vz = (-rcos(arg1) * scale) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A3018);

s32 func_801A3084(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    func_801A3084_scratch *spad;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;

    spad = func_800B3698(sizeof(func_801A3084_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 < 0) {
        func_800B36B8(sizeof(func_801A3084_scratch));
        return 1;
    }
    ApplyMatrixLV(&arg0->mtx, (VECTOR *)joint->mtx.t, &spad->unk0);
    arg2->vx = spad->unk0.vx + arg0->mtx.t[0];
    arg2->vy = spad->unk0.vy + arg0->mtx.t[1];
    arg2->vz = spad->unk0.vz + arg0->mtx.t[2];
    func_800B36B8(sizeof(func_801A3084_scratch));
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A3174);

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A3278);

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A3398);

INCLUDE_ASM("asm/ovl/effect_284/nonmatchings/effect_284_2F00", func_801A3984);

func_800B2A84_List *func_801A3DC4(EffectAnimSet *arg0) {
    func_801A3984_arg0 *task;

    func_800BB084(D_801A9584);
    D_801A9580 = D_801A9584;
    D_801A9500 = arg0;
    D_801A9504 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A9538, &D_801A9548, sizeof(D_801A9548), 1);
    task = func_800B2A84(&D_801A9538, func_801A3984);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A9168);
    return &D_801A9538;
}
