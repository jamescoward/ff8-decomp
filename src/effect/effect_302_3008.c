/**
 * @file effect_302_3008.c
 * @brief Snipe Laser
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/lib/pose.h"
#include "effect/effect_302_20E0.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_302_3008.h"

// A matrix whose rotation is copied as words, the last one a halfword.
typedef struct {
    /** 0x00 */ s32 words[4];
    /** 0x10 */ s16 unk10;
} func_801A3238_rot;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ MATRIX unkC;
    /** 0x2C */ s32 unk2C[31];
} func_801A3008_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3070_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A3190_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ s32 unk1C[236];
    /** 0x3CC */ s32 unk3CC[58];
    /** 0x4B4 */ s32 unk4B4[108];
} func_801A346C_arg0;

typedef struct {
    /** 0x0000 */ func_801A3008_arg0 unk0[8];
    /** 0x0540 */ func_801A3070_arg0 unk540[16];
    /** 0x0780 */ func_801A3190_arg0 unk780[16];
    /** 0x08C0 */ func_801A346C_arg0 unk8C0[2];
    /** 0x1588 */ SVECTOR unk1588[49];
    /** 0x1710 */ u8 unk1710[2][0x10000];
} D_801ABA50_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3BFC_arg0;

extern BattleSpriteAnim D_801A3FC0;
extern BattleSpriteAnim D_801A41D0;
extern EffectPoseModel D_801A5A44;
extern EffectPoseModel D_801A6CB0;
extern EffectPoseModel D_801A986C;
extern u8 D_801AB664[];
extern u8 D_801AB900[];
extern func_800B2A84_List D_801AB9F0;
extern func_800B2A84_List D_801ABA00;
extern func_800B2A84_List D_801ABA10;
extern func_800B2A84_List D_801ABA20;
extern func_800B2A84_List D_801ABA30;
extern D_801ABA50_Struct D_801ABA50;
extern EffectAnimSet *D_801D4670;
extern BattleEffectSlot *D_801D4674;
extern func_801A3BFC_arg0 D_801D4680;
extern D_801ABA50_Struct *D_801D4698;

s32 func_801A3008(func_801A3008_arg0 *arg0);
s32 func_801A3070(func_801A3070_arg0 *arg0);
s32 func_801A3190(func_801A3190_arg0 *arg0);
s32 func_801A346C(func_801A346C_arg0 *arg0);
s32 func_801A3BFC(func_801A3BFC_arg0 *arg0);

s32 func_801A3008(func_801A3008_arg0 *arg0) {
    func_801A2274_arg2 req;

    CompMatrix(&D_800F02C8, &arg0->unkC, &req.unk0);
    req.unk20 = 0;
    req.unk24 = D_801D4698->unk1588;
    return effectPoseWalk(arg0->unk2C, func_801A2274, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

s32 func_801A3070(func_801A3070_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 3072, -768);
    head = &D_801D4694;
    prim->anim = &D_801A41D0;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    if (arg0->unkC.pad >= 16) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    if (arg0->unkC.pad < 12) {
        arg0->unk14.vx += arg0->unk1C.vx;
        arg0->unk14.vy += arg0->unk1C.vy;
        arg0->unk14.vz += arg0->unk1C.vz;
    }
    return 0;
}

s32 func_801A3190(func_801A3190_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 2800, -1024);
    head = &D_801D4694;
    prim->anim = &D_801A3FC0;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

void func_801A3238(MATRIX *arg0, SVECTOR *arg1, SVECTOR *arg2, s32 *arg3) {
    func_801A2274_arg2 req; // filled in as for a pose walk that isn't here

    gte_SetRotMatrix(arg0);
    gte_ldv0(arg2);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(arg2);
    arg2->vx += arg1->vx;
    arg2->vy += arg1->vy;
    arg2->vz += arg1->vz;
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg2);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvnl(req.unk0.t);
    req.unk0.t[0] += D_800F02C8.t[0];
    req.unk0.t[1] += D_800F02C8.t[1];
    req.unk0.t[2] += D_800F02C8.t[2];
    ((func_801A3238_rot *)&req.unk0)->words[0] = ((func_801A3238_rot *)&D_800F02C8)->words[0];
    ((func_801A3238_rot *)&req.unk0)->words[1] = ((func_801A3238_rot *)&D_800F02C8)->words[1];
    ((func_801A3238_rot *)&req.unk0)->words[2] = ((func_801A3238_rot *)&D_800F02C8)->words[2];
    ((func_801A3238_rot *)&req.unk0)->words[3] = ((func_801A3238_rot *)&D_800F02C8)->words[3];
    req.unk0.m[2][2] = D_800F02C8.m[2][2];
    req.unk20 = 0;
    req.unk24 = D_801D4698->unk1588;
}

void func_801A3398(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801D4674->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801D4674->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

INCLUDE_ASM("asm/ovl/effect_302/nonmatchings/effect_302_3008", func_801A346C);

s32 func_801A3BFC(func_801A3BFC_arg0 *arg0) {
    func_801A346C_arg0 *task;
    BattleEffectSlot *target;
    s32 running;
    s32 flashes;
    s32 sparks;
    s32 rings;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D4694 = D_801D4698->unk1710[0];
    } else {
        arg0->unk10 = 1;
        D_801D4694 = D_801D4698->unk1710[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801ABA20, D_801D4698->unk8C0, sizeof(D_801D4698->unk8C0[0]), 2);
            func_800B2A00(&D_801ABA10, D_801D4698->unk780, sizeof(D_801D4698->unk780[0]), 16);
            func_800B2A00(&D_801ABA00, D_801D4698->unk540, sizeof(D_801D4698->unk540[0]), 16);
            func_800B2A00(&D_801AB9F0, D_801D4698->unk0, sizeof(D_801D4698->unk0[0]), 8);
        }
        if (arg0->unkE <= D_801D4670->anims->unk011) {
            target = &D_800EF2D0[D_801D4670->anims[arg0->unkE].parts->half[0].unk0];
            for (i = 0; i < 2; i++) {
                task = func_800B2A84(&D_801ABA20, func_801A346C);
                if (task != NULL) {
                    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A346C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                    task->unkC = i * -2;
                    task->unkE = i;
                    task->unk10 = target;
                    func_800B3960(target, FUNC_800B3960_UNK_F1, 0, &task->unk14);
                    arg0->unkE++;
                    effectPoseInit(&D_801A6CB0, task->unk1C, sizeof(task->unk1C));
                    effectPoseInit(&D_801A986C, task->unk3CC, sizeof(task->unk3CC));
                    effectPoseInit(&D_801A5A44, task->unk4B4, sizeof(task->unk4B4));
                }
            }
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801ABA20);
        flashes = func_800B2B68(&D_801ABA10);
        sparks = func_800B2B68(&D_801ABA00);
        rings = func_800B2B68(&D_801AB9F0);
    }
    if (arg0->unkC == 20) {
        func_800C4764(D_801AB900, 0, 128);
    }
    if (arg0->unkF != 0 && running == 0 && flashes == 0 && sparks == 0 && rings == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3EF0(EffectAnimSet *arg0) {
    func_801A3BFC_arg0 *task;

    func_800BB084(&D_801ABA50);
    D_801D4698 = &D_801ABA50;
    D_801D4670 = arg0;
    D_801D4674 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801ABA30, &D_801D4680, sizeof(D_801D4680), 1);
    task = func_800B2A84(&D_801ABA30, func_801A3BFC);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AB664);
    return &D_801ABA30;
}
