/**
 * @file effect_280_3298.c
 * @brief Full Cure
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/lib/pose.h"
#include "effect/effect_280_20E0.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "psxsdk/libc.h"
#include "effect/effect_280_3298.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A3368_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s32 unk18[561];
} func_801A340C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10[3];
} func_801A3524_arg0;

typedef struct {
    /** 0x0000 */ func_801A3368_arg0 unk0[16];
    /** 0x0140 */ func_801A340C_arg0 unk140[3];
    /** 0x1BD4 */ func_801A3524_arg0 unk1BD4;
    /** 0x1BF0 */ SVECTOR unk1BF0[64];
    /** 0x1DF0 */ u8 unk1DF0[2][0x10000];
} D_801A7314_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3678_arg0;

extern BattleSpriteAnim D_801A397C;
extern EffectPoseModel D_801A3A6C;
extern u8 D_801A6FF4[];
extern u8 D_801A712C[];
extern EffectAnimSet *D_801A7288;
extern BattleEffectSlot *D_801A728C;
extern func_800B2A84_List D_801A7290;
extern func_800B2A84_List D_801A72A0;
extern func_800B2A84_List D_801A72B0;
extern func_800B2A84_List D_801A72C0;
extern func_801A3678_arg0 D_801A72D0;
extern s32 D_801A72E8;
extern s32 D_801A72EC;
extern D_801A7314_Struct *D_801A72F0;
extern D_801A7314_Struct D_801A7314;

s32 func_801A3368(func_801A3368_arg0 *arg0);
s32 func_801A340C(func_801A340C_arg0 *arg0);
s32 func_801A3524(func_801A3524_arg0 *arg0);
s32 func_801A3678(func_801A3678_arg0 *arg0);

void func_801A3298(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801A7288->anims->unk010; i++) {
        if (D_801A7288->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801A7288->anims->parts[i]);
        }
    }
}

s32 func_801A3368(func_801A3368_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 2048, -512);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801A72E4;
    prim->anim = &D_801A397C;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 8 ? 2 : 0;
}

s32 func_801A340C(func_801A340C_arg0 *arg0) {
    func_801A2398_arg2 req;
    func_801A3368_arg0 *task;

    req.unk0 = arg0->unk10;
    req.unk8 = -0x80;
    req.unkC = D_801A72F0->unk1BF0;
    effectPoseWalk(arg0->unk18, func_801A2398, (EffectDrawRequest *)&req);
    if (arg0->unk10.pad >= 19 && (arg0->unk10.pad & 1) == 0) {
        task = func_800B2A84(&D_801A7290, func_801A3368);
        if (task != NULL) {
            func_800B3960(arg0->unkC, arg0->unk10.pad % arg0->unkC->unk060.mesh->skeleton->count, 0, &task->unkC);
            task->unkC.pad = 0;
        }
    }
    arg0->unk10.pad++;
    if (arg0->unk10.pad >= 30) {
        func_801A3298(arg0->unkC);
        return 2;
    }
    return 0;
}

s32 func_801A3524(func_801A3524_arg0 *arg0) {
    func_801A340C_arg0 *task;
    BattleEffectSlot *target;
    u32 time;
    u32 i;

    if (arg0->unkC < 8) {
        D_801A72EC = arg0->unkC << 8;
    } else if (arg0->unkC >= 58) {
        D_801A72EC = (65 - arg0->unkC) << 8;
    } else {
        D_801A72EC = 0x800;
    }
    time = arg0->unkC;
    if (time < 63) {
        i = time / 20;
        if (time == i * 20 && i < arg0->unkE) {
            task = func_800B2A84(&D_801A72A0, func_801A340C);
            if (task != NULL) {
                target = arg0->unk10[i];
                task->unkC = target;
                func_800B3960(target, FUNC_800B3960_UNK_F1, 0, &task->unk10);
                task->unk10.pad = 0;
                effectPoseInit(&D_801A3A6C, task->unk18, sizeof(task->unk18));
                func_800C4764(D_801A712C, 0, 128);
            }
        }
    }
    arg0->unkC++;
    if (arg0->unkC >= 65) {
        D_801A72EC = 0;
        return 2;
    }
    return 0;
}

s32 func_801A3678(func_801A3678_arg0 *arg0) {
    func_801A3524_arg0 *task;
    s32 running;
    s32 flashes;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A72E4 = D_801A72F0->unk1DF0[0];
    } else {
        arg0->unk10 = 1;
        D_801A72E4 = D_801A72F0->unk1DF0[1];
    }
    D_801A72EC = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A72B0, &D_801A72F0->unk1BD4, sizeof(D_801A72F0->unk1BD4), 1);
            func_800B2A00(&D_801A72A0, D_801A72F0->unk140, sizeof(D_801A72F0->unk140[0]), 3);
            func_800B2A00(&D_801A7290, D_801A72F0->unk0, sizeof(D_801A72F0->unk0[0]), 16);
            task = func_800B2A84(&D_801A72B0, func_801A3524);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3524_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkE = D_801A7288->anims->unk010;
            for (i = 0; i < task->unkE; i++) {
                task->unk10[i] = &D_800EF2D0[D_801A7288->anims->parts[i].half[0].unk0];
            }
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A72B0);
        func_800B2B68(&D_801A72A0);
        flashes = func_800B2B68(&D_801A7290);
    }
    func_800C6DB4(D_801A72EC, 0);
    if (arg0->unkF != 0 && running == 0 && flashes == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A38A8(EffectAnimSet *arg0) {
    func_801A3678_arg0 *task;

    func_800BB084(&D_801A7314);
    D_801A72F0 = &D_801A7314;
    D_801A72E8 = rand();
    D_801A7288 = arg0;
    D_801A728C = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A72C0, &D_801A72D0, sizeof(D_801A72D0), 1);
    task = func_800B2A84(&D_801A72C0, func_801A3678);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A6FF4);
    return &D_801A72C0;
}
