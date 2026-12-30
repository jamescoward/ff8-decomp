/**
 * @file effect_137_40B4.c
 * @brief Oil Blast
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "effect/effect_137.h"
#include "effect/effect_137_31DC.h"
#include "effect/effect_137_40B4.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x10 - 0xE];
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ SVECTOR unk1C;
    /** 0x024 */ u8 pad24[0x2C - 0x24];
    /** 0x02C */ SVECTOR unk2C;
    /** 0x034 */ SVECTOR unk34;
    /** 0x03C */ SVECTOR unk3C;
    /** 0x044 */ MATRIX unk44;
    /** 0x064 */ MATRIX unk64;
    /** 0x084 */ s32 unk84[0x40 / 4];
    /** 0x0C4 */ s32 unkC4[0x40 / 4];
    /** 0x104 */ s32 unk104[0x1A0 / 4];
    /** 0x2A4 */ s32 unk2A4[0x2FC / 4];
} func_801A40B4_arg0; /* 0x5A0 */

#define D_801ADEAC_UNK0_COUNT 60
#define D_801ADEAC_UNK870_COUNT 32
#define D_801ADEAC_UNKDF0_COUNT 1

typedef struct {
    /** 0x0000 */ func_801A00A8_arg0 unk0[D_801ADEAC_UNK0_COUNT];
    /** 0x0870 */ func_801A01B8_arg0 unk870[D_801ADEAC_UNK870_COUNT];
    /** 0x0DF0 */ func_801A40B4_arg0 unkDF0[D_801ADEAC_UNKDF0_COUNT];
    /** 0x1390 */ SVECTOR unk1390[89];
    /** 0x1658 */ u8 unk1658[2][0x10000];
} D_801ADEAC_data;

extern D_801ADEAC_data *D_801D6EF4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
} func_801A4908_arg0;

extern func_801A4908_arg0 D_801D6EDC;

extern BattleEffectSlot *D_801D6ED0;

extern EffectAnimSet *D_801D6ECC;

extern D_801ADEAC_data D_801ADEAC;

extern func_800B2A84_List D_801ABE78;

extern u8 D_801ABAF8[];

extern u8 D_801ABD4C[];

extern func_801A106C_arg0_unk0 D_801A4CE8;

extern EffectPoseModel D_801A6800;

extern EffectPoseModel D_801A6EC8;

extern EffectPoseModel D_801A87B0;

extern func_800B2A84_List D_801ABE48;

extern func_800B2A84_List D_801ABE58;

extern func_800B2A84_List D_801ABE68;

extern MATRIX D_801ABE88;

s32 func_801A4908(func_801A4908_arg0 *arg0);

static s32 func_801A40B4(func_801A40B4_arg0 *arg0) {
    u32 time;

    time = arg0->unkC - 18;
    if (time < 9) {
        func_801A3370_arg2 req;

        if (time == 0) {
            func_800B3960(D_801D6ED0, 30, 0, &arg0->unk2C);
            arg0->unk2C.vy = 0;
            func_800B3960(D_801D6ED0, 28, 0, &arg0->unk34);
            arg0->unk34.vy = 0;
            effectPoseInit(&D_801A6800, arg0->unk84, sizeof(arg0->unk84));
            effectPoseInit(&D_801A6800, arg0->unkC4, sizeof(arg0->unkC4));
        }
        // The rotation is copied a word at a time.
        {
            s32 row0 = *(s32 *)&D_800F02C8.m[0][0];
            s32 row1 = *(s32 *)&D_800F02C8.m[0][2];
            s32 row2 = *(s32 *)&D_800F02C8.m[1][1];
            s32 row3 = *(s32 *)&D_800F02C8.m[2][0];
            s16 row4 = D_800F02C8.m[2][2];

            *(s32 *)&req.unk0.m[0][0] = row0;
            *(s32 *)&req.unk0.m[0][2] = row1;
            *(s32 *)&req.unk0.m[1][1] = row2;
            *(s32 *)&req.unk0.m[2][0] = row3;
            req.unk0.m[2][2] = row4;
        }
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&arg0->unk2C);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(req.unk0.t);
        req.unk0.t[0] += D_800F02C8.t[0];
        req.unk0.t[1] += D_800F02C8.t[1];
        req.unk0.t[2] += D_800F02C8.t[2];
        req.unk24 = 0;
        req.unk28 = D_801D6EF4->unk1390;
        effectPoseWalk(arg0->unk84, func_801A3370, (EffectDrawRequest *)&req);
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&arg0->unk34);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(req.unk0.t);
        req.unk0.t[0] += D_800F02C8.t[0];
        req.unk0.t[1] += D_800F02C8.t[1];
        req.unk0.t[2] += D_800F02C8.t[2];
        effectPoseWalk(arg0->unkC4, func_801A3370, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 21;
    if (time < 20) {
        func_801A3370_arg2 req;

        if (time == 0) {
            func_800B3960(D_801D6ED0, 19, 0, &arg0->unk3C);
            arg0->unk3C.vy = 0;
            effectPoseInit(&D_801A6EC8, arg0->unk104, sizeof(arg0->unk104));
        }
        effectMatrixSetRotY(D_801D6ED0->facing, &req.unk0);
        req.unk0.t[0] = arg0->unk3C.vx;
        req.unk0.t[1] = arg0->unk3C.vy;
        req.unk0.t[2] = arg0->unk3C.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = 0;
        req.unk28 = D_801D6EF4->unk1390;
        effectPoseWalk(arg0->unk104, func_801A3370, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 21;
    if (time < 8) {
        MATRIX m;
        SVECTOR pos;
        func_801A106C_arg0 *work;
        func_801A01B8_arg0 *drop;
        SVECTOR *speed;
        u32 step;
        s32 angle;
        s32 i;

        if (time == 0) {
            VECTOR dir;

            dir.vx = arg0->unk1C.vx - arg0->unk3C.vx;
            dir.vz = arg0->unk3C.vz - arg0->unk1C.vz;
            dir.vy = 0;
            func_800B51F8(&dir, &arg0->unk44);
            arg0->unk14.vx = arg0->unk3C.vx + (arg0->unk44.m[0][2] >> 4);
            arg0->unk14.vy = 0;
            arg0->unk14.vz = arg0->unk3C.vz + (arg0->unk44.m[2][2] >> 4);
        }
        step = time << 12;
        step /= 8;
        D_801ABE88.m[0][0] = D_801ABE88.m[1][1] = D_801ABE88.m[2][2] = rsin(step >> 2) + 0x400;
        MulMatrix0(&arg0->unk44, &D_801ABE88, &m);
        pos.vx = arg0->unk1C.vx;
        pos.vz = arg0->unk1C.vz;
        pos.vy = 0;
        LoadAverageShort12(&arg0->unk14, &pos, ONE - step, step, &pos);
        m.t[0] = pos.vx;
        m.t[1] = pos.vy;
        m.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        work = func_800B3698(sizeof(func_801A106C_arg0));
        work->unk0 = &D_801A4CE8;
        work->unk8.x = work->unk8.y = 0;
        work->unk8.w = work->unk8.h = 256;
        work->unk10.x = work->unk10.y = 0;
        work->unk10.w = 128;
        work->unk10.h = 256;
        work->unk4 = (time << 5) & 0x7F;
        D_801D6EF0 = func_801A106C(work, D_800FA5E8->ot, 2, D_801D6EF0);
        func_800B36B8(sizeof(func_801A106C_arg0));
        for (i = 2; i != 0; i--) {
            drop = func_800B2A84(&D_801ABE58, func_801A01B8);
            if (drop != NULL) {
                drop->unkC = pos;
                drop->unkC.pad = 0;
                angle = rand() * 800 >> 15;
                speed = &drop->unk14;
                func_801A0020(angle, (rand() * 2000 >> 15) - 1000, speed);
                ApplyMatrixSV(&arg0->unk44, speed, speed);
                gte_lddp((rand() & 0x7F) + 0x80);
                gte_ldsv(speed);
                gte_gpf1();
                gte_stsv(speed);
                drop->unk1C.vx = rand();
                drop->unk1C.vy = rand();
                drop->unk1C.vz = rand();
                drop->unk24.vx = (rand() & 0x1FF) - 256;
                drop->unk24.vy = (rand() & 0x1FF) - 256;
                drop->unk24.vz = (rand() & 0x1FF) - 256;
            }
        }
    }
    time = arg0->unkC - 28;
    if (time < 26) {
        func_801A3370_arg2 req;
        func_801A00A8_arg0 *puff;
        SVECTOR *speed;
        s32 angle;
        s32 i;

        if (time == 0) {
            VECTOR dir;

            dir.vx = arg0->unk3C.vx - arg0->unk1C.vx;
            dir.vz = arg0->unk1C.vz - arg0->unk3C.vz;
            dir.vy = 0;
            func_800B51F8(&dir, &arg0->unk64);
            effectPoseInit(&D_801A87B0, arg0->unk2A4, sizeof(arg0->unk2A4));
        }
        arg0->unk64.t[1] = 0;
        arg0->unk64.t[0] = arg0->unk1C.vx - (arg0->unk64.m[0][2] >> 2);
        arg0->unk64.t[2] = arg0->unk1C.vz - (arg0->unk64.m[2][2] >> 2);
        if (time < 6) {
            for (i = 10; i != 0; i--) {
                puff = func_800B2A84(&D_801ABE48, func_801A00A8);
                puff->unkC.vx = arg0->unk64.t[0];
                puff->unkC.vz = arg0->unk64.t[2];
                puff->unkC.vy = 0;
                puff->unkC.pad = 0;
                angle = rand() * 800 >> 15;
                speed = &puff->unk14;
                func_801A0020(angle, (rand() * 2000 >> 15) - 1000, speed);
                ApplyMatrixSV(&arg0->unk44, speed, speed);
                gte_lddp((rand() & 0xFF) + 0x100);
                gte_ldsv(speed);
                gte_gpf1();
                gte_stsv(speed);
                puff->unk14.pad = (rand() & 0x7FF) + 0x800;
                puff->unk1C.vx = -puff->unk14.vx >> 4;
                puff->unk1C.vy = -puff->unk14.vy >> 4;
                puff->unk1C.vz = -puff->unk14.vz >> 4;
            }
        }
        CompMatrix(&D_800F02C8, &arg0->unk64, &req.unk0);
        req.unk20 = -0x100;
        req.unk24 = 1;
        req.unk28 = D_801D6EF4->unk1390;
        effectPoseWalk(arg0->unk2A4, func_801A3370, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 10) {
        func_800C4764(D_801ABD4C, 0, 0x80);
    }
    if (arg0->unkC == 45) {
        func_800BFE1C(D_801D6ECC->anims->parts);
    }
    if (arg0->unkC >= 60) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A4908(func_801A4908_arg0 *arg0) {
    func_801A40B4_arg0 *task;
    BattleEffectSlot *slot;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D6EF0 = D_801D6EF4->unk1658[0];
    } else {
        arg0->unk10 = 1;
        D_801D6EF0 = D_801D6EF4->unk1658[1];
    }
    if (arg0->unkC == 1) {
        slot = &D_800EF2D0[D_801D6ECC->anims->parts->half[0].unk0];
        arg0->unkE = 1;
        func_800B2A00(&D_801ABE68, D_801D6EF4->unkDF0, sizeof(func_801A40B4_arg0), D_801ADEAC_UNKDF0_COUNT);
        func_800B2A00(&D_801ABE58, D_801D6EF4->unk870, sizeof(func_801A01B8_arg0), D_801ADEAC_UNK870_COUNT);
        func_800B2A00(&D_801ABE48, D_801D6EF4->unk0, sizeof(func_801A00A8_arg0), D_801ADEAC_UNK0_COUNT);
        task = func_800B2A84(&D_801ABE68, func_801A40B4);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A40B4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        task->unk10 = slot;
        func_800B3960(slot, FUNC_800B3960_UNK_F0 + 1, 0, &task->unk1C);
    }
    if (arg0->unkE != 0) {
        running = func_800B2B68(&D_801ABE68);
        func_800B2B68(&D_801ABE58);
        func_800B2B68(&D_801ABE48);
        if (arg0->unkE != 0 && running == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A4AC0(EffectAnimSet *arg0) {
    func_801A4908_arg0 *task;

    func_800BB084(&D_801ADEAC);
    D_801D6EF4 = &D_801ADEAC;
    D_801D6ECC = arg0;
    D_801D6ED0 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801ABE78, &D_801D6EDC, sizeof(D_801D6EDC), 1);
    task = func_800B2A84(&D_801ABE78, func_801A4908);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801ABAF8);
    return &D_801ABE78;
}
