/**
 * @file effect_277_3008.c
 * @brief Funguar Laser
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
#include "effect/gte_func_801A459C.h"
#include "effect/lib/fill.h"
#include "effect/effect_277_3008.h"
#include "effect/effect_277_20E0.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A3360_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3240_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3D00_arg0;

// The point func_801A3008 finds: a vertex of one part of a mesh, and the joint it moves with.
typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ MATRIX *unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A3008_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ MATRIX unkC;
    /** 0x2C */ s32 unk2C[31];
} func_801A31D8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ s32 unk1C[236];
    /** 0x3CC */ s32 unk3CC[58];
    /** 0x4B4 */ s32 unk4B4[108];
} func_801A3584_arg0;

// A matrix whose rotation is copied as words, the last one a halfword.
typedef struct {
    /** 0x00 */ s32 words[4];
    /** 0x10 */ s16 unk10;
} func_801A3408_rot;

typedef struct {
    /** 0x0000 */ func_801A31D8_arg0 unk0[8];
    /** 0x0540 */ func_801A3240_arg0 unk540[16];
    /** 0x0780 */ func_801A3360_arg0 unk780[16];
    /** 0x08C0 */ func_801A3584_arg0 unk8C0[1];
    /** 0x0F24 */ SVECTOR unkF24[49];
    /** 0x10AC */ u8 unk10AC[2][0x10000];
} D_801ABA9C_Struct;

extern BattleSpriteAnim D_801A40A8;
extern BattleSpriteAnim D_801A42B8;
extern s32 D_801A4464[];
extern EffectPoseModel D_801A5B2C;
extern EffectPoseModel D_801A6D98;
extern EffectPoseModel D_801A9954;
extern EffectPoseModel D_801AABB4;
extern u8 D_801AB74C[];
extern u8 D_801AB91C[];
extern func_800B2A84_List D_801ABA4C;
extern func_800B2A84_List D_801ABA5C;
extern func_800B2A84_List D_801ABA6C;
extern func_800B2A84_List D_801ABA7C;
extern func_800B2A84_List D_801ABA8C;
extern D_801ABA9C_Struct D_801ABA9C;
extern EffectAnimSet *D_801D46BC;
extern BattleEffectSlot *D_801D46C0;
extern func_801A3D00_arg0 D_801D46CC;
extern D_801ABA9C_Struct *D_801D46E4;

void func_801A3008(func_801A3008_arg0 *arg0, struct EffectAttachment *arg1);
void func_801A30E4(BattleEffectSlot *arg0, s16 arg1, s16 arg2, SVECTOR *arg3);
s32 func_801A31D8(func_801A31D8_arg0 *arg0);
s32 func_801A3240(func_801A3240_arg0 *arg0);
s32 func_801A3360(func_801A3360_arg0 *arg0);
void func_801A3408(MATRIX *arg0, SVECTOR *arg1, SVECTOR *arg2, s32 *arg3);
s32 func_801A3584(func_801A3584_arg0 *arg0);
s32 func_801A3D00(func_801A3D00_arg0 *arg0);

void func_801A3008(func_801A3008_arg0 *arg0, struct EffectAttachment *arg1) {
    EffectMesh *mesh = arg1->mesh;
    EffectJoint *joints = mesh->skeleton->joints;
    u32 *offset = mesh->parts;
    s32 groupCount;
    s32 vertexCount;

    // the match needs offset moved in its own statement, indexing mesh->parts gives other loads
    offset += arg0->unkC + 1;
    arg0->unk4 = (s16 *)((u8 *)mesh->parts + *offset);
    groupCount = *arg0->unk4++;
    // the match needs the loop to count down and to end on -1
    while (--groupCount != -1) {
        arg0->unk8 = &joints[*arg0->unk4++].mtx;
        vertexCount = *arg0->unk4++;
        // a vertex is three s16
        if (arg0->unkE < vertexCount) {
            arg0->unk4 += arg0->unkE * 3;
            return;
        }
        arg0->unkE -= vertexCount;
        arg0->unk4 += vertexCount * 3;
    }
}

void func_801A30E4(BattleEffectSlot *arg0, s16 arg1, s16 arg2, SVECTOR *arg3) {
    struct EffectAttachment *attachment;
    func_801A3008_arg0 *work = func_800B3698(sizeof(func_801A3008_arg0));

    attachment = &arg0->unk060;
    work->unkC = arg1;
    work->unkE = arg2;
    func_800BD1B4(attachment, &arg0->mtx);
    func_801A3008(work, attachment);
    SetRotMatrix(work->unk8);
    SetTransMatrix(work->unk8);
    gte_func_801A459C(work->unk4);
    gte_rt();
    gte_stsv(arg3);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A3008_arg0));
}

s32 func_801A31D8(func_801A31D8_arg0 *arg0) {
    func_801A2274_arg2 req;

    CompMatrix(&D_800F02C8, &arg0->unkC, &req.unk0);
    req.unk20 = 0;
    req.unk24 = D_801D46E4->unkF24;
    return effectPoseWalk(arg0->unk2C, func_801A2274, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

s32 func_801A3240(func_801A3240_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 3072, -768);
    head = &D_801D46E0;
    prim->anim = &D_801A42B8;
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

s32 func_801A3360(func_801A3360_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 2800, -1024);
    head = &D_801D46E0;
    prim->anim = &D_801A40A8;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

void func_801A3408(MATRIX *arg0, SVECTOR *arg1, SVECTOR *arg2, s32 *arg3) {
    func_801A2274_arg2 req;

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
    ((func_801A3408_rot *)&req.unk0)->words[0] = ((func_801A3408_rot *)&D_800F02C8)->words[0];
    ((func_801A3408_rot *)&req.unk0)->words[1] = ((func_801A3408_rot *)&D_800F02C8)->words[1];
    ((func_801A3408_rot *)&req.unk0)->words[2] = ((func_801A3408_rot *)&D_800F02C8)->words[2];
    ((func_801A3408_rot *)&req.unk0)->words[3] = ((func_801A3408_rot *)&D_800F02C8)->words[3];
    req.unk0.m[2][2] = D_800F02C8.m[2][2];
    req.unk20 = 0;
    req.unk24 = D_801D46E4->unkF24;
    effectPoseWalk(arg3, func_801A2274, (EffectDrawRequest *)&req);
}

s32 func_801A3584(func_801A3584_arg0 *arg0) {
    SVECTOR muzzle;
    SVECTOR target;
    SVECTOR offset;
    VECTOR dir;
    MATRIX facing;
    MATRIX hit;
    MATRIX m;
    SVECTOR unused; // the original reserves this stack space
    MATRIX base;
    func_801A2274_arg2 req;
    MATRIX scale;
    BattleEffectPrim *prim;
    func_801A3360_arg0 *flash;
    func_801A31D8_arg0 *burst;
    func_801A3240_arg0 *spark;
    s32 time;
    s32 wave;
    s32 depth;
    s32 fade;
    s32 length;
    s32 rise;
    s32 dx;
    s32 dz;
    s32 i;
    u32 frame;

    func_801A30E4(D_801D46C0, 0, 123, &muzzle);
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
    if (arg0->unkC == 0) {
        func_800C4764(D_801AB91C, 0, 0x80);
    }
    time = arg0->unkC;
    frame = time - 5;
    if (frame < 40) {
        offset.vx = offset.vy = offset.vz = 0;
        dir.vy = 0;
        func_800B51F8(&dir, &base);
        func_801A3408(&base, &muzzle, &offset, arg0->unk1C);
        frame = time - 15;
        if (frame < 20) {
            wave = ONE - rcos((frame << 10) / 20);
            target.vy += (arg0->unk10->unk026 << 1) - ((wave * arg0->unk10->unk026) >> 10);
            depth = 0;
        } else if (frame < 40) {
            fade = time - 35;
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
        CompMatrix(&D_800F02C8, &m, &req.unk0);
        req.unk20 = 0;
        req.unk24 = D_801D46E4->unkF24;
        effectPoseWalk(arg0->unk3CC, func_801A2274, (EffectDrawRequest *)&req);
        if (frame < 40) {
            if (target.vy >= 0) {
                rise = target.vy - muzzle.vy;
                dx = (muzzle.vx - target.vx) * muzzle.vy / rise;
                dz = (muzzle.vz - target.vz) * muzzle.vy / rise;
                target.vy = 0;
                target.vx = muzzle.vx + dx;
                target.vz = muzzle.vz + dz;
            }
            dir.vx = target.vx - muzzle.vx;
            dir.vy = muzzle.vy - target.vy;
            dir.vz = muzzle.vz - target.vz;
            length = func_800B51F8(&dir, &m);
            effectFillWords((s32 *)&scale, 0, sizeof(MATRIX) / sizeof(s32));
            if (target.vy < arg0->unk10->unk092) {
                length *= 2;
            } else if (target.vy < 0) {
                if (target.vy >= arg0->unk10->unk092 - (arg0->unk10->unk092 >> 3) && !(arg0->unkC & 1)) {
                    flash = func_800B2A84(&D_801ABA6C, func_801A3360);
                    if (flash != NULL) {
                        flash->unkC = target;
                        flash->unkC.pad = 0;
                    }
                }
            } else {
                burst = func_800B2A84(&D_801ABA4C, func_801A31D8);
                if (burst != NULL) {
                    ((func_801A3408_rot *)&burst->unkC)->words[0] = ((func_801A3408_rot *)&hit)->words[0];
                    ((func_801A3408_rot *)&burst->unkC)->words[1] = ((func_801A3408_rot *)&hit)->words[1];
                    ((func_801A3408_rot *)&burst->unkC)->words[2] = ((func_801A3408_rot *)&hit)->words[2];
                    ((func_801A3408_rot *)&burst->unkC)->words[3] = ((func_801A3408_rot *)&hit)->words[3];
                    burst->unkC.m[2][2] = hit.m[2][2];
                    burst->unkC.t[0] = target.vx;
                    burst->unkC.t[1] = target.vy;
                    burst->unkC.t[2] = target.vz;
                    effectPoseInit(&D_801AABB4, burst->unk2C, sizeof(burst->unk2C));
                }
            }
            scale.m[0][0] = scale.m[1][1] = rsin(wave >> 1) >> 3;
            scale.m[2][2] = length;
            MulMatrix(&m, &scale);
            prim = func_800B3698(sizeof(BattleEffectPrim));
            prim->dispatch = D_801A4464;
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
            D_801D46E0 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D46E0);
            func_800B36B8(sizeof(BattleEffectPrim));
        }
    }
    frame = arg0->unkC - 33;
    if (frame < 24) {
        hit.t[0] = arg0->unk14.vx;
        hit.t[1] = arg0->unk10->unk092 / 2;
        hit.t[2] = arg0->unk14.vz;
        CompMatrix(&D_800F02C8, &hit, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = D_801D46E4->unkF24;
        effectPoseWalk(arg0->unk4B4, func_801A2274, (EffectDrawRequest *)&req);
    }
    frame = arg0->unkC - 36;
    if (frame < 2) {
        for (i = 8; i != 0; i--) { // the match needs the count to go down
            spark = func_800B2A84(&D_801ABA5C, func_801A3240);
            if (spark != NULL) {
                spark->unkC = arg0->unk14;
                spark->unkC.pad = 0;
                spark->unk14.vx = (rand() & 0x1FF) - 0x100;
                spark->unk14.vy = (rand() & 0x1FF) - 0x100;
                spark->unk14.vz = (rand() & 0x1FF) - 0x100;
                spark->unk1C.vx = -spark->unk14.vx / 12;
                spark->unk1C.vy = -spark->unk14.vy / 12;
                spark->unk1C.vz = -spark->unk14.vz / 12;
            }
        }
    }
    if (arg0->unkC == 43) {
        func_800BFE1C(D_801D46BC->anims->parts);
    }
    if (arg0->unkC >= 50) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A3D00(func_801A3D00_arg0 *arg0) {
    EffectAnim *anims;
    BattleEffectSlot *slot;
    func_801A3584_arg0 *task;
    s32 running;
    s32 flashes;
    s32 sparks;
    s32 beams;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D46E0 = D_801D46E4->unk10AC[0];
    } else {
        arg0->unk10 = 1;
        D_801D46E0 = D_801D46E4->unk10AC[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801ABA7C, D_801D46E4->unk8C0, sizeof(D_801D46E4->unk8C0[0]), 1);
            func_800B2A00(&D_801ABA6C, D_801D46E4->unk780, sizeof(D_801D46E4->unk780[0]), 16);
            func_800B2A00(&D_801ABA5C, D_801D46E4->unk540, sizeof(D_801D46E4->unk540[0]), 16);
            func_800B2A00(&D_801ABA4C, D_801D46E4->unk0, sizeof(D_801D46E4->unk0[0]), 8);
        }
        anims = D_801D46BC->anims;
        if (arg0->unkE <= anims->unk011) {
            slot = &D_800EF2D0[anims[arg0->unkE].parts->half[0].unk0];
            for (i = 0, task = D_801D46E4->unk8C0; i < 1; i++, task++) {
                if ((task->node.unk0 & FUNC_800B2A38_FLAG_1) && task->unk10 == slot) {
                    arg0->unkC = 0;
                    goto run;
                }
            }
            task = func_800B2A84(&D_801ABA7C, func_801A3584);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3584_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unkE = arg0->unkE;
                task->unk10 = slot;
                func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk14);
                arg0->unkE++;
                effectPoseInit(&D_801A6D98, task->unk1C, sizeof(task->unk1C));
                effectPoseInit(&D_801A9954, task->unk3CC, sizeof(task->unk3CC));
                effectPoseInit(&D_801A5B2C, task->unk4B4, sizeof(task->unk4B4));
            }
        }
    }
run:
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801ABA7C);
        flashes = func_800B2B68(&D_801ABA6C);
        sparks = func_800B2B68(&D_801ABA5C);
        beams = func_800B2B68(&D_801ABA4C);
        if (arg0->unkF != 0 && running == 0 && flashes == 0 && sparks == 0 && beams == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3FD8(EffectAnimSet *arg0) {
    func_801A3D00_arg0 *task;

    func_800BB084(&D_801ABA9C);
    D_801D46E4 = &D_801ABA9C;
    D_801D46BC = arg0;
    D_801D46C0 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801ABA8C, &D_801D46CC, sizeof(D_801D46CC), 1);
    task = func_800B2A84(&D_801ABA8C, func_801A3D00);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AB74C);
    return &D_801ABA8C;
}
