/**
 * @file effect_133_2EF0.c
 * @brief Hypnotize
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/lib/pose.h"
#include "effect/effect_133_20E0.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_133_2EF0.h"

// A matrix whose rotation is copied as words, the last one a halfword.
typedef struct {
    /** 0x00 */ s32 words[4];
    /** 0x10 */ s16 unk10;
} func_801A306C_rot;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A2FC4_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[39];
} func_801A306C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[16];
} func_801A3188_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10[3];
    /** 0x1C */ s32 unk1C[42];
} func_801A3340_arg0;

typedef struct {
    /** 0x000 */ func_801A2FC4_arg0 unk0[32];
    /** 0x280 */ func_801A3188_arg0 unk280[16];
    /** 0x7C0 */ func_801A306C_arg0 unk7C0[8];
    /** 0xD40 */ func_801A3340_arg0 unkD40;
    /** 0xE04 */ u8 unkE04[2][0x10000];
} D_801AEF24_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3720_arg0;

extern BattleSpriteAnim D_801A3A50;
extern EffectPoseModel D_801A3BF0;
extern u8 D_801AECC8[];
extern u8 D_801AED74[];
extern SVECTOR D_801AEE54[];
extern func_800B2A84_List D_801AEE94;
extern func_800B2A84_List D_801AEEA4;
extern func_800B2A84_List D_801AEEB4;
extern func_800B2A84_List D_801AEEC4;
extern func_800B2A84_List D_801AEED4;
extern EffectPoseModel *D_801AEEE4[];
extern EffectPoseModel *D_801AEF04[];
extern D_801AEF24_Struct D_801AEF24;
extern EffectAnimSet *D_801D7744;
extern BattleEffectSlot *D_801D7748;
extern func_801A3720_arg0 D_801D7754;
extern D_801AEF24_Struct *D_801D776C;

s32 func_801A2FC4(func_801A2FC4_arg0 *arg0);
s32 func_801A306C(func_801A306C_arg0 *arg0);
s32 func_801A3188(func_801A3188_arg0 *arg0);
s32 func_801A3340(func_801A3340_arg0 *arg0);
s32 func_801A3720(func_801A3720_arg0 *arg0);

void func_801A2EF0(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801D7748->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801D7748->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

s32 func_801A2FC4(func_801A2FC4_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 1024, -256);
    head = &D_801D7768;
    prim->anim = &D_801A3A50;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 14 ? 2 : 0;
}

s32 func_801A306C(func_801A306C_arg0 *arg0) {
    func_801A21E4_arg2 req;
    SVECTOR pos;

    func_801A2EF0(&arg0->unkC, &pos);
    ((func_801A306C_rot *)&req.unk0)->words[0] = ((func_801A306C_rot *)&D_800F02C8)->words[0];
    ((func_801A306C_rot *)&req.unk0)->words[1] = ((func_801A306C_rot *)&D_800F02C8)->words[1];
    ((func_801A306C_rot *)&req.unk0)->words[2] = ((func_801A306C_rot *)&D_800F02C8)->words[2];
    ((func_801A306C_rot *)&req.unk0)->words[3] = ((func_801A306C_rot *)&D_800F02C8)->words[3];
    req.unk0.m[2][2] = D_800F02C8.m[2][2];
    gte_SetRotMatrix(&req.unk0);
    gte_ldv0(&pos);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvnl(req.unk0.t);
    req.unk0.t[0] += D_800F02C8.t[0];
    req.unk0.t[1] += D_800F02C8.t[1];
    req.unk0.t[2] += D_800F02C8.t[2];
    req.unk20 = -0x80;
    req.unk24 = (SVECTOR *)D_801D776C->unkE04[0];
    return effectPoseWalk(arg0->unk14, func_801A21E4, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

s32 func_801A3188(func_801A3188_arg0 *arg0) {
    func_801A21E4_arg2 req;

    gte_lddp(arg0->unkC.pad);
    gte_ldsv(D_800F02C8.m[0]);
    gte_gpf1();
    gte_stsv(req.unk0.m[0]);
    gte_ldsv(D_800F02C8.m[1]);
    gte_gpf1();
    gte_stsv(req.unk0.m[1]);
    gte_ldsv(D_800F02C8.m[2]);
    gte_gpf1();
    gte_stsv(req.unk0.m[2]);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(&arg0->unkC);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvnl(req.unk0.t);
    req.unk0.t[0] += D_800F02C8.t[0];
    req.unk0.t[1] += D_800F02C8.t[1];
    req.unk0.t[2] += D_800F02C8.t[2];
    req.unk20 = -0x80;
    req.unk24 = (SVECTOR *)D_801D776C->unkE04[0];
    return effectPoseWalk(arg0->unk14, func_801A21E4, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

s32 func_801A3340(func_801A3340_arg0 *arg0) {
    func_801A21E4_arg2 req;
    SVECTOR pos;
    func_801A306C_arg0 *ray;
    func_801A3188_arg0 *flash;
    func_801A2FC4_arg0 *spark;
    BattleEffectSlot *target;
    s32 joint;
    u32 time;

    time = arg0->unkC;
    if (time < 30) {
        func_800C6DEC(D_801D7748, &pos);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        gte_ldv0(&pos);
        gte_rtps();
        gte_stsxy(&pos);
        req.unk0.t[0] = (160 - pos.vx) * 16;
        req.unk0.t[1] = (120 - pos.vy) * 16;
        req.unk0.t[2] = D_800FA500 * 16 - D_800FA500 * 4;
        func_800B51F8((VECTOR *)req.unk0.t, &req.unk0);
        req.unk0.t[0] = -req.unk0.t[0];
        req.unk0.t[1] = -req.unk0.t[1];
        req.unk0.t[2] = D_800FA500 * 16;
        req.unk20 = 0;
        req.unk24 = (SVECTOR *)D_801D776C->unkE04[0];
        effectPoseWalk(arg0->unk1C, func_801A21E4, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801AED74, 0, 128);
    }
    time = arg0->unkC;
    if (time < 16 && (time & 1) == 0) {
        ray = func_800B2A84(&D_801AEEB4, func_801A306C);
        time >>= 1;
        if (ray != NULL) {
            ray->unkC = D_801AEE54[time];
            effectPoseInit(D_801AEEE4[time], ray->unk14, sizeof(ray->unk14));
        }
    }
    time = arg0->unkC - 2;
    if (time < 21 && (time & 1) == 0) {
        flash = func_800B2A84(&D_801AEEA4, func_801A3188);
        if (flash != NULL) {
            target = arg0->unk10[(rand() * arg0->unkE) >> 15];
            joint = (rand() * target->unk060.mesh->skeleton->count) >> 15;
            func_800B3960(target, joint, rand() >> 3, &flash->unkC);
            flash->unkC.vx += (rand() & 0x7FF) - 0x400;
            flash->unkC.pad = (rand() >> 4) + 0x800;
            effectPoseInit(D_801AEF04[(time >> 1) & 7], flash->unk14, sizeof(flash->unk14));
        }
    }
    time = arg0->unkC - 18;
    if (time < 24 && (time & 1) == 0) {
        spark = func_800B2A84(&D_801AEE94, func_801A2FC4);
        if (spark != NULL) {
            func_800B3960(arg0->unk10[(rand() * arg0->unkE) >> 15], FUNC_800B3960_UNK_F0, 0, &spark->unkC);
            spark->unkC.vx += (rand() & 0x1FF) - 0x100;
            spark->unkC.vy += (rand() & 0x1FF) - 0x180;
            spark->unkC.vz += (rand() & 0x1FF) - 0x100;
            spark->unkC.pad = 0;
        }
    }
    if (arg0->unkC == 34) {
        func_800C00D8(D_801D7744->anims->parts, D_801D7744->anims->unk010);
    }
    arg0->unkC++;
    return arg0->unkC >= 42 ? 2 : 0;
}

s32 func_801A3720(func_801A3720_arg0 *arg0) {
    func_801A3340_arg0 *task;
    s32 running;
    s32 rays;
    s32 flashes;
    s32 sparks;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D7768 = D_801D776C->unkE04[0];
    } else {
        arg0->unk10 = 1;
        D_801D7768 = D_801D776C->unkE04[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801AEEC4, &D_801D776C->unkD40, sizeof(D_801D776C->unkD40), 1);
            func_800B2A00(&D_801AEEB4, D_801D776C->unk7C0, sizeof(D_801D776C->unk7C0[0]), 8);
            func_800B2A00(&D_801AEEA4, D_801D776C->unk280, sizeof(D_801D776C->unk280[0]), 16);
            func_800B2A00(&D_801AEE94, D_801D776C->unk0, sizeof(D_801D776C->unk0[0]), 32);
            task = func_800B2A84(&D_801AEEC4, func_801A3340);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3340_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkE = D_801D7744->anims->unk010;
            for (i = 0; i < task->unkE; i++) {
                task->unk10[i] = &D_800EF2D0[D_801D7744->anims->parts[i].half[0].unk0];
            }
            effectPoseInit(&D_801A3BF0, task->unk1C, sizeof(task->unk1C));
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801AEEC4);
        rays = func_800B2B68(&D_801AEEB4);
        flashes = func_800B2B68(&D_801AEEA4);
        sparks = func_800B2B68(&D_801AEE94);
        if (arg0->unkF != 0 && running == 0 && rays == 0 && flashes == 0 && sparks == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3980(EffectAnimSet *arg0) {
    func_801A3720_arg0 *task;

    func_800BB084(&D_801AEF24);
    D_801D776C = &D_801AEF24;
    D_801D7744 = arg0;
    D_801D7748 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AEED4, &D_801D7754, sizeof(D_801D7754), 1);
    task = func_800B2A84(&D_801AEED4, func_801A3720);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AECC8);
    return &D_801AEED4;
}
