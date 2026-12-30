#include "common.h"
#include "effect/effect_063_38D8.h"
#include "effect/effect_063_2990.h"
#include "effect/lib/fill.h"
#include "effect/lib/func_801A2ABC.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "battle/bc_object10.h"
#include "battle/bc_object14.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_801A46EC_arg0;

POLY_F4 *func_801A3E48(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ func_801A2ABC_arg0 unk50;
} func_801A3A5C_work; /* 0xBC */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s8 unk18;
    /** 0x19 */ s8 unk19;
    /** 0x1A */ s8 unk1A;
    /** 0x1B */ s8 unk1B;
} func_801A3D14_arg0; /* 0x1C */

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x10 - 0xE];
    /** 0x010 */ SVECTOR unk10;
    /** 0x018 */ s32 unk18[58];
    /** 0x100 */ s32 unk100[58];
    /** 0x1E8 */ s32 unk1E8[424];
    /** 0x888 */ s32 unk888[352];
} func_801A3FD4_arg0; /* 0xE08 */

typedef struct {
    /** 0x00000 */ func_801A3D14_arg0 unk0[30];
    /** 0x00348 */ func_801A3FD4_arg0 unk348;
    /** 0x01150 */ u8 unk1150[2][0x10000];
    /** 0x21150 */ SVECTOR unk21150[1];
} D_801AD5F0_Struct;

extern char D_801A4998[];
extern BattleSpriteAnim D_801A4BB8;
extern s32 D_801A4CFC[];
extern EffectPoseModel D_801A6B54;
extern EffectPoseModel D_801A827C;
extern EffectPoseModel D_801A8A48;
extern u8 D_801AD3F4[];
extern func_800B2A84_List D_801AD57C;
extern func_800B2A84_List D_801AD58C;
extern SVECTOR D_801AD5C8;
extern SVECTOR D_801AD5D0;
extern char D_801AD5D8[];
extern EffectAnimSet *D_801AD570;
extern BattleEffectSlot *D_801AD574;
extern BattleEffectSlot *D_801AD578;
extern func_800B2A84_List D_801AD59C;
extern func_801A46EC_arg0 D_801AD5AC;
extern D_801AD5F0_Struct *D_801AD5EC;
extern u8 D_801AD5F0[];
extern u8 D_801A49A0[];

s32 func_801A46EC(func_801A46EC_arg0 *arg0);

static void func_801A39CC(s32 arg0, s32 arg1, s32 arg2, SVECTOR *arg3);

static void func_801A3A5C(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

static s32 func_801A3D14(func_801A3D14_arg0 *arg0);

static s32 func_801A3FD4(func_801A3FD4_arg0 *arg0);

void func_801A38D8(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801AD574->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801AD574->unk060);
    CompMatrix(&D_801AD574->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

static void func_801A39CC(s32 arg0, s32 arg1, s32 arg2, SVECTOR *arg3) {
    arg3->vy = -ratan2(arg0, arg2);
    arg3->vx = ratan2(arg1, SquareRoot0(arg0 * arg0 + arg2 * arg2)) & 0xFFF;
    arg3->vz = 0;
}

static void func_801A3A5C(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    SVECTOR angles;
    func_801A3A5C_work *work;
    s32 x;
    s32 y;
    s32 z;
    s32 length;

    x = arg1->vx - arg0->vx;
    y = arg1->vy - arg0->vy;
    z = arg1->vz - arg0->vz;
    func_801A39CC(x, y, z, &angles);
    length = (SquareRoot0(x * x + y * y + z * z) * arg5) >> 12;
    work = func_800B3698(sizeof(func_801A3A5C_work));
    work->unk0.vx = work->unk0.vy = ONE;
    work->unk0.vz = length;
    effectMatrixSetRotX(arg3 - angles.vx, &work->unk10);
    ScaleMatrix(&work->unk10, &work->unk0);
    effectMatrixSetRotY((s16)(arg4 + 0x800) - angles.vy, &work->unk30);
    MulMatrix(&work->unk30, &work->unk10);
    work->unk30.t[0] = arg0->vx;
    work->unk30.t[1] = arg0->vy;
    work->unk30.t[2] = arg0->vz;
    CompMatrix(&D_800F02C8, &work->unk30, &work->unk30);
    SetRotMatrix(&work->unk30);
    SetTransMatrix(&work->unk30);
    work->unk50.unk0 = D_801A4CFC;
    work->unk50.unk1C = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    work->unk50.unk24.x = work->unk50.unk24.y = 0;
    work->unk50.unk24.w = work->unk50.unk24.h = 0x100;
    work->unk50.unk2C.x = 0;
    work->unk50.unk2C.y = 0x80;
    work->unk50.unk2C.h = 0x80;
    work->unk50.unk2C.w = 0x100;
    work->unk50.unk20 = 0;
    work->unk50.unk22 = arg2 & 0x7F;
    if (arg6 != 0) {
        *(u32 *)&work->unk50.unk8 = 0;
        work->unk50.unkC = arg6;
        work->unk50.unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    work->unk50.unk18 = -0x80;
    D_801AD5BC = func_801A4FD4(&work->unk50, D_800FA5E8->ot, 2, D_801AD5BC);
    func_800B36B8(sizeof(func_801A3A5C_work));
}

static void func_801A3C8C(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

static s32 func_801A3D14(func_801A3D14_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head;

    func_800C96E4((SVECTOR *)&arg0->unkC, 0x1000, -0x400);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A4BB8;
    head = D_801AD5BC;
    prim->frame = arg0->unk1B;
    prim->flags = 0;
    D_801AD5BC = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (++arg0->unk1B >= 12) {
        return 2;
    }
    arg0->unkC += arg0->unk12;
    arg0->unkE += arg0->unk14;
    arg0->unk10 += arg0->unk16;
    arg0->unk12 += arg0->unk18;
    arg0->unk14 += arg0->unk19;
    arg0->unk16 += arg0->unk1A;
    return 0;
}

POLY_F4 *func_801A3E48(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

void func_801A3F04(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 end;
    s32 last;

    if (arg0 < arg4) {
        D_801AD5BC = func_801A3E48(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, D_801AD5BC);
    } else {
        end = arg5 + arg4;
        if (arg0 < end) {
            D_801AD5BC = func_801A3E48(arg1, arg2, arg3, ONE, D_801AD5BC);
        } else {
            last = end - 1;
            D_801AD5BC = func_801A3E48(arg1, arg2, arg3, ONE - ((arg0 - last) << 12) / arg6, D_801AD5BC);
        }
    }
}

static s32 func_801A3FD4(func_801A3FD4_arg0 *arg0) {
    func_801A2B24_arg2 req;
    SVECTOR from;
    SVECTOR to;
    SVECTOR middle;
    VECTOR dir;
    func_801A3D14_arg0 *node;
    u32 frame;
    u32 step;
    s32 level;
    s32 angle;
    s32 depth;
    s32 twist;
    s32 turn;
    s32 ease;
    s32 length;
    s32 spin;
    s32 speed;
    s32 dist;
    s32 i;

    frame = arg0->unkC - 16;
    if (frame < 4) {
        level = frame * 575;
    } else if (arg0->unkC >= 52) {
        level = (64 - arg0->unkC) * 2300 / 12;
    } else if (arg0->unkC < 16) {
        level = 0;
    } else {
        level = 2300;
    }
    func_800C6DB4(level, 0);
    func_801A38D8(&D_801AD5C8, &from);
    func_801A38D8(&D_801AD5D0, &to);
    middle.vx = (from.vx + to.vx) / 2;
    middle.vy = (from.vy + to.vy) / 2;
    middle.vz = (from.vz + to.vz) / 2;
    frame = arg0->unkC;
    if (frame < 45) {
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = middle.vx;
        req.unk0.t[1] = middle.vy;
        req.unk0.t[2] = middle.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = -0x80;
        req.unk20 = D_801AD5D8;
        req.unk30 = D_801AD5EC->unk21150;
        effectPoseWalk(arg0->unk1E8, func_801A2B24, (EffectDrawRequest *)&req);
    }
    frame = arg0->unkC;
    if (frame < 48) {
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = from.vx;
        req.unk0.t[1] = from.vy;
        req.unk0.t[2] = from.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = -0x80;
        req.unk20 = D_801AD5D8;
        req.unk30 = D_801AD5EC->unk21150;
        effectPoseWalk(arg0->unk18, func_801A2B24, (EffectDrawRequest *)&req);
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = to.vx;
        req.unk0.t[1] = to.vy;
        req.unk0.t[2] = to.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        effectPoseWalk(arg0->unk100, func_801A2B24, (EffectDrawRequest *)&req);
    }
    frame = arg0->unkC - 16;
    if (frame < 20) {
        angle = (frame << 12) / 20;
        if (frame < 8) {
            depth = ONE - (frame << 9);
        } else {
            depth = 0;
        }
        rcos(angle >> 2);
        ease = ONE - rcos(angle >> 2);
        twist = (rsin(angle) * (ONE - ease)) >> 17;
        turn = (rsin(angle) * (ONE - ease)) >> 15;
        length = angle + rsin((u32)angle / 2) * 4;
        func_801A3A5C(&from, &arg0->unk10, frame << 5, -twist, turn, length, depth);
        func_801A3A5C(&to, &arg0->unk10, frame << 5, twist, -turn, length, depth);
    }
    frame = arg0->unkC - 36;
    if (frame < 28) {
        step = arg0->unkC - 37;
        if (step < 4) {
            func_801A3F04(step, 255, 255, 255, 0, 1, 3);
        }
        if (frame < 8) {
            func_801A3A5C(&from, &arg0->unk10, frame << 5, 0, 0, ONE, frame << 9);
            func_801A3A5C(&to, &arg0->unk10, frame << 5, 0, 0, ONE, frame << 9);
        }
        if (frame < 3) {
            for (i = 10; i != 0; i--) { // the match needs the loop to count down
                node = func_800B2A84(&D_801AD58C, func_801A3D14);
                if (node == NULL) {
                    break;
                }
                node->unkC = arg0->unk10.vx;
                node->unkE = arg0->unk10.vy;
                node->unk10 = arg0->unk10.vz;
                spin = (rand() & 0x3FF) - 0x200;
                func_801A3C8C(spin, rand(), (SVECTOR *)&node->unk12);
                speed = (rand() & 0xFF) + 0x100;
                node->unk12 = node->unk12 * speed / ONE;
                node->unk14 = node->unk14 * speed / ONE;
                node->unk16 = node->unk16 * speed / ONE;
                node->unk1B = 0;
                node->unk18 = -node->unk12 / 12;
                node->unk19 = -node->unk14 / 12;
                node->unk1A = -node->unk16 / 12;
            }
        }
        dir.vx = middle.vx - D_801AD578->pos.vx;
        dir.vz = D_801AD578->pos.vz - middle.vz;
        dir.vy = 0;
        dist = func_800B51F8(&dir, &req.unk0);
        req.unk0.t[0] = arg0->unk10.vx + dir.vx * 500 / dist;
        req.unk0.t[1] = arg0->unk10.vy;
        req.unk0.t[2] = arg0->unk10.vz - dir.vz * 500 / dist;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = -0x80;
        req.unk20 = D_801A4998;
        req.unk26 = frame << 5;
        req.unk30 = D_801AD5EC->unk21150;
        effectPoseWalk(arg0->unk888, func_801A2B24, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801AD3F4, 0, 128);
    }
    if (arg0->unkC == 54) {
        func_800BFE1C(D_801AD570->anims->parts);
    }
    if (arg0->unkC >= 64) {
        func_800C6DB4(0, 0);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A46EC(func_801A46EC_arg0 *arg0) {
    func_801A3FD4_arg0 *task;
    s32 running;

    if (arg0->unkF != 0) {
        D_801AD5BC = D_801AD5EC->unk1150[0];
        arg0->unkF = 0;
    } else {
        D_801AD5BC = D_801AD5EC->unk1150[1];
        arg0->unkF = 1;
    }
    if (arg0->unkC == 1) {
        if (arg0->unkE != 0) {
            goto run;
        }
        arg0->unkE = 1;
        func_800B2A00(&D_801AD57C, &D_801AD5EC->unk348, sizeof(D_801AD5EC->unk348), 1);
        func_800B2A00(&D_801AD58C, D_801AD5EC->unk0, sizeof(D_801AD5EC->unk0[0]), 30);
        task = func_800B2A84(&D_801AD57C, func_801A3FD4);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3FD4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        effectPoseInit(&D_801A827C, task->unk18, sizeof(task->unk18));
        effectPoseInit(&D_801A827C, task->unk100, sizeof(task->unk100));
        effectPoseInit(&D_801A6B54, task->unk1E8, sizeof(task->unk1E8));
        effectPoseInit(&D_801A8A48, task->unk888, sizeof(task->unk888));
        func_800C6DEC(D_801AD578, &task->unk10);
    }
    if (arg0->unkE != 0) {
run:
        running = func_800B2B68(&D_801AD57C);
        func_800B2B68(&D_801AD58C);
    }
    if (arg0->unkE != 0 && running == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A489C(EffectAnimSet *arg0) {
    func_801A46EC_arg0 *task;

    func_800BB084(&D_801AD5F0);
    D_801AD5EC = (D_801AD5F0_Struct *)&D_801AD5F0;
    D_801AD570 = arg0;
    D_801AD574 = &D_800EF2D0[arg0->slot];
    D_801AD578 = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    func_800B2A00(&D_801AD59C, &D_801AD5AC, sizeof(D_801AD5AC), 1);
    task = func_800B2A84(&D_801AD59C, func_801A46EC);
    effectFillWords((s32 *)&task->unkC, 0, 1);
    func_800C3BE0(D_801A49A0);
    return &D_801AD59C;
}
