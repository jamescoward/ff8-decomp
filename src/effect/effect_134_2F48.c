/**
 * @file effect_134_2F48.c
 * @brief Beam Laser
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/pose.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "battle/bc_object14.h"
#include "effect/effect_134_2F48.h"
#include "effect/effect_134_20E0.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A3088_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3A6C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ MATRIX unkC;
    /** 0x2C */ s32 unk2C[22];
} func_801A2F48_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
} func_801A2FB0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ s32 unk1C[22];
    /** 0x074 */ s32 unk74[22];
    /** 0x0CC */ s32 unkCC[136];
    /** 0x2EC */ s32 unk2EC[41];
    /** 0x390 */ s32 unk390[108];
} func_801A32AC_arg0;

// func_801A32AC's two requests overlap on the stack, eight bytes apart.
typedef union {
    /** 0x00 */ func_801A21E4_arg2 unk0;
    struct {
        /** 0x00 */ u8 pad0[0x8];
        /** 0x08 */ func_801A21E4_arg2 unk8;
    } unk8;
} func_801A32AC_req;

typedef struct {
    /** 0x0000 */ func_801A2F48_arg0 unk0[8];
    /** 0x0420 */ func_801A2FB0_arg0 unk420[16];
    /** 0x05E0 */ func_801A3088_arg0 unk5E0[16];
    /** 0x0720 */ func_801A32AC_arg0 unk720[1];
    /** 0x0C60 */ SVECTOR unkC60[49];
    /** 0x0DE8 */ u8 unkDE8[2][0x10000];
} D_801A98F4_Struct;

// A matrix whose rotation is copied as words, the last one a halfword.
typedef struct {
    /** 0x00 */ s32 words[4];
    /** 0x10 */ s16 unk10;
} func_801A3130_rot;

extern BattleSpriteAnim D_801A3E98;
extern BattleSpriteAnim D_801A4044;
extern s32 D_801A41F0[];
extern EffectPoseModel D_801A58B8;
extern EffectPoseModel D_801A5FE0;
extern EffectPoseModel D_801A724C;
extern EffectPoseModel D_801A85CC;
extern EffectPoseModel D_801A912C;
extern u8 D_801A9658[];
extern u8 D_801A977C[];
extern func_800B2A84_List D_801A98A4;
extern func_800B2A84_List D_801A98B4;
extern func_800B2A84_List D_801A98C4;
extern func_800B2A84_List D_801A98D4;
extern func_800B2A84_List D_801A98E4;
extern D_801A98F4_Struct D_801A98F4;
extern EffectAnimSet *D_801D2514;
extern BattleEffectSlot *D_801D2518;
extern func_801A3A6C_arg0 D_801D2524;
extern s32 D_801D253C;
extern D_801A98F4_Struct *D_801D2540;

s32 func_801A2F48(func_801A2F48_arg0 *arg0);
s32 func_801A2FB0(func_801A2FB0_arg0 *arg0);
s32 func_801A3088(func_801A3088_arg0 *arg0);
void func_801A3130(MATRIX *arg0, SVECTOR *arg1, SVECTOR *arg2, s32 *arg3);
s32 func_801A32AC(func_801A32AC_arg0 *arg0);
s32 func_801A3A6C(func_801A3A6C_arg0 *arg0);

s32 func_801A2F48(func_801A2F48_arg0 *arg0) {
    func_801A21E4_arg2 req;

    CompMatrix(&D_800F02C8, &arg0->unkC, &req.unk0);
    req.unk20 = 0;
    req.unk24 = D_801D2540->unkC60;
    return effectPoseWalk(arg0->unk2C, func_801A21E4, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

s32 func_801A2FB0(func_801A2FB0_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 3072, -768);
    head = &D_801D2538;
    prim->anim = &D_801A4044;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

s32 func_801A3088(func_801A3088_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 4096, -1024);
    head = &D_801D2538;
    prim->anim = &D_801A3E98;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

void func_801A3130(MATRIX *arg0, SVECTOR *arg1, SVECTOR *arg2, s32 *arg3) {
    func_801A21E4_arg2 req;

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
    ((func_801A3130_rot *)&req.unk0)->words[0] = ((func_801A3130_rot *)&D_800F02C8)->words[0];
    ((func_801A3130_rot *)&req.unk0)->words[1] = ((func_801A3130_rot *)&D_800F02C8)->words[1];
    ((func_801A3130_rot *)&req.unk0)->words[2] = ((func_801A3130_rot *)&D_800F02C8)->words[2];
    ((func_801A3130_rot *)&req.unk0)->words[3] = ((func_801A3130_rot *)&D_800F02C8)->words[3];
    req.unk0.m[2][2] = D_800F02C8.m[2][2];
    req.unk20 = 0;
    req.unk24 = D_801D2540->unkC60;
    effectPoseWalk(arg3, func_801A21E4, (EffectDrawRequest *)&req);
}

s32 func_801A32AC(func_801A32AC_arg0 *arg0) {
    SVECTOR muzzle;
    SVECTOR target;
    SVECTOR offset;
    VECTOR dir;
    MATRIX facing;
    MATRIX hit;
    MATRIX m;
    func_801A32AC_req req;
    MATRIX scale;
    SVECTOR ground;
    BattleEffectPrim *prim;
    func_801A3088_arg0 *flash;
    func_801A2F48_arg0 *burst;
    func_801A2FB0_arg0 *spark;
    s32 time;
    s32 wave;
    s32 depth;
    s32 fade;
    s32 sine;
    s32 cosine;
    s32 length;
    s32 rise;
    s32 dx;
    s32 dz;
    s32 nearX;
    s32 nearZ;
    s32 i;
    u32 frame;

    func_800B3960(D_801D2518, 13, 0x800, &muzzle);
    func_800C6DEC(arg0->unk10, &target);
    dir.vx = target.vx - muzzle.vx;
    dir.vy = 0;
    dir.vz = muzzle.vz - target.vz;
    func_800B51F8(&dir, &facing);
    hit.m[0][0] = -facing.m[0][0];
    hit.m[0][1] = -facing.m[0][1];
    hit.m[0][2] = -facing.m[0][2];
    hit.m[1][0] = facing.m[1][0];
    hit.m[1][1] = facing.m[1][1];
    hit.m[1][2] = facing.m[1][2];
    hit.m[2][0] = -facing.m[2][0];
    hit.m[2][1] = -facing.m[2][1];
    hit.m[2][2] = -facing.m[2][2];
    frame = arg0->unkC;
    if (frame < 14) {
        wave = (frame << 11) / 14;
        sine = (rsin(wave) * 500) >> 12;
        cosine = (rcos(wave) * 500) >> 12;
        offset.vx = 0;
        offset.vy = sine;
        offset.vz = cosine;
        func_801A3130(&facing, &muzzle, &offset, arg0->unk1C);
        offset.vx = 0;
        offset.vy = -sine;
        offset.vz = cosine;
        func_801A3130(&facing, &muzzle, &offset, arg0->unk74);
    }
    time = arg0->unkC;
    frame = time - 9;
    if (frame < 25) {
        offset.vx = offset.vy = 0;
        offset.vz = -500;
        func_801A3130(&facing, &muzzle, &offset, arg0->unkCC);
        frame = time - 14;
        if (frame < 12) {
            wave = ONE - rcos((frame << 10) / 12);
            target.vy += (arg0->unk10->unk026 << 2) - ((wave * arg0->unk10->unk026) >> 9);
            depth = 0;
        } else if (frame < 20) {
            fade = time - 26;
            wave = fade * 4 + 0x100;
            target.vy += (arg0->unk10->unk026 << 1) - ((wave * arg0->unk10->unk026) >> 6);
            depth = fade << 9;
            wave = 0x100 - (fade << 5);
        } else {
            depth = 0;
            target.vy += arg0->unk10->unk026 << 1;
        }
        dir.vx = target.vx - muzzle.vx;
        dir.vy = muzzle.vy - target.vy;
        dir.vz = muzzle.vz - target.vz;
        func_800B51F8(&dir, &m);
        m.t[0] = offset.vx;
        m.t[1] = offset.vy;
        m.t[2] = offset.vz;
        CompMatrix(&D_800F02C8, &m, &req.unk8.unk8.unk0);
        req.unk8.unk8.unk20 = 0;
        req.unk8.unk8.unk24 = D_801D2540->unkC60;
        effectPoseWalk(arg0->unk2EC, func_801A21E4, (EffectDrawRequest *)&req.unk8.unk8);
        if (frame < 20) {
            if (target.vy >= 0) {
                rise = target.vy - muzzle.vy;
                dx = (muzzle.vx - target.vx) * muzzle.vy;
                dz = (muzzle.vz - target.vz) * muzzle.vy;
                nearX = dx / (rise - 0x200);
                nearZ = dz / (rise - 0x200);
                dx /= rise;
                dz /= rise;
                ground.vx = muzzle.vx + nearX;
                ground.vy = 0;
                ground.vz = muzzle.vz + nearZ;
                target.vy = 0;
                target.vx = muzzle.vx + dx;
                target.vz = muzzle.vz + dz;
            }
            dir.vx = target.vx - muzzle.vx;
            dir.vy = muzzle.vy - target.vy;
            dir.vz = muzzle.vz - target.vz;
            length = func_800B51F8(&dir, &m);
            length += length >> 3;
            effectFillWords((s32 *)&scale, 0, sizeof(MATRIX) / sizeof(s32));
            if (target.vy < arg0->unk10->unk092) {
                length *= 2;
            } else if (target.vy < 0) {
                if (-target.vy >= arg0->unk10->unk026 >> 1 && arg0->unk10->unk026 >= -target.vy) {
                    flash = func_800B2A84(&D_801A98C4, func_801A3088);
                    if (flash != NULL) {
                        flash->unkC = target;
                        flash->unkC.pad = 0;
                    }
                }
            } else {
                burst = func_800B2A84(&D_801A98A4, func_801A2F48);
                if (burst != NULL) {
                    ((func_801A3130_rot *)&burst->unkC)->words[0] = ((func_801A3130_rot *)&hit)->words[0];
                    ((func_801A3130_rot *)&burst->unkC)->words[1] = ((func_801A3130_rot *)&hit)->words[1];
                    ((func_801A3130_rot *)&burst->unkC)->words[2] = ((func_801A3130_rot *)&hit)->words[2];
                    ((func_801A3130_rot *)&burst->unkC)->words[3] = ((func_801A3130_rot *)&hit)->words[3];
                    burst->unkC.m[2][2] = hit.m[2][2];
                    burst->unkC.t[0] = ground.vx;
                    burst->unkC.t[1] = ground.vy;
                    burst->unkC.t[2] = ground.vz;
                    effectPoseInit(&D_801A912C, burst->unk2C, sizeof(burst->unk2C));
                }
            }
            scale.m[0][0] = scale.m[1][1] = rsin(wave >> 1) >> 3;
            scale.m[2][2] = length;
            MulMatrix(&m, &scale);
            prim = func_800B3698(sizeof(BattleEffectPrim));
            prim->dispatch = D_801A41F0;
            if (depth == 0) {
                prim->flags = 0x30;
            } else {
                prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
                prim->depth = depth;
                prim->flags = 0xF0;
            }
            CompMatrix(&D_800F02C8, &m, &m);
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            D_801D2538 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D2538);
            func_800B36B8(sizeof(BattleEffectPrim));
        }
    }
    frame = arg0->unkC - 22;
    if (frame < 24) {
        if (frame < 4) {
            for (i = 4; i != 0; i--) { // the match needs the count to go down
                spark = func_800B2A84(&D_801A98B4, func_801A2FB0);
                if (spark != NULL) {
                    spark->unkC = arg0->unk14;
                    spark->unkC.pad = 0;
                    spark->unk14.vx = (rand() & 0xFF) - 0x80;
                    spark->unk14.vy = (rand() & 0xFF) - 0x80;
                    spark->unk14.vz = (rand() & 0xFF) - 0x80;
                }
            }
        }
        hit.t[0] = arg0->unk14.vx;
        hit.t[1] = arg0->unk14.vy;
        hit.t[2] = arg0->unk14.vz;
        CompMatrix(&D_800F02C8, &hit, &req.unk0.unk0);
        req.unk0.unk20 = -0x80;
        req.unk0.unk24 = D_801D2540->unkC60;
        effectPoseWalk(arg0->unk390, func_801A21E4, (EffectDrawRequest *)&req.unk0);
    }
    if (arg0->unkC == 2) {
        func_800C4764(D_801A9658, 0, 0x80);
    }
    if (arg0->unkC == 26) {
        func_800BFE1C(D_801D2514->anims->parts);
    }
    if (arg0->unkC >= 46) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A3A6C(func_801A3A6C_arg0 *arg0) {
    EffectAnim *anims;
    BattleEffectSlot *slot;
    func_801A32AC_arg0 *task;
    s32 running;
    s32 flashes;
    s32 sparks;
    s32 beams;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D2538 = D_801D2540->unkDE8[0];
    } else {
        arg0->unk10 = 1;
        D_801D2538 = D_801D2540->unkDE8[1];
    }
    D_801D2518->flags |= BATTLE_SLOT_FLAG_UNK08;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A98D4, D_801D2540->unk720, sizeof(D_801D2540->unk720[0]), 1);
            func_800B2A00(&D_801A98C4, D_801D2540->unk5E0, sizeof(D_801D2540->unk5E0[0]), 16);
            func_800B2A00(&D_801A98B4, D_801D2540->unk420, sizeof(D_801D2540->unk420[0]), 16);
            func_800B2A00(&D_801A98A4, D_801D2540->unk0, sizeof(D_801D2540->unk0[0]), 8);
        }
        anims = D_801D2514->anims;
        if (arg0->unkE <= anims->unk011) {
            slot = &D_800EF2D0[anims[arg0->unkE].parts->half[0].unk0];
            for (i = 0, task = D_801D2540->unk720; i < 1; i++, task++) {
                if ((task->node.unk0 & FUNC_800B2A38_FLAG_1) && task->unk10 == slot) {
                    arg0->unkC = 0;
                    goto run;
                }
            }
            task = func_800B2A84(&D_801A98D4, func_801A32AC);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A32AC_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unkE = arg0->unkE;
                task->unk10 = slot;
                func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk14);
                arg0->unkE++;
                effectPoseInit(&D_801A58B8, task->unk1C, sizeof(task->unk1C));
                effectPoseInit(&D_801A58B8, task->unk74, sizeof(task->unk74));
                effectPoseInit(&D_801A724C, task->unkCC, sizeof(task->unkCC));
                effectPoseInit(&D_801A85CC, task->unk2EC, sizeof(task->unk2EC));
                effectPoseInit(&D_801A5FE0, task->unk390, sizeof(task->unk390));
            }
        }
    }
run:
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A98D4);
        flashes = func_800B2B68(&D_801A98C4);
        sparks = func_800B2B68(&D_801A98B4);
        beams = func_800B2B68(&D_801A98A4);
        if (arg0->unkF != 0 && running == 0 && flashes == 0 && sparks == 0 && beams == 0) {
            D_801D2518->flags = (D_801D2518->flags & ~BATTLE_SLOT_FLAG_UNK08) | (D_801D253C & BATTLE_SLOT_FLAG_UNK08);
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3DB0(EffectAnimSet *arg0) {
    func_801A3A6C_arg0 *task;

    func_800BB084(&D_801A98F4);
    D_801D2540 = &D_801A98F4;
    D_801D2514 = arg0;
    D_801D2518 = &D_800EF2D0[arg0->slot];
    D_801D253C = D_801D2518->flags;
    D_801D2518->flags |= BATTLE_SLOT_FLAG_UNK08;
    func_800B2A00(&D_801A98E4, &D_801D2524, sizeof(D_801D2524), 1);
    task = func_800B2A84(&D_801A98E4, func_801A3A6C);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A977C);
    return &D_801A98E4;
}
