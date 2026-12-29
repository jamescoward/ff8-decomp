/**
 * @file effect_117_314C.c
 * @brief Break
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_117.h"
#include "effect/effect_117_1EE4.h"
#include "effect/effect_117_314C.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A384C_arg0;

extern func_801A384C_arg0 D_801E47D0;

extern EffectAnimSet *D_801E47C0;

extern D_801E47E8_Struct D_801AE8D0;

extern func_800B2A84_List D_801AE870;

extern func_800B2A84_List D_801AE880;

extern func_800B2A84_List D_801AE890;

extern func_800B2A84_List D_801AE8A0;

extern BattleSpriteAnim D_801AD408;

extern s32 D_801AD230[];

extern u8 D_801AE560[];

extern EffectPoseModel D_801A3BD8;

extern u8 D_801AD580[];

static s32 func_801A384C(func_801A384C_arg0 *arg0);

static s32 func_801A314C(func_801A314C_arg0 *arg0) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));
    void *head;

    func_800C96E4(&arg0->unk10, 0x1000, -0x400);
    prim->anim = &D_801AD408;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    head = D_801E47E4;
    D_801E47E4 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    if (arg0->unkC >= 14) {
        return 2;
    }
    arg0->unk18.vx += arg0->unk20.vx;
    arg0->unk18.vy += arg0->unk20.vy;
    arg0->unk18.vz += arg0->unk20.vz;
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    return 0;
}

static s32 func_801A3264(func_801A3264_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim = func_800B3698(sizeof(BattleEffectPrim));

    RotMatrix(&arg0->unk20, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = D_801AD230;
    prim->flags = 0;
    D_801E47E4 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E47E4);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unk20.vx += arg0->unk28.vx;
    arg0->unk20.vy += arg0->unk28.vy;
    arg0->unk20.vz += arg0->unk28.vz;
    arg0->unk18.vy += 10;
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    if (arg0->unk10.vy > 0) {
        arg0->unk10.vy = 0;
        arg0->unk18.vy = (arg0->unk18.vy >> 2) - arg0->unk18.vy;
    }
    return ++arg0->unkC > 29 ? 2 : 0;
}

static s32 func_801A33C8(func_801A33C8_arg0 *arg0) {
    func_801A219C_arg2 req;
    BattleEffectSlot *slot;
    s32 weight;
    s32 frame;
    u32 time;

    req.unk0 = arg0->unk10;
    req.unk8.vx = req.unk8.vy = req.unk8.vz = (arg0->unk18->unk026 >> 2) + 0x400;
    req.unk8.pad = 1;
    req.unk18 = D_801E47E8->unk4AF0;
    effectPoseWalk(arg0->unk1C, func_801A219C, (EffectDrawRequest *)&req);
    time = arg0->unkC - 20;
    if (time < 64) {
        slot = arg0->unk18;
        do {
            slot->flags |= BATTLE_SLOT_FLAG_UNK08;
            slot = slot->unk08C;
        } while (slot != NULL && slot != arg0->unk18);
    } else {
        arg0->unk18->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        slot = arg0->unk18;
        do {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
            slot = slot->unk08C;
        } while (slot != NULL && slot != arg0->unk18);
    }
    time = arg0->unkC - 24;
    if (time < 60) {
        SVECTOR window;

        if (time < 9) {
            weight = (time << 15) / 9;
        } else if (time >= 48) {
            weight = ((60 - time) << 15) / 12;
        } else {
            weight = 0x8000;
        }
        window.vx = window.vy = 0;
        window.vz = 256;
        window.pad = 256;
        arg0->unk18->flags |= BATTLE_SLOT_FLAG_UNK04;
        func_801A1B20(arg0->unk18, weight, &window, 0xB8, 0x3D54);
    }
    if (arg0->unkC == 0) {
        SVECTOR pos;

        func_800C6DEC(arg0->unk18, &pos);
        func_800C4784(D_801AE560, 0x101, &pos);
    }
    frame = arg0->unkC;
    time = frame - 50;
    if (time < 30 && !(time & 1)) {
        func_801A3264_arg0 *task = func_800B2A84(&D_801AE880, func_801A3264);

        if (task != NULL) {
            s32 radius;
            s32 angle;

            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3264_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            radius = (u32)((frame - 10) * req.unk8.vx) >> 10;
            angle = rand();
            task->unk18.vx = (rcos(angle) * radius) >> 12;
            task->unk18.vz = (rsin(angle) * radius) >> 12;
            task->unk18.vy = 0;
            task->unk10.vx = arg0->unk10.vx + task->unk18.vx;
            task->unk10.vz = arg0->unk10.vz + task->unk18.vz;
            task->unk10.vy = -(radius << 5) - (rand() & 0xFF);
            task->unk20.vx = rand();
            task->unk20.vy = rand();
            task->unk20.vz = rand();
            task->unk28.vx = (rand() & 0x7F) - 64;
            task->unk28.vy = (rand() & 0x7F) - 64;
            task->unk28.vz = (rand() & 0x7F) - 64;
        }
    }
    time = arg0->unkC - 50;
    if (time < 20) {
        func_801A314C_arg0 *task = func_800B2A84(&D_801AE870, func_801A314C);

        if (task != NULL) {
            s32 radius;
            s32 angle;

            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A314C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            radius = (rand() & 0x7F) + 64;
            angle = rand();
            task->unk18.vx = (rcos(angle) * radius) >> 12;
            task->unk18.vz = (rsin(angle) * radius) >> 12;
            task->unk18.vy = 0;
            task->unk20.vx = -task->unk18.vx >> 4;
            task->unk20.vy = 0;
            task->unk20.vz = -task->unk18.vz >> 4;
            task->unk10.vx = arg0->unk10.vx + task->unk18.vx;
            task->unk10.vz = arg0->unk10.vz + task->unk18.vz;
            task->unk10.vy = arg0->unk10.vy;
        }
    }
    if (arg0->unkC == 78) {
        func_800BFE1C(D_801E47C0->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 84) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A384C(func_801A384C_arg0 *arg0) {
    BattleEffectSlot *slot;
    func_801A33C8_arg0 *task;
    s32 running;
    s32 piecesRunning;
    s32 spritesRunning;
    s32 i;
    s32 j;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801E47E4 = D_801E47E8->unk5EF0[0];
    } else {
        arg0->unk10 = 1;
        D_801E47E4 = D_801E47E8->unk5EF0[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801AE890, D_801E47E8->unkAA0, sizeof(func_801A33C8_arg0), D_801E47E8_UNKAA0_COUNT);
            func_800B2A00(&D_801AE880, D_801E47E8->unk500, sizeof(func_801A3264_arg0), D_801E47E8_UNK500_COUNT);
            func_800B2A00(&D_801AE870, D_801E47E8->unk0, sizeof(func_801A314C_arg0), D_801E47E8_UNK0_COUNT);
            for (j = 0; j < D_801E47E8_UNK5CF0_COUNT; j++) {
                D_801E47E8->unk5CF0[j] = rand();
            }
        }
        if (arg0->unkE <= D_801E47C0->anims->unk011) {
            slot = &D_800EF2D0[D_801E47C0->anims[arg0->unkE].parts->half[0].unk0];
            task = D_801E47E8->unkAA0;
            for (i = 0; i < D_801E47E8_UNKAA0_COUNT; i++, task++) {
                if ((task->node.unk0 & FUNC_800B2A38_FLAG_1) && task->unk18 == slot) {
                    arg0->unkC = 0;
                    goto updateTasks; // a break needs a test of i after the loop, which the original does not have
                }
            }
            task = func_800B2A84(&D_801AE890, func_801A33C8);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A33C8_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unkE = arg0->unkE;
                task->unk18 = slot;
                func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk10);
                task->unk10.vy = slot->unk024;
                effectPoseInit(&D_801A3BD8, task->unk1C, sizeof(task->unk1C));
                arg0->unkE++;
            }
        }
    }
updateTasks:
    func_801A1EE4(&D_800F02C8, &D_801AE8B0);
    running = func_800B2B68(&D_801AE890);
    piecesRunning = func_800B2B68(&D_801AE880);
    spritesRunning = func_800B2B68(&D_801AE870);
    if (arg0->unkF != 0 && running == 0 && piecesRunning == 0 && spritesRunning == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 20) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A3B20(EffectAnimSet *arg0) {
    func_801A384C_arg0 *task;

    D_801E47E8 = &D_801AE8D0;
    D_801E47C0 = arg0;
    func_800B2A00(&D_801AE8A0, &D_801E47D0, sizeof(func_801A384C_arg0), 1);
    task = func_800B2A84(&D_801AE8A0, func_801A384C);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A384C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801AD580);
        func_800BB084(&D_801AE8D0);
    }
    return &D_801AE8A0;
}
