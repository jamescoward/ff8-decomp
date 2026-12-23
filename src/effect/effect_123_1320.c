/**
 * @file effect_123_1320.c
 * @brief Slow
 */
#include "common.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/effect_123_024C.h"
#include "effect/effect_123_1320.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A157C_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ SVECTOR unk1C;
    /** 0x024 */ s32 unk24[118];
    /** 0x1FC */ s32 unk1FC[346];
} func_801A1320_arg0;

#define D_801AAC00_UNK0_COUNT 3

typedef struct {
    /** 0x0000 */ func_801A1320_arg0 unk0[D_801AAC00_UNK0_COUNT];
    /** 0x162C */ SVECTOR unk162C[144];
    /** 0x1AAC */ u8 unk1AAC[2][0x18000];
} D_801AAC00_t;

extern EffectPoseModel D_801A1844;
extern EffectPoseModel D_801A52D0;
extern u8 D_801A9CC4;
extern u8 D_801AAA44[];
extern MATRIX D_801AABC0;
extern func_800B2A84_List D_801AABE0;
extern func_800B2A84_List D_801AABF0;
extern D_801AAC00_t D_801AAC00; // holds a TIM until its upload, then the work area
extern u8 *D_801DC6AC;
extern EffectAnimSet *D_801DC6B0;
extern func_801A157C_arg0 D_801DC6BC;
extern D_801AAC00_t *D_801DC6D0;

static s32 func_801A1320(func_801A1320_arg0 *arg0);
static s32 func_801A157C(func_801A157C_arg0 *arg0);

static s32 func_801A1320(func_801A1320_arg0 *arg0) {
    func_801A0474_arg2 request;
    s32 framesLeft;
    u32 frame;

    if (arg0->unkC == 0) {
        func_800C4784(D_801AAA44, 1, &arg0->unk14);
    }
    request.unk30 = D_801DC6D0->unk162C;
    request.unk20.vx = request.unk20.vy = request.unk20.vz = (arg0->unk10->unk026 >> 1) + 0x800;

    effectMatrixSetRotY(-arg0->unk10->facing, &request.unk0);
    request.unk0.t[0] = arg0->unk14.vx;
    request.unk0.t[2] = arg0->unk14.vz;
    request.unk0.t[1] = arg0->unk10->unk024;
    CompMatrix(&D_800F02C8, &request.unk0, &request.unk0);
    // effectPoseWalk only hands the request on, and func_801A0474 has its own layout for it
    framesLeft = effectPoseWalk(arg0->unk24, (EffectPartFn)func_801A0474, (EffectDrawRequest *)&request);

    effectMatrixSetRotY(-arg0->unk10->facing, &request.unk0);
    request.unk0.t[0] = arg0->unk14.vx;
    request.unk0.t[2] = arg0->unk14.vz;
    request.unk0.t[1] = arg0->unk1C.vy - (request.unk20.vx >> 2) - (request.unk20.vx >> 4);
    CompMatrix(&D_800F02C8, &request.unk0, &request.unk0);
    framesLeft |= effectPoseWalk(arg0->unk1FC, (EffectPartFn)func_801A0474, (EffectDrawRequest *)&request);

    frame = arg0->unkC - 20;
    if (frame < 40) {
        if (frame != 0 && frame % (40 - frame) == 0) {
            arg0->unk10->flags |= BATTLE_SLOT_FLAG_UNK08;
        } else {
            arg0->unk10->flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
    }
    if (arg0->unkC == 48) {
        func_800C6D3C(0, 1, 1, 0x60);
    }
    if (framesLeft == 0) {
        arg0->unk10->flags &= ~BATTLE_SLOT_FLAG_UNK08;
        func_800BFE1C(D_801DC6B0->anims[arg0->unkE].parts);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A157C(func_801A157C_arg0 *arg0) {
    func_801A1320_arg0 *task;
    u8 index;
    s32 liveTasks;
    s32 unused[4]; // never used, but the stack frame only matches the original with it

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801DC6AC = D_801DC6D0->unk1AAC[0];
    } else {
        arg0->unk10 = 1;
        D_801DC6AC = D_801DC6D0->unk1AAC[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801AABE0, D_801DC6D0->unk0, sizeof(D_801DC6D0->unk0[0]), D_801AAC00_UNK0_COUNT);
        }
        if (arg0->unkE <= D_801DC6B0->anims->unk011) {
            task = func_800B2A84(&D_801AABE0, func_801A1320);
            // the fill clears everything after the node, as whole words
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            index = arg0->unkE;
            task->unkE = index;
            task->unk10 = &D_800EF2D0[D_801DC6B0->anims[index].parts->half[0].unk0];
            func_800C6DEC(task->unk10, &task->unk14);
            func_800B3960(task->unk10, 0xF0, 0, &task->unk1C);
            effectPoseInit(&D_801A1844, task->unk24, sizeof(task->unk24));
            effectPoseInit(&D_801A52D0, task->unk1FC, sizeof(task->unk1FC));
            arg0->unkE++;
        }
    }
    func_801A024C(&D_800F02C8, &D_801AABC0);
    liveTasks = func_800B2B68(&D_801AABE0);
    if (arg0->unkF != 0 && liveTasks == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A178C(EffectAnimSet *arg0) {
    func_801A157C_arg0 *task;

    D_801DC6D0 = &D_801AAC00;
    D_801DC6B0 = arg0;
    func_800B2A00(&D_801AABF0, &D_801DC6BC, sizeof(D_801DC6BC), 1);
    task = func_800B2A84(&D_801AABF0, func_801A157C);
    // the fill clears everything after the node, as whole words
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(&D_801A9CC4);
        func_800BB084(&D_801AAC00);
    }
    return &D_801AABF0;
}
