/**
 * @file effect_017_1038.c
 * @brief Elvoret Entrance
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/effect_017_024C.h"
#include "effect/effect_017_1038.h"
#include "peripherals/vibration.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A15D4_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A1038_arg0;

typedef struct {
    /** 0x000 */ u8 pad0[0xC];
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[2];
    /** 0x010 */ s32 unk10;
    /** 0x014 */ s32 unk14[122];
} func_801A111C_arg0;

typedef struct {
    /** 0x00000 */ func_801A1038_arg0 unk0[128];
    /** 0x01000 */ func_801A111C_arg0 unk1000[1];
    /** 0x011FC */ u8 pad11FC[0x9A0];
    /** 0x01B9C */ u8 unk1B9C[2][0x10000];
} D_801C508C_data;

extern BattleSpriteAnim D_801A188C;
extern EffectPoseModel D_801A19EC;
extern u8 D_801A324C[];
extern u8 D_801A34E0[];
extern u8 D_801A35B8[];
extern u8 D_801A36E8[];
extern func_800B2A84_List D_801A37F8;
extern func_800B2A84_List D_801A3808;
extern func_800B2A84_List D_801A3818;
extern u8 D_801A3828[];
extern CVECTOR D_801C5048;
extern u32 D_801C504C[6];
extern EffectAnimSet *D_801C5064;
extern BattleEffectSlot *D_801C5068;
extern func_801A15D4_arg0 D_801C5074[1];
extern D_801C508C_data *D_801C508C;

static s32 func_801A1038(func_801A1038_arg0 *arg0);

static s32 func_801A111C(func_801A111C_arg0 *arg0);

static s32 func_801A15D4(func_801A15D4_arg0 *arg0);

static s32 func_801A1038(func_801A1038_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801C5088;
    prim->anim = &D_801A188C;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC > 12 ? 2 : 0;
}

static s32 func_801A111C(func_801A111C_arg0 *arg0) {
    SVECTOR pos;
    func_801A0350_arg2 req;
    func_801A1038_arg0 *task;
    u32 time;
    s32 angle;
    s32 step;
    s32 count;
    s32 speed;

    if (arg0->unkC == 20 || arg0->unkC == 40) {
        func_800C4864(D_801C5068, 0, 0, 128);
    }
    time = arg0->unkC;
    if (time < 85) {
        if (time <= 32) {
            LoadAverageCol(&D_800E3E80.r, &D_801C5048.r, time * ONE >> 5, ONE - (time * ONE >> 5), &D_801C5068->unk02C.cv.r);
        }
        D_801C5068->pos.vy += 64;
    }
    time = arg0->unkC - 80;
    if (time < 20) {
        count = (rsin(time * ONE / 40) >> 9) + 4;
        angle = rand();
        step = ONE / count;
        // both loops over count only match when they count down
        do {
            task = func_800B2A84(&D_801A37F8, func_801A1038);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, 5);
                task->unk10.vx = task->unk18.vx = rcos(angle) >> 2;
                task->unk10.vz = task->unk18.vz = rsin(angle) >> 2;
                task->unk10.vx += D_801C5068->pos.vx;
                task->unk10.vz += D_801C5068->pos.vz;
                task->unk10.vy = D_801C5068->unk024;
                speed = rand() & 0xFFF;
                speed = speed - (speed >> 2) + 0x400;
                task->unk18.vx = (task->unk18.vx * speed) >> 14;
                task->unk18.vz = (task->unk18.vz * speed) >> 14;
                task->unk10.pad = (rand() & 0xFFF) + 0x800;
            }
            count--;
            angle += step;
        } while (count != 0);
    }
    time = arg0->unkC;
    if (time < 85) {
        time %= 25;
        count = 2;
        func_800B3960(D_801C5068, 29, 0x400, &pos);
        if (time == 0) {
            func_800C4784(D_801A34E0, 0, &pos);
        }
        do {
            if (time < (rand() * 20) >> 15) {
                task = func_800B2A84(&D_801A37F8, func_801A1038);
                if (task != NULL) {
                    effectFillWords((s32 *)&task->unkC, 0, 5);
                    task->unk10 = pos;
                    task->unk10.pad = (rand() & 0x3FF) + 0x800;
                    task->unk18.vx = (rand() & 0x3F) - 32;
                    task->unk18.vy = (rand() & 0x3F) - 32;
                    task->unk18.vz = (rand() & 0x3F) - 32;
                }
            }
            count--;
        } while (count != 0);
    }
    if (arg0->unkC == 85) {
        if ((D_800EF2D0[0].flags & BATTLE_SLOT_FLAG_UNK02) && !(D_800EF2D0[0].unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK01 | BATTLE_SLOT_UNK8_FLAG_UNK02))) {
            func_800C2AB0(&D_800EF2D0[0], 4);
        }
        if ((D_800EF2D0[1].flags & BATTLE_SLOT_FLAG_UNK02) && !(D_800EF2D0[1].unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK01 | BATTLE_SLOT_UNK8_FLAG_UNK02))) {
            func_800C2AB0(&D_800EF2D0[1], 4);
        }
        if ((D_800EF2D0[2].flags & BATTLE_SLOT_FLAG_UNK02) && !(D_800EF2D0[2].unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK01 | BATTLE_SLOT_UNK8_FLAG_UNK02))) {
            func_800C2AB0(&D_800EF2D0[2], 4);
        }
    }
    if (arg0->unkC >= 50) {
        if (arg0->unkC == 80) {
            func_800C4784(D_801A35B8, 0, &D_801C5068->pos);
        }
        req.unk0.vx = D_801C5068->pos.vx;
        req.unk0.vz = D_801C5068->pos.vz;
        req.unk0.vy = D_801C5068->unk024;
        req.unk8 = D_801C504C;
        req.unkC = (SVECTOR *)D_801C508C->unk1B9C[0];
        effectPoseWalk(arg0->unk14, func_801A0350, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 118) {
        stopVibration(arg0->unk10);
    }
    if (arg0->unkC >= 122) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A15D4(func_801A15D4_arg0 *arg0) {
    func_801A111C_arg0 *task;
    s32 live;
    s32 spriteLive;
    s32 unused[4]; // the original's stack frame has room for it

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801C5088 = D_801C508C->unk1B9C[0];
    } else {
        arg0->unk10 = 1;
        D_801C5088 = D_801C508C->unk1B9C[1];
    }
    D_801C5068->flags |= BATTLE_SLOT_FLAG_UNK1000;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            D_801C5068->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            arg0->unkF = 1;
            func_800B2A00(&D_801A3808, D_801C508C->unk1000, sizeof(D_801C508C->unk1000[0]), 1);
            func_800B2A00(&D_801A37F8, D_801C508C->unk0, sizeof(D_801C508C->unk0[0]), 128);
        }
        task = func_800B2A84(&D_801A3808, func_801A111C);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, 124);
            task->unk10 = startVibration(D_801A36E8, 1, 128);
            effectPoseInit(&D_801A19EC, task->unk14, sizeof(task->unk14));
        }
    }
    live = func_800B2B68(&D_801A3808);
    spriteLive = func_800B2B68(&D_801A37F8);
    if (arg0->unkF != 0 && live == 0 && spriteLive == 0) {
        D_801C5068->flags &= ~BATTLE_SLOT_FLAG_UNK1000;
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 10;
    }
    return 0;
}

func_800B2A84_List *func_801A17A8(EffectAnimSet *arg0) {
    func_801A15D4_arg0 *task;

    func_800BB084(D_801A3828);
    // the image is in VRAM now, so its memory is reused
    D_801C508C = (D_801C508C_data *)D_801A3828;
    D_801C5064 = arg0;
    D_801C5068 = &D_800EF2D0[arg0->slot];
    D_801C5068->pos.vy = -5440;
    D_801C5068->flags |= BATTLE_SLOT_FLAG_UNK1000;
    func_800B2A00(&D_801A3818, D_801C5074, sizeof(D_801C5074[0]), 1);
    task = func_800B2A84(&D_801A3818, func_801A15D4);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A324C);
    return &D_801A3818;
}
