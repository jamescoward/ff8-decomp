#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/lib/pose.h"
#include "effect/effect_101_20E0.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_101_3028.h"
#include "psxsdk/inline_c.h"

#define FUNC_801A311C_LENGTH 54

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x2];
    /** 0x010 */ s32 unk10;
    /** 0x014 */ CVECTOR unk14;
    /** 0x018 */ SVECTOR unk18;
    /** 0x020 */ s32 unk20[172];
} func_801A311C_arg0;

typedef struct {
    /** 0x000 */ func_801A311C_arg0 unk0;
    /** 0x2D0 */ SVECTOR unk2D0[48];
    /** 0x450 */ u8 unk450[2][0x10000];
} D_801A670C_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3434_arg0;

extern EffectPoseModel D_801A36FC;
extern u8 D_801A63D0[];
extern u8 D_801A64EC[];
extern EffectAnimSet *D_801A66C4;
extern BattleEffectSlot *D_801A66C8;
extern BattleEffectSlot *D_801A66CC;
extern func_800B2A84_List D_801A66D0;
extern func_800B2A84_List D_801A66E0;
extern func_801A3434_arg0 D_801A66F0;
extern D_801A670C_Struct *D_801A6708;
extern D_801A670C_Struct D_801A670C;
extern VECTOR D_801C712C;

s32 func_801A311C(func_801A311C_arg0 *arg0);
s32 func_801A3434(func_801A3434_arg0 *arg0);

void func_801A3028(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801A66C8->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801A66C8->unk060);
    CompMatrix(&D_801A66C8->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

#ifdef NON_MATCHING
s32 func_801A311C(func_801A311C_arg0 *arg0) {
    func_801A2274_arg2 req;
    SVECTOR color;
    SVECTOR *pos;
    s32 time;
    s32 level;

    D_801A66CC->unk030 = NULL;
    time = arg0->unkC;
    if (time < 12) {
        level = time * 2200 / 12;
    } else if (time >= 42) {
        level = (FUNC_801A311C_LENGTH - time) * 2200 / 12;
    } else {
        level = 2200;
    }
    func_800C6DB4(level, 0);
    time = arg0->unkC;
    if (time >= 0 && time < 38) {
        if (time <= 20) {
            level = ONE - rsin((20 - time) * 1024 / 20);
            color.vx = arg0->unk14.r;
            color.vy = arg0->unk14.g;
            color.vz = arg0->unk14.b;
            gte_lddp(level);
            gte_ldsv(&color);
            gte_gpf1();
            gte_stsv(&color);
            D_801A66CC->unk02C.cv.r = color.vx;
            D_801A66CC->unk02C.cv.g = color.vy;
            D_801A66CC->unk02C.cv.b = color.vz;
            D_801A66CC->unk02C.cv.cd = 50;
            D_801A66CC->unk030 = &D_801C712C;
            D_801C712C.vz = level;
            D_801C712C.vy = level;
            D_801C712C.vx = level;
            D_801A66CC->pos.vy = 300 - (ONE - level) * 2700 / ONE;
        }
        if (time == 20) {
            D_801A66CC->unk02C.cv = arg0->unk14;
        }
        req.unk0.vx = D_801A66C8->pos.vx;
        req.unk0.vy = -2700;
        req.unk0.vz = D_801A66C8->pos.vz + 1000;
        req.unk8 = -128;
        req.unkC = D_801A6708->unk2D0;
        effectPoseWalk(arg0->unk20, func_801A2274, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801A64EC, 0, 128);
    }
    time = arg0->unkC - 38;
    if (time >= 0 && time < 16) {
        pos = &D_801A66CC->pos;
        LoadAverageShort12(pos, &arg0->unk18, ONE - time * 256, time * 256, pos);
    }
    arg0->unkC++;
    if (arg0->unkC < FUNC_801A311C_LENGTH) {
        return 0;
    }
    D_801A66CC->pos = arg0->unk18;
    D_801A66CC->unk02C.cv = arg0->unk14;
    func_800C6DB4(0, 0);
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_101/nonmatchings/effect_101_3028", func_801A311C);
#endif

s32 func_801A3434(func_801A3434_arg0 *arg0) {
    s32 unused[4]; // never used, but the stack frame only matches the original with it
    func_801A311C_arg0 *task;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A6704 = D_801A6708->unk450[0];
    } else {
        arg0->unk10 = 1;
        D_801A6704 = D_801A6708->unk450[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A66D0, &D_801A6708->unk0, sizeof(D_801A6708->unk0), 1);
            task = func_800B2A84(&D_801A66D0, func_801A311C);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A311C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            effectPoseInit(&D_801A36FC, task->unk20, sizeof(task->unk20));
            task->unk18 = D_801A66CC->pos;
            task->unk14 = D_801A66CC->unk02C.cv;
            task->unk10 = D_801A66CC->unk026;
            D_801A66CC->pos.vx = D_801A66C8->pos.vx;
            D_801A66CC->pos.vz = D_801A66C8->pos.vz - 1000;
            D_801A66CC->pos.vy = 300;
            func_800C2AB0(D_801A66CC, 14);
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A66D0);
        if (arg0->unkF != 0 && running == 0) {
            func_800C6DB4(0, 0);
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A35F4(EffectAnimSet *arg0) {
    func_801A3434_arg0 *task;

    func_800BB084(&D_801A670C);
    D_801A6708 = &D_801A670C;
    D_801A66C4 = arg0;
    D_801A66C8 = &D_800EF2D0[arg0->slot];
    D_801A66CC = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    D_801A66CC->flags |= BATTLE_SLOT_FLAG_UNK04;
    func_800B2A00(&D_801A66E0, &D_801A66F0, sizeof(D_801A66F0), 1);
    task = func_800B2A84(&D_801A66E0, func_801A3434);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A63D0);
    return &D_801A66E0;
}
