/**
 * @file effect_273_0F9C.c
 * @brief Mad Rush
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libc.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/effect_273_024C.h"
#include "effect/effect_273_0F9C.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A1230_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
} func_801A0F9C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ s32 unk1C[189];
} func_801A1074_arg0;

typedef struct {
    /** 0x0000 */ func_801A1074_arg0 unk0[3];
    /** 0x0930 */ func_801A0F9C_arg0 unk930[64];
    /** 0x0F30 */ SVECTOR unkF30[100];
    /** 0x1250 */ u8 unk1250[2][0x10000];
} D_801A4294_data;

extern BattleSpriteAnim D_801A153C;
extern EffectPoseModel D_801A16D8;
extern u8 D_801A402C[];
extern u8 D_801A4114[];
extern func_800B2A84_List D_801A4264;
extern func_800B2A84_List D_801A4274;
extern func_800B2A84_List D_801A4284;
extern D_801A4294_data D_801A4294;
extern void *D_801C54E4;
extern EffectAnimSet *D_801C54E8;
extern BattleEffectSlot *D_801C54EC;
extern func_801A1230_arg0 D_801C54F4;
extern D_801A4294_data *D_801C5508;

static s32 func_801A0F9C(func_801A0F9C_arg0 *arg0);
static s32 func_801A1074(func_801A1074_arg0 *arg0);
static s32 func_801A1230(func_801A1230_arg0 *arg0);

static s32 func_801A0F9C(func_801A0F9C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unkE, -(arg0->unkE >> 2));
    head = &D_801C54E4;
    prim->anim = &D_801A153C;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    if (arg0->unkC >= 13) {
        return 2;
    }
    arg0->unk10.vy += arg0->unk10.pad;
    return 0;
}

static s32 func_801A1074(func_801A1074_arg0 *arg0) {
    func_801A0350_arg2 req;
    func_801A0F9C_arg0 *task;
    u32 frame;
    s32 framesLeft;
    s32 i;

    if (arg0->unkC < 0) {
        arg0->unkC++;
        return 0;
    }
    req.unk8 = D_801C5508->unkF30;
    req.unk0 = arg0->unk14;
    // effectPoseWalk only passes the request on, and func_801A0350 reads it as its own struct
    framesLeft = effectPoseWalk(arg0->unk1C, func_801A0350, (EffectDrawRequest *)&req);
    frame = arg0->unkC - 20;
    if (frame < 10) {
        // the match needs the loop to count down to -1
        for (i = rsin(frame * 2048 / 10) >> 11; i != -1; i--) {
            task = func_800B2A84(&D_801A4264, func_801A0F9C);
            if (task != NULL) {
                task->unkC = 0;
                task->unkE = (rand() & 0x400) + 0x400;
                task->unk10.vx = arg0->unk14.vx + (rand() & 0x1FF) - 0x100;
                task->unk10.vz = arg0->unk14.vz + (rand() & 0x1FF) - 0x100;
                task->unk10.vy = arg0->unk14.vy - (rand() & 0x3FF);
                task->unk10.pad = -(rand() & 0x3F) - 0x10;
            }
        }
    }
    if (framesLeft == 0) {
        func_800BFE1C(&D_801C54E8->anims->parts[arg0->unkE]);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A1230(func_801A1230_arg0 *arg0) {
    func_801A1074_arg0 *task;
    s32 count;
    s32 spriteCount;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801C54E4 = D_801C5508->unk1250[0];
    } else {
        arg0->unk10 = 1;
        D_801C54E4 = D_801C5508->unk1250[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A4274, D_801C5508->unk0, sizeof(D_801C5508->unk0[0]), 3);
            func_800B2A00(&D_801A4264, D_801C5508->unk930, sizeof(D_801C5508->unk930[0]), 64);
        }
        for (i = 0; i < D_801C54E8->anims->unk010; i++) {
            task = func_800B2A84(&D_801A4274, func_801A1074);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                task->unkC = -(i * 2);
                task->unkE = i;
                task->unk10 = &D_800EF2D0[D_801C54E8->anims->parts[i].half[0].unk0];
                func_800B3960(task->unk10, FUNC_800B3960_UNK_F1, 0, &task->unk14);
                task->unk14.vy = task->unk10->unk024;
                effectPoseInit(&D_801A16D8, task->unk1C, sizeof(task->unk1C));
                func_800C4764(D_801A402C, 0, 128);
            }
        }
    }
    count = func_800B2B68(&D_801A4274);
    spriteCount = func_800B2B68(&D_801A4264);
    if (arg0->unkF != 0 && count == 0 && spriteCount == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

void *func_801A146C(EffectAnimSet *arg0) {
    func_801A1230_arg0 *task;

    func_800BB084(&D_801A4294);
    D_801C5508 = &D_801A4294;
    D_801C54E8 = arg0;
    D_801C54EC = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A4284, &D_801C54F4, sizeof(D_801C54F4), 1);
    task = func_800B2A84(&D_801A4284, func_801A1230);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A4114);
    return &D_801A4284;
}
