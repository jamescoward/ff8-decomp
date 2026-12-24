/**
 * @file effect_135_3080.c
 * @brief Reflect Beam
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/pose.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_135_3080.h"
#include "effect/effect_135_20E0.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A3080_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3F78_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A31D0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ s32 unk1C[196];
} func_801A33A8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ s16 *unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ s32 unk1C[126];
    /** 0x214 */ s32 unk214[22];
} func_801A3624_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 unk10[3];
    /** 0x13 */ u8 unk13;
    /** 0x14 */ BattleEffectSlot *unk14[3];
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ s32 unk28[174];
} func_801A3AB0_arg0;

typedef struct {
    /** 0x0000 */ func_801A31D0_arg0 unk0[96];
    /** 0x0D80 */ func_801A33A8_arg0 unkD80[3];
    /** 0x1704 */ func_801A3624_arg0 unk1704[8];
    /** 0x2A64 */ func_801A3AB0_arg0 unk2A64;
    /** 0x2D44 */ SVECTOR unk2D44[68];
    /** 0x2F64 */ u8 unk2F64[2][0x18000];
} D_801AC32C_Struct;

// A matrix whose rotation is copied as words, the last one a halfword.
typedef struct {
    /** 0x00 */ s32 words[4];
    /** 0x10 */ s16 unk10;
} func_801A3624_rot;

extern BattleSpriteAnim D_801A441C;
extern BattleSpriteAnim D_801A44E0;
extern BattleSpriteAnim D_801A45D4;
extern s32 D_801A4794[];
extern EffectPoseModel D_801A615C;
extern EffectPoseModel D_801A7CB8;
extern EffectPoseModel D_801AA530;
extern EffectPoseModel D_801AB858;
extern u8 D_801ABF9C[];
extern u8 D_801AC198[];
extern func_800B2A84_List D_801AC2B4;
extern func_800B2A84_List D_801AC2C4;
extern func_800B2A84_List D_801AC2D4;
extern func_800B2A84_List D_801AC2E4;
extern func_800B2A84_List D_801AC2F4;
extern MATRIX D_801AC304;
extern s16 D_801AC324[];
extern D_801AC32C_Struct D_801AC32C;
extern EffectAnimSet *D_801DF290;
extern BattleEffectSlot *D_801DF294;
extern func_801A3F78_arg0 D_801DF2A0;
extern D_801AC32C_Struct *D_801DF2B8;

s32 func_801A3080(func_801A3080_arg0 *arg0);
s32 func_801A3128(func_801A3080_arg0 *arg0);
s32 func_801A31D0(func_801A31D0_arg0 *arg0);
void func_801A32D8(BattleEffectSlot *arg0);
s32 func_801A33A8(func_801A33A8_arg0 *arg0);
s32 func_801A3624(func_801A3624_arg0 *arg0);
s32 func_801A3AB0(func_801A3AB0_arg0 *arg0);
s32 func_801A3F78(func_801A3F78_arg0 *arg0);

s32 func_801A3080(func_801A3080_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 6000, -1024);
    head = &D_801DF2B4;
    prim->anim = &D_801A45D4;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

s32 func_801A3128(func_801A3080_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 2048, -1024);
    head = &D_801DF2B4;
    prim->anim = &D_801A441C;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 7 ? 2 : 0;
}

s32 func_801A31D0(func_801A31D0_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 2048, -512);
    head = &D_801DF2B4;
    prim->anim = &D_801A44E0;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 8 ? 2 : 0;
}

void func_801A32D8(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801DF290->anims->unk010; i++) {
        if (D_801DF290->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801DF290->anims->parts[i]);
        }
    }
}

s32 func_801A33A8(func_801A33A8_arg0 *arg0) {
    func_801A2274_arg2 req;
    func_801A3080_arg0 *flash;
    func_801A31D0_arg0 *spark;
    s32 i;

    if (arg0->unkC < 16) {
        if (!(arg0->unkC & 1)) {
            flash = func_800B2A84(&D_801AC2B4, func_801A3128);
            if (flash != NULL) {
                flash->unkC.pad = 0;
                flash->unkC.vx = arg0->unk14.vx + (rand() & 0xFF) - 0x80;
                flash->unkC.vy = arg0->unk14.vy + (rand() & 0x7F) - 0x40;
                flash->unkC.vz = arg0->unk14.vz + (rand() & 0xFF) - 0x80;
            }
        }
    } else {
        if (arg0->unkC < 32 && !(arg0->unkC & 3)) {
            flash = func_800B2A84(&D_801AC2B4, func_801A3080);
            if (flash != NULL) {
                flash->unkC.pad = 0;
                flash->unkC.vx = arg0->unk14.vx + (rand() & 0x1FF) - 0x100;
                flash->unkC.vy = arg0->unk14.vy + (rand() & 0x1FF) - 0x100;
                flash->unkC.vz = arg0->unk14.vz + (rand() & 0x1FF) - 0x100;
            }
        }
        if (arg0->unkC < 20) {
            for (i = 4; i != 0; i--) { // the match needs the count to go down
                spark = func_800B2A84(&D_801AC2B4, func_801A31D0);
                if (spark != NULL) {
                    spark->unkC = arg0->unk14;
                    spark->unkC.pad = 0;
                    spark->unk14.vx = (rand() & 0x1FF) - 0x100;
                    spark->unk14.vy = (rand() & 0x1FF) - 0x100;
                    spark->unk14.vz = (rand() & 0x1FF) - 0x100;
                    spark->unk1C.vx = -spark->unk14.vx >> 4;
                    spark->unk1C.vy = -spark->unk14.vy >> 4;
                    spark->unk1C.vz = -spark->unk14.vz >> 4;
                }
            }
        }
        req.unk0 = arg0->unk14;
        req.unk8 = -0x80;
        req.unkC = D_801DF2B8->unk2D44;
        if (effectPoseWalk(arg0->unk1C, func_801A2274, (EffectDrawRequest *)&req) == 0) {
            return 2;
        }
    }
    if (arg0->unkC == 25) {
        func_801A32D8(arg0->unk10);
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A3624(func_801A3624_arg0 *arg0) {
    func_801A2274_arg2 req;
    SVECTOR tip;
    MATRIX m;
    VECTOR dir;
    BattleEffectPrim *prim;
    EffectJoint *joint = &D_801DF294->unk060.mesh->skeleton->joints[*arg0->unk10];
    s32 weight;
    s32 length;
    s32 rise;
    s32 dx;
    s32 dz;
    s32 width;
    s32 row;
    s16 corner;

    if (arg0->unkC < 13) {
        ((func_801A3624_rot *)&m)->words[0] = ((func_801A3624_rot *)&joint->mtx)->words[0];
        ((func_801A3624_rot *)&m)->words[1] = ((func_801A3624_rot *)&joint->mtx)->words[1];
        ((func_801A3624_rot *)&m)->words[2] = ((func_801A3624_rot *)&joint->mtx)->words[2];
        corner = joint->mtx.m[2][2];
        row = ((func_801A3624_rot *)&joint->mtx)->words[3];
        m.m[2][2] = corner;
        ((func_801A3624_rot *)&m)->words[3] = row;
        gte_SetRotMatrix(&m);
        gte_SetTransMatrix(&joint->mtx);
        req.unk0.vx = 0;
        req.unk0.vy = 0;
        req.unk0.vz = -ONE;
        gte_ldv0(&req.unk0);
        gte_rt();
        gte_stsv(&req.unk0);
        req.unk8 = -0x80;
        req.unkC = D_801DF2B8->unk2D44;
        effectPoseWalk(arg0->unk1C, func_801A2274, (EffectDrawRequest *)&req);
        m.t[0] = req.unk0.vx;
        m.t[1] = req.unk0.vy;
        m.t[2] = req.unk0.vz;
        VectorNormalSS((SVECTOR *)m.m[0], (SVECTOR *)m.m[0]);
        VectorNormalSS((SVECTOR *)m.m[1], (SVECTOR *)m.m[1]);
        VectorNormalSS((SVECTOR *)m.m[2], (SVECTOR *)m.m[2]);
        weight = ((arg0->unkC + 1) << 12) / 13;
        tip.vx = tip.vy = 0;
        length = weight * 4;
        tip.vz = length;
        gte_SetRotMatrix(&m);
        gte_SetTransMatrix(&m);
        gte_ldv0(&tip);
        gte_rt();
        gte_stsv(&tip);
        if (tip.vy <= 0) {
            rise = tip.vy - req.unk0.vy;
            dx = (req.unk0.vx - tip.vx) * req.unk0.vy / rise;
            dz = (req.unk0.vz - tip.vz) * req.unk0.vy / rise;
            tip.vy = 0;
            tip.vx = req.unk0.vx + dx;
            tip.vz = req.unk0.vz + dz;
            arg0->unkE = 1;
            arg0->unk14 = tip;
            dir.vx = tip.vx - req.unk0.vx;
            dir.vy = tip.vy - req.unk0.vy;
            dir.vz = tip.vz - req.unk0.vz;
            gte_ldlvl(&dir);
            gte_SQR(0);
            gte_stlvnl(&dir);
            length = SquareRoot0(dir.vx + dir.vy + dir.vz);
            length += length >> 4;
        }
        width = rsin(weight >> 1) >> 3;
        D_801AC304.m[0][0] = D_801AC304.m[1][1] = width;
        D_801AC304.m[2][2] = length;
        MulMatrix(&m, &D_801AC304);
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801A4794;
        prim->flags = 0x30;
        CompMatrix(&D_800F02C8, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        D_801DF2B4 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DF2B4);
        func_800B36B8(sizeof(BattleEffectPrim));
    } else if (arg0->unkE == 0) {
        return 2;
    }
    if (arg0->unkE != 0) {
        req.unk0 = arg0->unk14;
        req.unk8 = 0;
        req.unkC = D_801DF2B8->unk2D44;
        if (effectPoseWalk(arg0->unk214, func_801A2274, (EffectDrawRequest *)&req) == 0) {
            arg0->unkE = 0;
        }
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A3AB0(func_801A3AB0_arg0 *arg0) {
    func_801A2274_arg2 req;
    SVECTOR muzzle;
    SVECTOR target;
    VECTOR dir;
    MATRIX m;
    MATRIX unused; // the original reserves this stack space
    BattleEffectPrim *prim;
    BattleEffectSlot *slot;
    func_801A33A8_arg0 *hit;
    func_801A3624_arg0 *beam;
    u32 time;
    u32 weight;
    s32 length;
    s32 sine;
    s32 fade;
    s32 i;

    if (arg0->unkC >= 15) {
        if (arg0->unkC < 19) {
            fade = (arg0->unkC - 15) * 550;
        } else if (arg0->unkC >= 45) {
            fade = (57 - arg0->unkC) * 2200 / 12;
        } else {
            fade = 2200;
        }
        func_800C6DB4(fade, 0);
    }
    time = arg0->unkC - 15;
    if (time < 20) {
        func_800B3960(D_801DF294, 31, ONE, &muzzle);
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
        for (i = 2; i != -1; i--) { // the match needs the count to go down
            if (time - i < 10) {
                weight = ((time - i) << 12) / 10;
                target.vx = arg0->unk20.vx - ((s32)(weight * 5000) >> 12) + 2500;
                target.vy = arg0->unk20.vy;
                target.vz = arg0->unk20.vz;
                if (i == 0) {
                    prim->flags = 0x30;
                    if (arg0->unk13 < arg0->unkE) {
                        slot = arg0->unk14[arg0->unk13];
                        if (target.vx < slot->pos.vx) {
                            hit = func_800B2A84(&D_801AC2C4, func_801A33A8);
                            if (hit != NULL) {
                                hit->unkC = 0;
                                hit->unkE = arg0->unk10[arg0->unk13];
                                hit->unk10 = slot;
                                func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &hit->unk14);
                                hit->unk14.vy += 0x80;
                                effectPoseInit(&D_801AA530, hit->unk1C, sizeof(hit->unk1C));
                            }
                            arg0->unk13++;
                        }
                    }
                } else {
                    prim->depth = (i << 9) + 0x800;
                    prim->flags = 0xF0;
                }
                dir.vx = target.vx - muzzle.vx;
                dir.vy = muzzle.vy - target.vy;
                dir.vz = muzzle.vz - target.vz;
                length = func_800B51F8(&dir, &m);
                m.t[0] = muzzle.vx;
                m.t[1] = muzzle.vy;
                m.t[2] = muzzle.vz;
                sine = rsin(((s32)weight >> 2) + 0x200);
                D_801AC304.m[0][0] = D_801AC304.m[1][1] = (sine + 0x800) >> 1;
                D_801AC304.m[2][2] = (sine * length) >> 11;
                MulMatrix(&m, &D_801AC304);
                prim->dispatch = D_801A4794;
                CompMatrix(&D_800F02C8, &m, &m);
                SetRotMatrix(&m);
                SetTransMatrix(&m);
                D_801DF2B4 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DF2B4);
            }
        }
        func_800B36B8(sizeof(BattleEffectPrim));
        req.unk0 = muzzle;
        req.unk8 = -0x80;
        req.unkC = D_801DF2B8->unk2D44;
        effectPoseWalk(arg0->unk28, func_801A2274, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801ABF9C, 0, 0x80);
    }
    time = arg0->unkC;
    if (time < 20 && !(time & 3)) {
        beam = func_800B2A84(&D_801AC2D4, func_801A3624);
        if (beam != NULL) {
            beam->unkE = 0;
            beam->unkC = 0;
            time >>= 2;
            beam->unk10 = &D_801AC324[time % 3];
            effectPoseInit(&D_801A615C, beam->unk1C, sizeof(beam->unk1C));
            effectPoseInit(&D_801AB858, beam->unk214, sizeof(beam->unk214));
        }
    }
    if (arg0->unkC >= 57) {
        func_800C6DB4(0, 0);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A3F78(func_801A3F78_arg0 *arg0) {
    SVECTOR pos;
    func_801A3AB0_arg0 *task;
    BattleEffectSlot *slot;
    s32 running;
    s32 beams;
    s32 hits;
    s32 sparks;
    s32 i;
    s32 j;
    u8 index;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801DF2B4 = D_801DF2B8->unk2F64[0];
    } else {
        arg0->unk10 = 1;
        D_801DF2B4 = D_801DF2B8->unk2F64[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801AC2E4, &D_801DF2B8->unk2A64, sizeof(D_801DF2B8->unk2A64), 1);
            func_800B2A00(&D_801AC2D4, D_801DF2B8->unk1704, sizeof(D_801DF2B8->unk1704[0]), 8);
            func_800B2A00(&D_801AC2C4, D_801DF2B8->unkD80, sizeof(D_801DF2B8->unkD80[0]), 3);
            func_800B2A00(&D_801AC2B4, D_801DF2B8->unk0, sizeof(D_801DF2B8->unk0[0]), 96);
            task = func_800B2A84(&D_801AC2E4, func_801A3AB0);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3AB0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkE = D_801DF290->anims->unk010;
            task->unk20.vx = task->unk20.vy = task->unk20.vz = 0;
            for (i = 0; i < task->unkE; i++) {
                task->unk10[i] = i;
                task->unk14[i] = &D_800EF2D0[D_801DF290->anims->parts[i].half[0].unk0];
                func_800C6DEC(task->unk14[i], &pos);
                task->unk20.vx += pos.vx;
                task->unk20.vy += pos.vy;
                task->unk20.vz += pos.vz;
            }
            task->unk20.vx /= task->unkE;
            task->unk20.vy /= task->unkE;
            task->unk20.vz /= task->unkE;
            for (i = 0; i < task->unkE - 1; i++) {
                for (j = i + 1; j < task->unkE; j++) {
                    if (task->unk14[i]->pos.vx < task->unk14[j]->pos.vx) {
                        slot = task->unk14[i];
                        task->unk14[i] = task->unk14[j];
                        task->unk14[j] = slot;
                        index = task->unk10[i];
                        task->unk10[i] = task->unk10[j];
                        task->unk10[j] = index;
                    }
                }
            }
            effectPoseInit(&D_801A7CB8, task->unk28, sizeof(task->unk28));
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801AC2E4);
        func_800BD1B4(&D_801DF294->unk060, &D_801DF294->mtx);
        beams = func_800B2B68(&D_801AC2D4);
        func_800BC420(&D_801DF294->unk060);
        hits = func_800B2B68(&D_801AC2C4);
        sparks = func_800B2B68(&D_801AC2B4);
        if (arg0->unkF != 0 && running == 0 && beams == 0 && hits == 0 && sparks == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A434C(EffectAnimSet *arg0) {
    func_801A3F78_arg0 *task;

    func_800BB084(&D_801AC32C);
    D_801DF2B8 = &D_801AC32C;
    D_801DF290 = arg0;
    D_801DF294 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AC2F4, &D_801DF2A0, sizeof(D_801DF2A0), 1);
    task = func_800B2A84(&D_801AC2F4, func_801A3F78);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AC198);
    return &D_801AC2F4;
}
