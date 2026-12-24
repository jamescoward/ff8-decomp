/**
 * @file effect_288_3024.c
 * @brief Rapture
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/effect_288_20E0.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_288_3024.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s8 unk20;
    /** 0x21 */ s8 unk21;
    /** 0x22 */ s8 unk22;
    /** 0x23 */ u8 pad23;
} func_801A30F4_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A3270_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ u8 unk10;
    /** 0x011 */ u8 pad11[0x3];
    /** 0x014 */ BattleEffectSlot *unk14;
    /** 0x018 */ s32 unk18[63];
    /** 0x114 */ s32 unk114[195];
} func_801A3324_arg0;

typedef struct {
    /** 0x0000 */ func_801A3324_arg0 unk0[6];
    /** 0x18C0 */ func_801A30F4_arg0 unk18C0[48];
    /** 0x1F80 */ func_801A3270_arg0 unk1F80[48];
    /** 0x2340 */ SVECTOR unk2340[36];
    /** 0x2460 */ u8 unk2460[2][0x18000];
} D_801A80D8_Struct;

#define FUNC_801A3324_FLAG_4 0x4

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
    /** 0x12 */ u8 pad12[2];
    /** 0x14 */ s32 unk14;
} func_801A389C_arg0;

extern BattleSpriteAnim D_801A3C60;
extern s32 D_801A3DB8[];
extern EffectPoseModel D_801A3FB0;
extern EffectPoseModel D_801A4E08;
extern u8 D_801A7DF8[];
extern u8 D_801A7F78[];
extern EffectAnimSet *D_801A8054;
extern func_800B2A84_List D_801A8058;
extern func_800B2A84_List D_801A8068;
extern func_800B2A84_List D_801A8078;
extern func_800B2A84_List D_801A8088;
extern func_801A389C_arg0 D_801A8098;
extern SVECTOR D_801A80B4;
extern CVECTOR D_801A80BC[];
extern D_801A80D8_Struct *D_801A80D4;
extern D_801A80D8_Struct D_801A80D8;

s32 func_801A30F4(func_801A30F4_arg0 *arg0);
s32 func_801A3270(func_801A3270_arg0 *arg0);
s32 func_801A3324(func_801A3324_arg0 *arg0);
s32 func_801A389C(func_801A389C_arg0 *arg0);

void func_801A3024(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801A8054->anims->unk010; i++) {
        if (D_801A8054->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801A8054->anims->parts[i]);
        }
    }
}

s32 func_801A30F4(func_801A30F4_arg0 *arg0) {
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    RotMatrix(&arg0->unk18, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unkE;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = D_801A3DB8;
    prim->flags = 0;
    D_801A80B0 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801A80B0);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unk18.vx += arg0->unk20;
    arg0->unk18.vy += arg0->unk21;
    arg0->unk18.vz += arg0->unk22;
    arg0->unk10.vy += arg0->unk10.pad;
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkE -= 0x100;
        if (arg0->unkE < 0x100) {
            return 2;
        }
    }
    return 0;
}

s32 func_801A3270(func_801A3270_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 4096, -1024);
    head = &D_801A80B0;
    prim->anim = &D_801A3C60;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vy += 30;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 12 ? 2 : 0;
}

s32 func_801A3324(func_801A3324_arg0 *arg0) {
    func_801A2274_arg2 req;
    SVECTOR head;
    SVECTOR pos;
    SVECTOR foot;
    SVECTOR dir;
    func_801A30F4_arg0 *feather;
    func_801A3270_arg0 *spark;
    u32 time;
    s32 phase;
    s32 angle;
    s32 radius;
    s32 i;

    func_800C6DEC(arg0->unk14, &pos);
    req.unk20.vy = req.unk20.vz = req.unk20.vx = ((arg0->unk14->unk026 >> 1) + 0x800) >> 2;
    req.unk20.pad = 1;
    time = arg0->unkC - 4;
    if (time < 26) {
        if (time < 4) {
            // The match needs the count to go down.
            for (i = 2; i != 0; i--) {
                s32 turn;
                s32 spread;

                feather = func_800B2A84(&D_801A8068, func_801A30F4);
                if (feather != NULL) {
                    feather->unkC = 0;
                    feather->unkE = (rand() & 0x7FF) + 0x800;
                    turn = rand();
                    spread = ((rand() + 0x10000) * req.unk20.vx) >> 16;
                    feather->unk10.vx = pos.vx + ((rsin(turn) * spread) >> 12);
                    feather->unk10.vz = pos.vz + ((rcos(turn) * spread) >> 12);
                    feather->unk10.vy = 0;
                    feather->unk10.pad = -((rand() + 0x8000) * req.unk20.vx) >> 18;
                    feather->unk18.vx = rand();
                    feather->unk18.vy = rand();
                    feather->unk18.vz = rand();
                    feather->unk20 = rand() - 128;
                    feather->unk21 = rand() - 128;
                    feather->unk22 = rand() - 128;
                }
            }
        }
        effectMatrixSetRotY(-arg0->unk14->facing, &req.unk0);
        func_800B3960(arg0->unk14, FUNC_800B3960_UNK_F1, 0, &foot);
        req.unk0.t[0] = foot.vx;
        req.unk0.t[2] = foot.vz;
        req.unk0.t[1] = arg0->unk14->unk024;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk30 = 0;
        req.unk34 = D_801A80D4->unk2340;
        effectPoseWalk(arg0->unk18, func_801A2274, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 8;
    // The match needs flags and the next halfword read as one word here.
    if (time < 66 &&
        (*(u32 *)&arg0->unk14->flags & (BATTLE_SLOT_FLAG_UNK02 | BATTLE_SLOT_FLAG_UNK04)) == BATTLE_SLOT_FLAG_UNK02) {
        effectMatrixSetRotY(-arg0->unk14->facing, &req.unk0);
        func_800B3960(arg0->unk14, FUNC_800B3960_UNK_F0, 0, &head);
        req.unk0.t[0] = head.vx;
        req.unk0.t[1] = head.vy;
        req.unk0.t[2] = head.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        ApplyMatrixSV(&req.unk0, &D_801A80B4, &dir);
        req.unk34 = D_801A80D4->unk2340;
        req.unk30 = (dir.vz * (arg0->unk14->unk026 + 0x800)) >> 15;
        effectPoseWalk(arg0->unk114, func_801A2274, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801A7F78, 0, 128);
    }
    time = arg0->unkC;
    if (time < 16 && !(time & 1)) {
        s32 turn;
        s32 spread;

        spark = func_800B2A84(&D_801A8058, func_801A3270);
        if (spark != NULL) {
            turn = rand();
            spread = ((rand() + 0x10000) * req.unk20.vx) >> 16;
            spark->unkC.vx = pos.vx + ((rsin(turn) * spread) >> 12);
            spark->unkC.vz = pos.vz + ((rcos(turn) * spread) >> 12);
            spark->unkC.vy = -((rand() + 0x8000) * req.unk20.vx) >> 15;
            spark->unkC.pad = 0;
        }
    }
    time = arg0->unkC - 23;
    if (time < 40) {
        phase = (time << 13) / 40;
        arg0->unk14->flags |= BATTLE_SLOT_FLAG_UNK1000;
        if (arg0->unk10 != 0) {
            arg0->unk14->pos.vy = arg0->unkE + (((rcos(phase) - ONE) * req.unk20.vx) >> 14);
        } else {
            angle = ONE - rcos(phase >> 2);
            angle = ONE - rcos(angle >> 2);
            arg0->unk14->pos.vy = arg0->unkE + (((rcos(phase) - ONE) * req.unk20.vx) >> 12) -
                                  ((angle * req.unk20.vx) >> 10);
        }
    } else if (time == 40) {
        arg0->unk14->flags &= ~BATTLE_SLOT_FLAG_UNK1000;
        arg0->unk14->pos.vy = arg0->unkE;
        func_801A3024(arg0->unk14);
        if (arg0->unk10 == 0) {
            arg0->unk14->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
    if (arg0->unkC >= 74) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A389C(func_801A389C_arg0 *arg0) {
    func_801A3324_arg0 *task;
    CVECTOR colour;
    u32 time;
    s32 level;
    s32 weight;
    s32 index;
    s32 running;

    if (arg0->unk14 != 0) {
        arg0->unk14 = 0;
        D_801A80B0 = D_801A80D4->unk2460[0];
    } else {
        arg0->unk14 = 1;
        D_801A80B0 = D_801A80D4->unk2460[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unk11 == 0) {
            arg0->unk11 = 1;
            func_800B2A00(&D_801A8078, D_801A80D4->unk0, sizeof(D_801A80D4->unk0[0]), 6);
            func_800B2A00(&D_801A8068, D_801A80D4->unk18C0, sizeof(D_801A80D4->unk18C0[0]), 48);
            func_800B2A00(&D_801A8058, D_801A80D4->unk1F80, sizeof(D_801A80D4->unk1F80[0]), 48);
        }
        if (arg0->unk10 < D_801A8054->anims->unk010) {
            task = func_800B2A84(&D_801A8078, func_801A3324);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3324_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unk14 = &D_800EF2D0[D_801A8054->anims->parts[arg0->unk10].half[0].unk0];
                task->unk10 = D_801A8054->anims->parts[arg0->unk10].half[0].unk3 & FUNC_801A3324_FLAG_4;
                task->unkE = task->unk14->pos.vy;
                effectPoseInit(&D_801A3FB0, task->unk18, sizeof(task->unk18));
                effectPoseInit(&D_801A4E08, task->unk114, sizeof(task->unk114));
            }
            arg0->unk10++;
        }
    }
    level = 0;
    *(s32 *)&colour = 0;
    time = arg0->unkE - 1;
    if (time < 74) {
        level = time << 8;
        if (time >= 12) {
            level = 0xC00;
            if (time >= 62) {
                level = (74 - time) << 8;
            }
        }
        weight = time * 0x5000 / 74;
        index = weight >> 12;
        LoadAverageCol(&D_801A80BC[index].r, &D_801A80BC[index + 1].r, ONE - (weight & 0xFFF), weight & 0xFFF, &colour.r);
    }
    running = func_800B2B68(&D_801A8078);
    func_800B2B68(&D_801A8068);
    func_800B2B68(&D_801A8058);
    func_800C6DB4(level, *(s32 *)&colour);
    if (arg0->unk11 != 0 && running == 0) {
        func_800C6DB4(0, 0);
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    arg0->unkE++;
    return 0;
}

func_800B2A84_List *func_801A3BBC(EffectAnimSet *arg0) {
    func_801A389C_arg0 *task;

    func_800BB084(&D_801A80D8);
    D_801A80D4 = &D_801A80D8;
    D_801A8054 = arg0;
    func_800B2A00(&D_801A8088, &D_801A8098, sizeof(D_801A8098), 1);
    task = func_800B2A84(&D_801A8088, func_801A389C);
    effectFillWords((s32 *)&task->unkC, 0, 3); // clears unkC to unk14 as three words
    func_800C3BE0(D_801A7DF8);
    return &D_801A8088;
}
