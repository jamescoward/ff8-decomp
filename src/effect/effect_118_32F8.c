/**
 * @file effect_118_32F8.c
 * @brief Aero
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "effect/lib/pose.h"
#include "effect/effect_118_20E0.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_118_32F8.h"

typedef struct func_801A35B8_arg0 func_801A35B8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 pad20[0x2];
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ u8 pad28[0x2];
    /** 0x2A */ s16 unk2A[3];
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s8 unk32;
    /** 0x33 */ s8 unk33;
    /** 0x34 */ s8 unk34;
    /** 0x35 */ u8 pad35[0x3];
    /** 0x38 */ func_801A35B8_arg0 *unk38;
} func_801A32F8_arg0;

struct func_801A35B8_arg0 {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ s32 unk1C[315];
    /** 0x508 */ s32 unk508[97];
};

typedef struct {
    /** 0x0000 */ func_801A35B8_arg0 unk0[3];
    /** 0x13A4 */ func_801A32F8_arg0 unk13A4[64];
    /** 0x22A4 */ SVECTOR unk22A4[92];
    /** 0x2584 */ u8 unk2584[2][0x18000];
} D_801AA334_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A37F0_arg0;

extern s32 D_801A3AD8[];
extern EffectPoseModel D_801A3C50;
extern EffectPoseModel D_801A7FA4;
extern u8 D_801A9440[];
extern u8 D_801A95D0[];
extern func_800B2A84_List D_801AA304;
extern func_800B2A84_List D_801AA314;
extern func_800B2A84_List D_801AA324;
extern D_801AA334_Struct D_801AA334;
extern EffectAnimSet *D_801DC8BC;
extern func_801A37F0_arg0 D_801DC8C8;
extern D_801AA334_Struct *D_801DC8DC;

s32 func_801A32F8(func_801A32F8_arg0 *arg0);
s32 func_801A35B8(func_801A35B8_arg0 *arg0);
s32 func_801A37F0(func_801A37F0_arg0 *arg0);

#ifdef NON_MATCHING
s32 func_801A32F8(func_801A32F8_arg0 *arg0) {
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 radius;

    if (arg0->unk38->unkC < 40) {
        if (arg0->unk38->unkC >= 10) {
            arg0->unk24 -= 4;
            arg0->unk14 += 16;
        }
        arg0->unk10 += 0x100;
        if (arg0->unk10 > ONE) {
            arg0->unk10 = ONE;
        }
        arg0->unk1C += arg0->unk24;
        radius = arg0->unk1C >> 6;
        radius = arg0->unkE * 32 / (radius * radius + 0x200);
        arg0->unk12 += arg0->unk14;
        arg0->unk22 = rcos(arg0->unk12);
        arg0->unk1A = arg0->unk16 + (arg0->unk22 * radius >> 9);
        arg0->unk26 = rsin(arg0->unk12);
        arg0->unk1E = arg0->unk18 + (arg0->unk26 * radius >> 9);
    } else {
        if (arg0->unk30++ > 16) {
            arg0->unk10 -= 0x200;
            if (arg0->unk10 <= 0) {
                return 2;
            }
        }
        arg0->unk24 += 16;
        arg0->unk1C += arg0->unk24;
        if (arg0->unk1C >= 0) {
            arg0->unk24 = -arg0->unk24;
        }
        arg0->unk1A += arg0->unk22 >> 6;
        arg0->unk1E += arg0->unk26 >> 6;
    }
    arg0->unk2A[0] += arg0->unk32 << 3;
    arg0->unk2A[1] += arg0->unk33 << 3;
    arg0->unk2A[2] += arg0->unk34 << 3;
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A3AD8;
    RotMatrix((SVECTOR *)arg0->unk2A, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk10;
    ScaleMatrix(&m, &scale);
    m.t[0] = arg0->unk1A;
    m.t[1] = arg0->unk1C;
    m.t[2] = arg0->unk1E;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = 0;
    D_801DC8B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DC8B8);
    func_800B36B8(sizeof(BattleEffectPrim));
    return 0; // the original sets no return value here, and func_800B36B8 leaves one that means 0
}
#else
INCLUDE_ASM("asm/ovl/effect_118/nonmatchings/effect_118_32F8", func_801A32F8);
#endif

s32 func_801A35B8(func_801A35B8_arg0 *arg0) {
    func_801A2308_arg2 req;
    func_801A32F8_arg0 *task;
    s32 size;
    s32 running;
    u32 time;

    if (arg0->unkC == 8) {
        func_800C4784(D_801A9440, 1, &arg0->unk14);
    }
    size = (arg0->unk10->unk026 >> 1) + 0x800;
    if (arg0->unkC >= 11) {
        req.unk0.vx = arg0->unk14.vx;
        req.unk0.vz = arg0->unk14.vz;
        req.unk0.vy = arg0->unk10->unk024;
        req.unk8.pad = 1;
        req.unk8.vx = req.unk8.vy = req.unk8.vz = size;
        req.unk18 = -(arg0->unk10->unk026 + 0x800) >> 5;
        req.unk1C = D_801DC8DC->unk22A4;
        running = effectPoseWalk(arg0->unk1C, func_801A2308, (EffectDrawRequest *)&req);
        func_800C6DEC(arg0->unk10, &req.unk0);
        running |= effectPoseWalk(arg0->unk508, func_801A2308, (EffectDrawRequest *)&req);
    } else {
        running = 1;
    }
    time = arg0->unkC;
    if (time < 20) {
        task = func_800B2A84(&D_801AA304, func_801A32F8);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A32F8_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkC = arg0->unkE;
            task->unk16 = arg0->unk14.vx;
            task->unk18 = arg0->unk14.vz;
            task->unk1C = rand() & 0xFF;
            task->unk38 = arg0;
            task->unkE = size;
            task->unk10 = 0x200;
            task->unk12 = rand();
            task->unk14 = 64;
            task->unk2A[0] = rand();
            task->unk2A[1] = rand();
            task->unk2A[2] = rand();
            task->unk32 = rand() - 128;
            task->unk33 = rand() - 128;
            task->unk34 = rand() - 128;
            task->unk24 = -4;
        }
    }
    arg0->unkC++;
    if (running == 0) {
        func_800BFE1C(D_801DC8BC->anims[arg0->unkE].parts);
        arg0->unkE = -1;
        return 2;
    }
    return 0;
}

s32 func_801A37F0(func_801A37F0_arg0 *arg0) {
    s32 unused[4]; // never used, but the stack frame only matches the original with it
    func_801A35B8_arg0 *task;
    u8 animIndex;
    s32 running;
    s32 leaves;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801DC8B8 = D_801DC8DC->unk2584[0];
    } else {
        arg0->unk10 = 1;
        D_801DC8B8 = D_801DC8DC->unk2584[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801AA314, D_801DC8DC->unk0, sizeof(D_801DC8DC->unk0[0]), 3);
            func_800B2A00(&D_801AA304, D_801DC8DC->unk13A4, sizeof(D_801DC8DC->unk13A4[0]), 64);
        }
        if (arg0->unkE <= D_801DC8BC->anims->unk011) {
            task = func_800B2A84(&D_801AA314, func_801A35B8);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A35B8_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            animIndex = arg0->unkE;
            task->unkE = animIndex;
            task->unk10 = &D_800EF2D0[D_801DC8BC->anims[animIndex].parts->half[0].unk0];
            func_800C6DEC(task->unk10, &task->unk14);
            effectPoseInit(&D_801A3C50, task->unk1C, sizeof(task->unk1C));
            effectPoseInit(&D_801A7FA4, task->unk508, sizeof(task->unk508));
            arg0->unkE++;
        }
    }
    func_801A20E0(&D_800F02C8, &D_801AA2E4);
    running = func_800B2B68(&D_801AA314);
    leaves = func_800B2B68(&D_801AA304);
    if (arg0->unkF != 0 && running == 0 && leaves == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A3A20(EffectAnimSet *arg0) {
    func_801A37F0_arg0 *task;

    D_801DC8DC = &D_801AA334;
    D_801DC8BC = arg0;
    func_800B2A00(&D_801AA324, &D_801DC8C8, sizeof(D_801DC8C8), 1);
    task = func_800B2A84(&D_801AA324, func_801A37F0);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A95D0);
        func_800BB084(&D_801AA334);
    }
    return &D_801AA324;
}
