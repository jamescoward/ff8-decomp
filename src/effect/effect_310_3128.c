/**
 * @file effect_310_3128.c
 * @brief Holy War-trial/Holy War
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/effect_310.h"
#include "effect/effect_310_21B0.h"
#include "effect/effect_310_3128.h"
#include "effect/lib/fill.h"
#include "effect/lib/func_801A0020.h"
#include "effect/lib/pose.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
} func_801A3128_arg0_Unk14;

#define FUNC_801A3128_ARG0_UNK14_COUNT 16

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ func_801A3128_arg0_Unk14 unk14[FUNC_801A3128_ARG0_UNK14_COUNT];
    /** 0x114 */ SVECTOR unk114;
    /** 0x11C */ s32 unk11C[79];
    /** 0x258 */ s32 unk258[2][47];
} func_801A3128_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ EffectPrimBuild unk20;
    /** 0x78 */ VECTOR unk78;
} func_801A3128_work;

typedef struct {
    /** 0x0000 */ func_801A3128_arg0 unk0[6];
    /** 0x16E0 */ u8 unk16E0[2][0x10000];
} D_801A4CE8_Struct;

extern D_801A4CE8_Struct D_801A4CE8;

extern D_801A4CE8_Struct *D_801A4CE4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A34C8_arg0;

extern func_801A34C8_arg0 D_801A4CCC;

extern func_800B2A84_List D_801A4CAC;

extern func_800B2A84_List D_801A4CBC;

extern BattleEffectSlot *D_801A4CA8;

extern EffectAnimSet *D_801A4CA4;

extern EffectPoseModel D_801A383C;

extern EffectPoseModel D_801A40C4;

extern s32 D_801A4880[];

extern u8 D_801A4B38[];

static s32 func_801A3128(func_801A3128_arg0 *arg0);

s32 func_801A34C8(func_801A34C8_arg0 *arg0);

#ifdef NON_MATCHING
static s32 func_801A3128(func_801A3128_arg0 *arg0) {
    func_801A22B4_arg2 req;
    func_801A3128_work *work;
    func_801A3128_arg0_Unk14 *piece;
    u32 time;
    u32 step;
    s32 angle;
    s32 radius;
    s32 frame;
    s32 i;

    time = arg0->unkC;
    if (time < 18) {
        step = (time << 12) / 18;
        radius = (s32)(ONE - step) * arg0->unkE / ONE;
        angle = step >> 1;
        for (i = 0; i < 2; i++) {
            req.unk0.vx = arg0->unk114.vx + radius * rsin(angle) / ONE;
            req.unk0.vz = arg0->unk114.vz + radius * rcos(angle) / ONE;
            req.unk0.vy = arg0->unk114.vy;
            angle += 0x800;
            req.unk18 = 0;
            req.unk1C = (SVECTOR *)D_801A4CE4->unk16E0;
            req.unk8.vx = req.unk8.vy = req.unk8.vz = arg0->unkE;
            effectPoseWalk(arg0->unk258[i], func_801A22B4, (EffectDrawRequest *)&req);
        }
    }
    time = arg0->unkC;
    if (time < 40) {
        req.unk0 = arg0->unk114;
        req.unk18 = -arg0->unkE / 8;
        req.unk1C = (SVECTOR *)D_801A4CE4->unk16E0;
        req.unk8.vx = req.unk8.vy = req.unk8.vz = arg0->unkE;
        effectPoseWalk(arg0->unk11C, func_801A22B4, (EffectDrawRequest *)&req);
    }
    frame = arg0->unkC;
    time = frame - 16;
    if (time < 20) {
        work = func_800B3698(sizeof(func_801A3128_work));
        work->unk20.stream = D_801A4880;
        *(s32 *)&work->unk20.color = 0;
        if (time < 6) {
            work->unk20.depth = ONE - (time << 12) / 5;
        } else {
            work->unk20.depth = (u32)((frame - 21) << 12) / 15;
        }
        work->unk20.flags = 0xF0;
        work->unk20.unk018 = -arg0->unkE / 8;
        for (i = 0; i < FUNC_801A3128_ARG0_UNK14_COUNT; i++) {
            piece = &arg0->unk14[i];
            RotMatrix(&piece->unk0, &work->unk0);
            work->unk78.vx = work->unk78.vy = work->unk78.vz = arg0->unkE;
            ScaleMatrix(&work->unk0, &work->unk78);
            work->unk0.t[0] = arg0->unk114.vx;
            work->unk0.t[1] = arg0->unk114.vy;
            work->unk0.t[2] = arg0->unk114.vz;
            CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
            SetRotMatrix(&work->unk0);
            SetTransMatrix(&work->unk0);
            D_801A4CE0 = func_801A1C88(&work->unk20, D_800FA5E8->ot, 2, D_801A4CE0);
            piece->unk0.vx += piece->unk8.vx;
            piece->unk0.vy += piece->unk8.vy;
            piece->unk0.vz += piece->unk8.vz;
        }
        func_800B36B8(sizeof(func_801A3128_work));
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801A4B38, 0, 128);
    }
    if (arg0->unkC == 32) {
        func_801A0020(arg0->unk10);
    }
    arg0->unkC++;
    return (arg0->unkC >= 40) << 1;
}
#else
INCLUDE_ASM("asm/ovl/effect_310/nonmatchings/effect_310_3128", func_801A3128);
#endif

s32 func_801A34C8(func_801A34C8_arg0 *arg0) {
    func_801A3128_arg0 *task;
    BattleEffectSlot *slot;
    func_801A3128_arg0_Unk14 *piece;
    s32 running;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A4CE0 = D_801A4CE4->unk16E0[0];
    } else {
        arg0->unk10 = 1;
        D_801A4CE0 = D_801A4CE4->unk16E0[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A4CAC, D_801A4CE4->unk0, sizeof(D_801A4CE4->unk0[0]), 6);
        }
        if (arg0->unkE < D_801A4CA4->anims->unk010) {
            task = func_800B2A84(&D_801A4CAC, func_801A3128);
            slot = &D_800EF2D0[D_801A4CA4->anims->parts[arg0->unkE].half[0].unk0];
            task->unkC = 0;
            task->unk10 = slot;
            task->unkE = (slot->unk026 >> 1) + 0x400;
            func_800C6DEC(slot, &task->unk114);
            task->unk114.vy = slot->unk024 + slot->unk092 / 2 + slot->unk092 / 8;
            effectPoseInit(&D_801A383C, task->unk11C, sizeof(task->unk11C));
            effectPoseInit(&D_801A40C4, task->unk258[0], sizeof(task->unk258[0]));
            effectPoseInit(&D_801A40C4, task->unk258[1], sizeof(task->unk258[1]));
            for (i = 0; i < FUNC_801A3128_ARG0_UNK14_COUNT; i++) {
                piece = &task->unk14[i];
                piece->unk0.vx = 0;
                piece->unk0.vy = (rand() & 0x7FF) - 0x400;
                piece->unk0.vz = i << 8;
                piece->unk8.vx = 0;
                piece->unk8.vy = (rand() & 0x3F) - 32;
                piece->unk8.vz = (rand() & 0x3F) - 32;
            }
            arg0->unkE++;
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A4CAC);
        if (arg0->unkF != 0 && running == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    if (arg0->unkC >= 5) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A3778(EffectAnimSet *arg0) {
    func_801A34C8_arg0 *task;

    func_800BB084(&D_801A4CE8);
    D_801A4CE4 = &D_801A4CE8;
    D_801A4CA4 = arg0;
    D_801A4CA8 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A4CBC, &D_801A4CCC, sizeof(D_801A4CCC), 1);
    task = func_800B2A84(&D_801A4CBC, func_801A34C8);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    return &D_801A4CBC;
}
