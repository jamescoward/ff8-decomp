/**
 * @file effect_226_31C0.c
 * @brief White Wind
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/lib/pose.h"
#include "effect/effect_226_20E0.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_226_31C0.h"

// A matrix whose rotation is copied as words, the last one a halfword.
typedef struct {
    /** 0x00 */ s32 words[4];
    /** 0x10 */ s16 unk10;
} func_801A3290_rot;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s32 unk18[158];
} func_801A333C_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ SVECTOR unk10;
    /** 0x018 */ s32 unk18[98];
    /** 0x1A0 */ SVECTOR unk1A0;
    /** 0x1A8 */ s32 unk1A8[101];
} func_801A3408_arg0;

typedef struct {
    /** 0x000 */ func_801A333C_arg0 unk0[3];
    /** 0x7B0 */ func_801A3408_arg0 unk7B0;
    /** 0xAEC */ SVECTOR unkAEC[124];
    /** 0xECC */ u8 unkECC[2][0x10000];
} D_801A7254_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3890_arg0;

extern EffectPoseModel D_801A3ABC;
extern EffectPoseModel D_801A5B54;
extern EffectPoseModel D_801A65BC;
extern u8 D_801A6FEC[];
extern u8 D_801A705C[];
extern EffectAnimSet *D_801A71E0;
extern BattleEffectSlot *D_801A71E4;
extern func_800B2A84_List D_801A71E8;
extern func_800B2A84_List D_801A71F8;
extern func_800B2A84_List D_801A7208;
extern func_801A3890_arg0 D_801A7218;
extern D_801A7254_Struct *D_801A7230;
extern D_801A7254_Struct D_801A7254;

s32 func_801A333C(func_801A333C_arg0 *arg0);
s32 func_801A3408(func_801A3408_arg0 *arg0);
s32 func_801A3890(func_801A3890_arg0 *arg0);

void func_801A31C0(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801A71E0->anims->unk010; i++) {
        if (D_801A71E0->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801A71E0->anims->parts[i]);
        }
    }
}

void func_801A3290(MATRIX *arg0) {
    ((func_801A3290_rot *)arg0)->words[0] = ((func_801A3290_rot *)&D_800F02C8)->words[0];
    ((func_801A3290_rot *)arg0)->words[1] = ((func_801A3290_rot *)&D_800F02C8)->words[1];
    ((func_801A3290_rot *)arg0)->words[2] = ((func_801A3290_rot *)&D_800F02C8)->words[2];
    ((func_801A3290_rot *)arg0)->words[3] = ((func_801A3290_rot *)&D_800F02C8)->words[3];
    arg0->m[2][2] = D_800F02C8.m[2][2];
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)arg0->t, (VECTOR *)arg0->t);
    arg0->t[0] += D_800F02C8.t[0];
    arg0->t[1] += D_800F02C8.t[1];
    arg0->t[2] += D_800F02C8.t[2];
}

s32 func_801A333C(func_801A333C_arg0 *arg0) {
    func_801A2398_arg2 req;
    VECTOR size;

    req.unk0.t[0] = arg0->unk10.vx;
    req.unk0.t[1] = arg0->unk10.vy;
    req.unk0.t[2] = arg0->unk10.vz;
    func_801A3290(&req.unk0);
    size.vx = size.vy = size.vz = (arg0->unkC->unk026 / 2 + 0x400) * 4;
    ScaleMatrix(&req.unk0, &size);
    req.unk20 = -0x80;
    req.unk24 = D_801A7230->unkAEC;
    if (effectPoseWalk(arg0->unk18, func_801A2398, (EffectDrawRequest *)&req) == 0) {
        func_801A31C0(arg0->unkC);
        return 2;
    }
    return 0;
}

s32 func_801A3408(func_801A3408_arg0 *arg0) {
    func_801A2398_arg2 req;
    VECTOR size;
    func_801A333C_arg0 *task;
    BattleEffectSlot *target;
    u32 time;
    s32 i;

    time = arg0->unkC;
    if (time < 22) {
        if (time == 0) {
            func_800C6DEC(D_801A71E4, &arg0->unk10);
            arg0->unk10.vy = D_801A71E4->unk024 + (D_801A71E4->unk092 * 2 / 3 + D_801A71E4->unk092 / 2) / 2;
            effectPoseInit(&D_801A65BC, arg0->unk18, sizeof(arg0->unk18));
        }
        req.unk0.t[0] = arg0->unk10.vx;
        req.unk0.t[1] = arg0->unk10.vy;
        req.unk0.t[2] = arg0->unk10.vz;
        func_801A3290(&req.unk0);
        size.vx = size.vy = size.vz = (D_801A71E4->unk026 / 2 + 0x400) * 4;
        ScaleMatrix(&req.unk0, &size);
        req.unk20 = -0x80;
        req.unk24 = D_801A7230->unkAEC;
        effectPoseWalk(arg0->unk18, func_801A2398, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 7;
    if (time < 22) {
        if (time == 0) {
            arg0->unk1A0.vz = 0;
            for (i = 0; i < D_801A71E0->anims->unk010; i++) {
                // The match needs the address taken here; indexing alone reorders the loop setup.
                arg0->unk1A0.vz += (&D_800EF2D0[D_801A71E0->anims->parts[i].half[0].unk0])->pos.vz;
            }
            arg0->unk1A0.vz /= D_801A71E0->anims->unk010;
            arg0->unk1A0.vx = 0;
            arg0->unk1A0.vy = D_801A71E4->unk024 + (D_801A71E4->unk092 * 2 / 3 + D_801A71E4->unk092 / 2) / 2;
            effectPoseInit(&D_801A5B54, arg0->unk1A8, sizeof(arg0->unk1A8));
        }
        req.unk0.t[0] = arg0->unk1A0.vx;
        req.unk0.t[1] = arg0->unk1A0.vy;
        req.unk0.t[2] = arg0->unk1A0.vz;
        req.unk0.m[0][0] = ONE;
        req.unk0.m[1][1] = req.unk0.m[2][2] = ONE / 2;
        req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = D_801A7230->unkAEC;
        effectPoseWalk(arg0->unk1A8, func_801A2398, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801A705C, 0, 128);
    }
    time = arg0->unkC - 19;
    if (time < 12 && (time & 3) == 0) {
        time >>= 2;
        if (time < D_801A71E0->anims->unk010) {
            task = func_800B2A84(&D_801A7208, func_801A333C);
            if (task != NULL) {
                target = &D_800EF2D0[D_801A71E0->anims->parts[time].half[0].unk0];
                task->unkC = target;
                func_800C6DEC(target, &task->unk10);
                task->unk10.vy = target->unk024 + (target->unk092 * 2 / 3 + target->unk092 / 2) / 2;
                effectPoseInit(&D_801A3ABC, task->unk18, sizeof(task->unk18));
            }
        }
    }
    arg0->unkC++;
    return arg0->unkC > 28 ? 2 : 0;
}

s32 func_801A3890(func_801A3890_arg0 *arg0) {
    func_801A3408_arg0 *task;
    s32 running;
    s32 hits;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A722C = D_801A7230->unkECC[0];
    } else {
        arg0->unk10 = 1;
        D_801A722C = D_801A7230->unkECC[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A71E8, &D_801A7230->unk7B0, sizeof(D_801A7230->unk7B0), 1);
            func_800B2A00(&D_801A7208, D_801A7230->unk0, sizeof(D_801A7230->unk0[0]), 3);
            task = func_800B2A84(&D_801A71E8, func_801A3408);
            task->unkC = 0;
        }
    }
    if (arg0->unkF != 0) {
        func_801A20E0(&D_800F02C8, &D_801A7234);
        running = func_800B2B68(&D_801A71E8);
        hits = func_800B2B68(&D_801A7208);
        if (arg0->unkF != 0 && running == 0 && hits == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A39EC(EffectAnimSet *arg0) {
    func_801A3890_arg0 *task;

    func_800BB084(&D_801A7254);
    D_801A7230 = &D_801A7254;
    D_801A71E0 = arg0;
    D_801A71E4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A71F8, &D_801A7218, sizeof(D_801A7218), 1);
    task = func_800B2A84(&D_801A71F8, func_801A3890);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A6FEC);
    return &D_801A71F8;
}
