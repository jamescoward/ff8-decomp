/**
 * @file effect_130_2FF8.c
 * @brief Eerie Sound Wave
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/effect_130_20E0.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_130_2FF8.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ BattleEffectSlot *unk14;
    /** 0x18 */ s32 unk18[42];
} func_801A30C8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ s32 unk1C[22];
} func_801A319C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10[3];
    /** 0x1C */ u8 unk1C[4];
    /** 0x20 */ s32 unk20[299];
} func_801A3344_arg0;

typedef struct {
    /** 0x000 */ func_801A30C8_arg0 unk0[3];
    /** 0x240 */ func_801A319C_arg0 unk240[12];
    /** 0x7B0 */ func_801A3344_arg0 unk7B0;
    /** 0xC7C */ SVECTOR unkC7C[96];
    /** 0xF7C */ u8 unkF7C[2][0x18000];
} D_801A6A34_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A35BC_arg0;

extern EffectPoseModel D_801A3964;
extern EffectPoseModel D_801A410C;
extern EffectPoseModel D_801A587C;
extern u8 D_801A67E0[];
extern u8 D_801A6954[];
extern func_800B2A84_List D_801A69F4;
extern func_800B2A84_List D_801A6A04;
extern func_800B2A84_List D_801A6A14;
extern func_800B2A84_List D_801A6A24;
extern D_801A6A34_Struct D_801A6A34;
extern EffectAnimSet *D_801BEE54;
extern BattleEffectSlot *D_801BEE58;
extern func_801A35BC_arg0 D_801BEE64;
extern D_801A6A34_Struct *D_801BEE7C;

s32 func_801A30C8(func_801A30C8_arg0 *arg0);
s32 func_801A319C(func_801A319C_arg0 *arg0);
s32 func_801A3344(func_801A3344_arg0 *arg0);
s32 func_801A35BC(func_801A35BC_arg0 *arg0);

void func_801A2FF8(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801BEE54->anims->unk010; i++) {
        if (D_801BEE54->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801BEE54->anims->parts[i]);
        }
    }
}

s32 func_801A30C8(func_801A30C8_arg0 *arg0) {
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    func_801A2274_arg2 req;
    s32 running;

    // m[2][2] is left unset, as in the original.
    req.unk0.m[0][0] = req.unk0.m[1][1] = ONE;
    req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20 = -0x80;
    req.unk24 = D_801BEE7C->unkC7C;
    running = effectPoseWalk(arg0->unk18, func_801A2274, (EffectDrawRequest *)&req);
    if (running == 0) {
        return 2;
    }
    if (running == 8) {
        func_801A2FF8(arg0->unk14);
    }
    return 0;
}

s32 func_801A319C(func_801A319C_arg0 *arg0) {
    SVECTOR pos;
    VECTOR dir;
    func_801A2274_arg2 req;
    func_801A30C8_arg0 *task;
    s32 weight;

    func_800C6DEC(arg0->unk10, &pos);
    dir.vx = pos.vx - arg0->unk14.vx;
    dir.vy = pos.vy - arg0->unk14.vy;
    dir.vz = pos.vz - arg0->unk14.vz;
    if (arg0->unkC < 24) {
        weight = rsin((arg0->unkC << 10) / 24);
        LoadAverageShort12(&arg0->unk14, &pos, ONE - weight, weight, &pos);
    }
    if ((*(s32 *)&arg0->unkC & 0xFFFFFF) == 0) {
        task = func_800B2A84(&D_801A69F4, func_801A30C8);
        if (task != NULL) {
            func_800C6DEC(arg0->unk10, &task->unkC);
            task->unk14 = arg0->unk10;
            effectPoseInit(&D_801A3964, task->unk18, sizeof(task->unk18));
        }
    }
    func_800B51F8(&dir, &req.unk0);
    req.unk0.t[0] = pos.vx;
    req.unk0.t[1] = pos.vy;
    req.unk0.t[2] = pos.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20 = 0;
    req.unk24 = D_801BEE7C->unkC7C;
    if (effectPoseWalk(arg0->unk1C, func_801A2274, (EffectDrawRequest *)&req) == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A3344(func_801A3344_arg0 *arg0) {
    SVECTOR pos;
    func_801A2274_arg2 req;
    func_801A319C_arg0 *task;
    u32 step;

    func_800B3960(D_801BEE58, 11, 0x4000, &pos);
    pos.vy -= 200;
    effectMatrixSetRotY(-D_801BEE58->facing, &req.unk0);
    req.unk0.t[0] = pos.vx;
    req.unk0.t[1] = pos.vy;
    req.unk0.t[2] = pos.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20 = -0x80;
    req.unk24 = D_801BEE7C->unkC7C;
    if (effectPoseWalk(arg0->unk20, func_801A2274, (EffectDrawRequest *)&req) == 0) {
        return 2;
    }
    if (arg0->unkC == 10) {
        func_800C4764(D_801A67E0, 0, 128);
    }
    func_800B3960(D_801BEE58, 11, FUNC_800B3960_ARG2_UNK1000, &pos);
    if (arg0->unkC < arg0->unkE * 12) {
        step = arg0->unkC % 12;
        if (step % 3 == 0) {
            task = func_800B2A84(&D_801A6A04, func_801A319C);
            if (task != NULL) {
                task->unkF = arg0->unk1C[arg0->unkC / 12];
                task->unk10 = arg0->unk10[arg0->unkC / 12];
                task->unkE = step != 9;
                task->unkC = 0;
                task->unk14 = pos;
                effectPoseInit(&D_801A587C, task->unk1C, sizeof(task->unk1C));
            }
        }
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A35BC(func_801A35BC_arg0 *arg0) {
    func_801A3344_arg0 *task;
    BattleEffectSlot *swap;
    s32 running;
    s32 shots;
    s32 hits;
    u8 index;
    s32 i;
    s32 j;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801BEE78 = D_801BEE7C->unkF7C[0];
    } else {
        arg0->unk10 = 1;
        D_801BEE78 = D_801BEE7C->unkF7C[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A6A14, &D_801BEE7C->unk7B0, sizeof(D_801BEE7C->unk7B0), 1);
            func_800B2A00(&D_801A6A04, D_801BEE7C->unk240, sizeof(D_801BEE7C->unk240[0]), 12);
            func_800B2A00(&D_801A69F4, D_801BEE7C->unk0, sizeof(D_801BEE7C->unk0[0]), 3);
            task = func_800B2A84(&D_801A6A14, func_801A3344);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3344_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            effectPoseInit(&D_801A410C, task->unk20, sizeof(task->unk20));
            task->unkE = D_801BEE54->anims->unk010;
            for (i = 0; i < task->unkE; i++) {
                task->unk1C[i] = i;
                task->unk10[i] = &D_800EF2D0[D_801BEE54->anims->parts[i].half[0].unk0];
            }
            for (i = 0; i < task->unkE - 1; i++) {
                for (j = i + 1; j < task->unkE; j++) {
                    if (task->unk10[i]->pos.vx < task->unk10[j]->pos.vx) {
                        swap = task->unk10[i];
                        task->unk10[i] = task->unk10[j];
                        task->unk10[j] = swap;
                        index = task->unk1C[i];
                        task->unk1C[i] = task->unk1C[j];
                        task->unk1C[j] = index;
                    }
                }
            }
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A6A14);
        shots = func_800B2B68(&D_801A6A04);
        hits = func_800B2B68(&D_801A69F4);
        if (arg0->unkF != 0 && running == 0 && shots == 0 && hits == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3894(EffectAnimSet *arg0) {
    func_801A35BC_arg0 *task;

    func_800BB084(&D_801A6A34);
    D_801BEE7C = &D_801A6A34;
    D_801BEE54 = arg0;
    D_801BEE58 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A6A24, &D_801BEE64, sizeof(D_801BEE64), 1);
    task = func_800B2A84(&D_801A6A24, func_801A35BC);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A6954);
    return &D_801A6A24;
}
