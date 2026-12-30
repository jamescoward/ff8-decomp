/**
 * @file effect_320_6408.c
 * @brief Dark Flare
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/effect_320_542C.h"
#include "effect/effect_320_6408.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A6698_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[2];
    /** 0x010 */ MATRIX unk10;
    /** 0x030 */ SVECTOR unk30;
    /** 0x038 */ SVECTOR unk38;
    /** 0x040 */ s32 unk40[0x1F0 / 4];
    /** 0x230 */ s32 unk230[0x110 / 4];
    /** 0x340 */ s32 unk340[0x414 / 4];
} func_801A678C_arg0; /* 0x754 */

#define D_801B13BC_UNK0_COUNT 1
#define D_801B13BC_UNK754_COUNT 64

typedef struct {
    /** 0x0000 */ func_801A678C_arg0 unk0[D_801B13BC_UNK0_COUNT];
    /** 0x0754 */ func_801A6698_arg0 unk754[D_801B13BC_UNK754_COUNT];
    /** 0x0F54 */ SVECTOR unkF54[120];
    /** 0x1314 */ u8 unk1314[2][0x10000];
} D_801B13BC_data;

extern D_801B13BC_data D_801B13BC;

extern D_801B13BC_data *D_801B13B8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A6E24_arg0;

extern func_801A6E24_arg0 D_801B1394;

extern func_800B2A84_List D_801B1384;

extern BattleEffectSlot *D_801B1360;

extern EffectAnimSet *D_801B135C;

extern u8 D_801A7358[];

extern BattleSpriteAnim D_801A752C;

extern u8 D_801A7174[];

extern u8 D_801A717C[];

extern u8 D_801A7184[];

extern u8 D_801A7188[];

extern u8 D_801A718C[];

extern u8 D_801A7198[];

extern u8 D_801A71A4[];

extern EffectPoseModel D_801A76D8;

extern EffectPoseModel D_801A9350;

extern EffectPoseModel D_801A9C88;

extern func_800B2A84_List D_801B1364;

extern func_800B2A84_List D_801B1374;

extern SVECTOR D_801B13A8;

extern SVECTOR D_801B13B0;

void func_801A6498(s32 arg0);

s32 func_801A6E24(func_801A6E24_arg0 *arg0);

static s32 func_801A6698(func_801A6698_arg0 *arg0);

void func_801A6408(s32 arg0) {
    POLY_F4 *prim = D_801B1358;

    D_801B1358 = prim + 1;
    prim->x1 = prim->x3 = 320;
    prim->x2 = prim->x0 = 0;
    prim->y0 = prim->y1 = 0;
    prim->y2 = prim->y3 = 216;
    *(u32 *)&prim->r0 = arg0; // the match needs one store for the colour and code bytes
    setPolyF4(prim);
    setSemiTrans(prim, 1);
    addPrim(&D_800FA5E8->frontOT[3], prim);
}

#ifdef NON_MATCHING
void func_801A6498(s32 arg0) {
    DR_TPAGE *tpage;
    POLY_F4 *prim;

    tpage = D_801B1358;
    D_801B1358 = tpage + 1;
    setDrawTPage(tpage, 0, 1, getTPage(1, 1, 0, 0));
    addPrim(&D_800FA5E8->frontOT[3], tpage);
    prim = D_801B1358;
    D_801B1358 = prim + 1;
    *(u32 *)&prim->r0 = arg0;
    setPolyF4(prim);
    setSemiTrans(prim, 1);
    prim->x1 = prim->x3 = 320;
    prim->x2 = prim->x0 = 0;
    prim->y0 = prim->y1 = 0;
    prim->y2 = prim->y3 = 216;
    addPrim(&D_800FA5E8->frontOT[3], prim);
    tpage = D_801B1358;
    D_801B1358 = tpage + 1;
    setDrawTPage(tpage, 0, 1, getTPage(1, 2, 0, 0));
    addPrim(&D_800FA5E8->frontOT[3], tpage);
}
#else
INCLUDE_ASM("asm/ovl/effect_320/nonmatchings/effect_320_6408", func_801A6498);
#endif

void func_801A65C4(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801B1360->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801B1360->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

static s32 func_801A6698(func_801A6698_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -0x100);
    head = &D_801B1358;
    prim->anim = &D_801A752C;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    if (arg0->unkC >= 16) {
        return 2;
    }
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unk18.vy -= 2;
    return 0;
}

static s32 func_801A678C(func_801A678C_arg0 *arg0) {
    func_801A55C0_arg2 req;
    VECTOR dir;
    SVECTOR pos;
    SVECTOR to;
    func_801A6698_arg0 *task;
    func_801A6698_arg0 *puff;
    u32 time;
    s32 step;
    s32 weight;
    s32 angle;
    s32 i;
    s32 j;

    time = arg0->unkC;
    if (time < 36) {
        func_801A65C4(&D_801B13A8, &arg0->unk30);
        dir.vx = arg0->unk38.vx - arg0->unk30.vx;
        dir.vy = arg0->unk30.vy - arg0->unk38.vy;
        dir.vz = arg0->unk30.vz - arg0->unk38.vz;
        func_800B51F8(&dir, &arg0->unk10);
        arg0->unk10.t[0] = arg0->unk30.vx;
        arg0->unk10.t[1] = arg0->unk30.vy;
        arg0->unk10.t[2] = arg0->unk30.vz;
        CompMatrix(&D_800F02C8, &arg0->unk10, &req.unk0);
        req.unk20 = D_801A7174;
        req.unk24 = D_801A717C;
        req.unk28 = -0x10;
        req.unk2C = D_801B13B8->unkF54;
        effectPoseWalk(arg0->unk40, func_801A55C0, (EffectDrawRequest *)&req);
        if (time >= 15) {
            pos.vy = D_801B13B0.vy;
            pos.pad = D_801B13B0.pad;
            for (i = 0; i < 2; i++) {
                task = func_800B2A84(&D_801B1364, func_801A6698);
                if (task == NULL) {
                    break;
                }
                pos.vx = (rand() & 0x1F) + 31;
                if (i == 0) {
                    D_801B13B0.vx = 100;
                    pos.vx += 100;
                } else {
                    D_801B13B0.vx = -100;
                    pos.vx = -100 - pos.vx;
                }
                func_801A65C4(&D_801B13B0, &task->unk10);
                if (time >= 21) {
                    task->unkC = time - 20;
                } else {
                    task->unkC = 0;
                }
                task->unk10.pad = (rand() & 0x3FF) + 0x400;
                pos.vz = D_801B13B0.vz + (rand() & 0xF) + 16;
                func_801A65C4(&pos, &to);
                task->unk18.vx = to.vx - task->unk10.vx;
                task->unk18.vy = to.vy - task->unk10.vy;
                task->unk18.vz = to.vz - task->unk10.vz;
            }
        }
    }
    time = arg0->unkC - 36;
    if (time < 11) {
        step = (time << 12) / 10;
        if (time == 0) {
            func_801A6408(0x808080);
        }
        LoadAverageShort12(&arg0->unk38, &arg0->unk30, step, ONE - step, &pos);
        arg0->unk10.t[0] = pos.vx;
        arg0->unk10.t[1] = pos.vy;
        arg0->unk10.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &arg0->unk10, &req.unk0);
        req.unk20 = D_801A7174;
        req.unk24 = D_801A717C;
        req.unk28 = -0x10;
        req.unk2C = D_801B13B8->unkF54;
        effectPoseWalk(arg0->unk40, func_801A55C0, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 36;
    if (time < 16) {
        arg0->unk10.t[0] = arg0->unk30.vx;
        arg0->unk10.t[1] = arg0->unk30.vy;
        arg0->unk10.t[2] = arg0->unk30.vz;
        CompMatrix(&D_800F02C8, &arg0->unk10, &req.unk0);
        req.unk20 = D_801A7184;
        req.unk24 = D_801A7188;
        req.unk28 = -0x10;
        req.unk2C = D_801B13B8->unkF54;
        effectPoseWalk(arg0->unk230, func_801A55C0, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 45;
    if (time < 53) {
        if (time == 1) {
            func_801A6498(0x808080);
        } else if (time == 2) {
            func_801A6408(0xF0F0F0);
        } else if (time == 3) {
            func_801A6408(0xA0A0A0);
        } else if (time == 4) {
            func_801A6408(0x505050);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk38.vx;
        req.unk0.t[1] = arg0->unk38.vy;
        req.unk0.t[2] = arg0->unk38.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk28 = -0x200;
        req.unk20 = D_801A718C;
        req.unk24 = D_801A7198;
        req.unk2A = time << 4;
        req.unk2C = D_801B13B8->unkF54;
        effectPoseWalk(arg0->unk340, func_801A55C0, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801A71A4, 0, 0x80);
    }
    time = arg0->unkC - 36;
    if (time < 11) {
        weight = (time << 12) / 10;
        SetRotMatrix(&arg0->unk10);
        for (j = 0; j < 4; j++) {
            puff = func_800B2A84(&D_801B1364, func_801A6698);
            if (puff == NULL) {
                break;
            }
            puff->unkC = 0;
            LoadAverageShort12(&arg0->unk38, &arg0->unk30, weight, ONE - weight, &puff->unk10);
            puff->unk10.pad = (rand() & 0x7FF) + 0x1000;
            angle = rand();
            to.vx = rsin(angle);
            to.vy = rcos(angle);
            to.vz = 0;
            gte_ldv0(&to);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&to);
            puff->unk10.vx += to.vx >> 6;
            puff->unk10.vy += to.vy >> 6;
            puff->unk10.vz += to.vz >> 6;
            gte_lddp((rand() & 0xF) + 16);
            gte_ldsv(&to);
            gte_gpf1();
            gte_stsv(&puff->unk18);
            weight -= 102;
            if (weight < 0) {
                break;
            }
        }
    }
    if (arg0->unkC == 83) {
        func_800C00D8(D_801B135C->anims->parts, D_801B135C->anims->unk010);
    }
    arg0->unkC++;
    return (arg0->unkC > 97) * 2;
}

s32 func_801A6E24(func_801A6E24_arg0 *arg0) {
    SVECTOR pos;
    func_801A678C_arg0 *task;
    s32 running;
    s32 sparks;
    s32 count;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801B1358 = D_801B13B8->unk1314[0];
    } else {
        arg0->unk10 = 1;
        D_801B1358 = D_801B13B8->unk1314[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkE == 0) {
            arg0->unkE = 1;
            func_800B2A00(&D_801B1374, D_801B13B8->unk0, sizeof(func_801A678C_arg0), D_801B13BC_UNK0_COUNT);
            func_800B2A00(&D_801B1364, D_801B13B8->unk754, sizeof(func_801A6698_arg0), D_801B13BC_UNK754_COUNT);
        }
        task = func_800B2A84(&D_801B1374, func_801A678C);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A678C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        count = D_801B135C->anims->unk010;
        task->unk38.vx = task->unk38.vz = 0;
        for (i = 0; i < count; i++) {
            func_800C6DEC(&D_800EF2D0[D_801B135C->anims->parts[i].half[0].unk0], &pos);
            task->unk38.vx += pos.vx;
            task->unk38.vz += pos.vz;
        }
        task->unk38.vx /= count;
        task->unk38.vz /= count;
        task->unk38.vy = 0;
        effectPoseInit(&D_801A76D8, task->unk40, sizeof(task->unk40));
        effectPoseInit(&D_801A9350, task->unk230, sizeof(task->unk230));
        effectPoseInit(&D_801A9C88, task->unk340, sizeof(task->unk340));
    }
    if (arg0->unkE != 0) {
        running = func_800B2B68(&D_801B1374);
        sparks = func_800B2B68(&D_801B1364);
        if (arg0->unkE != 0 && running == 0 && sparks == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A70A4(EffectAnimSet *arg0) {
    func_801A6E24_arg0 *task;

    func_800BB084(&D_801B13BC);
    D_801B13B8 = &D_801B13BC;
    D_801B135C = arg0;
    D_801B1360 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B1384, &D_801B1394, sizeof(D_801B1394), 1);
    task = func_800B2A84(&D_801B1384, func_801A6E24);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A7358);
    return &D_801B1384;
}
