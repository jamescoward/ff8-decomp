/**
 * @file effect_120_3028.c
 * @brief Petrify Stare
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/lib/pose.h"
#include "effect/effect_120_20E0.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_120_3028.h"

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ SVECTOR unk10;
    /** 0x018 */ SVECTOR unk18;
    /** 0x020 */ BattleEffectSlot *unk20;
    /** 0x024 */ s32 unk24[80];
    /** 0x164 */ s32 unk164[317];
} func_801A3028_arg0;

typedef struct {
    /** 0x000 */ func_801A3028_arg0 unk0;
    /** 0x658 */ u8 unk658[2][0x18000];
} D_801A9BB8_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3254_arg0;

extern EffectPoseModel D_801A3514;
extern EffectPoseModel D_801A5B3C;
extern u8 D_801A98F8[];
extern u8 D_801A9A20[];
extern func_800B2A84_List D_801A9B98;
extern func_800B2A84_List D_801A9BA8;
extern D_801A9BB8_Struct D_801A9BB8;
extern s32 D_801DA210;
extern EffectAnimSet *D_801DA214;
extern BattleEffectSlot *D_801DA218;
extern func_801A3254_arg0 D_801DA220;
extern D_801A9BB8_Struct *D_801DA238;

s32 func_801A3028(func_801A3028_arg0 *arg0);
s32 func_801A3254(func_801A3254_arg0 *arg0);

s32 func_801A3028(func_801A3028_arg0 *arg0) {
    func_801A2274_arg2 req;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    SVECTOR pos;
    u32 time;

    if (arg0->unkC < 10) {
        func_800B3960(D_801DA218, FUNC_800B3960_UNK_F0, 0, &arg0->unk10);
    }
    req.unk0.vx = arg0->unk10.vx + (-rsin(D_801DA218->facing) >> 4);
    req.unk0.vz = arg0->unk10.vz + (-rcos(D_801DA218->facing) >> 4);
    req.unk0.vy = arg0->unk10.vy;
    req.unk8 = -(D_801DA218->unk026 + 0x800) >> 5;
    req.unkC = (SVECTOR *)D_801DA238->unk658[0];
    effectPoseWalk(arg0->unk24, func_801A2274, (EffectDrawRequest *)&req);
    if (arg0->unkC == 4) {
        func_800C6D3C(0, 1, 0, 128);
    }
    time = arg0->unkC - 14;
    if (time < 100) {
        if (time == 0) {
            func_800C6DEC(arg0->unk20, &arg0->unk18);
        }
        req.unk0 = arg0->unk18;
        req.unk8 = -(arg0->unk20->unk026 + 0x800) >> 5;
        req.unkC = (SVECTOR *)D_801DA238->unk658[0];
        effectPoseWalk(arg0->unk164, func_801A2274, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(D_801DA218, &pos);
        func_800C4784(D_801A9A20, 256, &pos);
    }
    if (arg0->unkC == 42) {
        func_800BFE1C(D_801DA214->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 49) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A3254(func_801A3254_arg0 *arg0) {
    func_801A3028_arg0 *task;
    BattleEffectSlot *target;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801DA234 = D_801DA238->unk658[0];
    } else {
        arg0->unk10 = 1;
        D_801DA234 = D_801DA238->unk658[1];
    }
    D_801DA210 = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A9B98, &D_801DA238->unk0, sizeof(D_801DA238->unk0), 1);
        }
        if (arg0->unkE <= D_801DA214->anims->unk011) {
            target = &D_800EF2D0[D_801DA214->anims[arg0->unkE].parts->half[0].unk0];
            task = func_800B2A84(&D_801A9B98, func_801A3028);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3028_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unkE = arg0->unkE;
                task->unk20 = target;
                effectPoseInit(&D_801A3514, task->unk24, sizeof(task->unk24));
                effectPoseInit(&D_801A5B3C, task->unk164, sizeof(task->unk164));
                arg0->unkE++;
            }
        }
    }
    running = func_800B2B68(&D_801A9B98);
    func_800C6DB4(D_801DA210, 0);
    if (arg0->unkF != 0 && running == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A3444(EffectAnimSet *arg0) {
    func_801A3254_arg0 *task;

    func_800BB084(&D_801A9BB8);
    D_801DA238 = &D_801A9BB8;
    D_801DA214 = arg0;
    D_801DA218 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A9BA8, &D_801DA220, sizeof(D_801DA220), 1);
    task = func_800B2A84(&D_801A9BA8, func_801A3254);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A98F8);
    return &D_801A9BA8;
}
