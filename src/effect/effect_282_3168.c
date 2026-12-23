/**
 * @file effect_282_3168.c
 * @brief Evil-Eye
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "psxsdk/libc.h"
#include "effect/effect_282_3168.h"

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ u8 pad10[0x4];
} func_801A3230_scratch;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3734_arg0;

extern u8 D_801A8024[];
extern EffectAnimSet *D_801A80E4;
extern BattleEffectSlot *D_801A80E8;
extern func_800B2A84_List D_801A811C;
extern func_801A3734_arg0 D_801A812C;
extern s32 D_801A8144;
extern u8 *D_801A8154;
extern u8 D_801A8178[];

s32 func_801A3734(func_801A3734_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_282/nonmatchings/effect_282_3168", func_801A3168);

s32 func_801A3230(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    func_801A3230_scratch *spad;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;

    spad = func_800B3698(sizeof(func_801A3230_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 < 0) {
        func_800B36B8(sizeof(func_801A3230_scratch));
        return 1;
    }
    ApplyMatrixLV(&arg0->mtx, (VECTOR *)joint->mtx.t, &spad->unk0);
    arg2->vx = spad->unk0.vx + arg0->mtx.t[0];
    arg2->vy = spad->unk0.vy + arg0->mtx.t[1];
    arg2->vz = spad->unk0.vz + arg0->mtx.t[2];
    func_800B36B8(sizeof(func_801A3230_scratch));
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_282/nonmatchings/effect_282_3168", func_801A3320);

INCLUDE_ASM("asm/ovl/effect_282/nonmatchings/effect_282_3168", func_801A33D0);

INCLUDE_ASM("asm/ovl/effect_282/nonmatchings/effect_282_3168", func_801A3510);

INCLUDE_ASM("asm/ovl/effect_282/nonmatchings/effect_282_3168", func_801A3734);

func_800B2A84_List *func_801A39A0(EffectAnimSet *arg0) {
    func_801A3734_arg0 *task;

    func_800BB084(D_801A8178);
    D_801A8154 = D_801A8178;
    D_801A8144 = rand();
    D_801A80E4 = arg0;
    D_801A80E8 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A811C, &D_801A812C, sizeof(D_801A812C), 1);
    task = func_800B2A84(&D_801A811C, func_801A3734);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A8024);
    return &D_801A811C;
}
