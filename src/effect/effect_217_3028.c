/**
 * @file effect_217_3028.c
 * @brief Energy Bomber
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"
#include "effect/effect_217_20E0.h"
#include "effect.h"
#include "effect/lib/emit.h"
#include "effect/lib/fill.h"
#include "effect/effect_217_3028.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A39A8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A3028_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x2];
    /** 0x010 */ SVECTOR unk10;
    /** 0x018 */ SVECTOR unk18;
    /** 0x020 */ SVECTOR unk20;
    /** 0x028 */ SVECTOR unk28;
    /** 0x030 */ SVECTOR unk30[2];
    /** 0x040 */ s16 unk40;
    /** 0x042 */ s16 unk42;
    /** 0x044 */ s32 unk44[230];
    /** 0x3DC */ s32 unk3DC[170];
} func_801A31B4_arg0;

typedef struct {
    /** 0x00 */ BattleEffectPrim prim;
    /** 0x58 */ MATRIX unk58;
} func_801A31B4_work;

typedef struct {
    /** 0x0000 */ func_801A3028_arg0 unk0[64];
    /** 0x0800 */ func_801A31B4_arg0 unk800;
    /** 0x0E84 */ SVECTOR unkE84[120];
    /** 0x1244 */ u8 unk1244[2][0x12000];
} D_801AAA70_Struct;

extern u8 D_801A3C18[];
extern BattleSpriteAnim D_801A4158;
extern s32 D_801A42C4[];
extern EffectPoseModel D_801A4534;
extern EffectPoseModel D_801A8E34;
extern func_800B2A84_List D_801AAA00;
extern func_800B2A84_List D_801AAA10;
extern u8 D_801A3E2C[];
extern EffectAnimSet *D_801AA9F4;
extern BattleEffectSlot *D_801AA9F8;
extern BattleEffectSlot *D_801AA9FC;
extern func_800B2A84_List D_801AAA20;
extern func_801A39A8_arg0 D_801AAA30;
extern D_801AAA70_Struct *D_801AAA6C;
extern D_801AAA70_Struct D_801AAA70;

s32 func_801A31B4(func_801A31B4_arg0 *arg0);
s32 func_801A39A8(func_801A39A8_arg0 *arg0);

s32 func_801A3028(func_801A3028_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 0x800, -0x200);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801AAA44;
    prim->anim = &D_801A4158;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14 += arg0->unk1A;
    arg0->unk16 += arg0->unk1C;
    arg0->unk18 += arg0->unk1E;
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk16;
    arg0->unkC.vz += arg0->unk18;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 12 ? 2 : 0;
}

void func_801A312C(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 scale = rcos(arg0);

    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * scale) >> 12;
    arg2->vz = (-rcos(arg1) * scale) >> 12;
}

s32 func_801A31B4(func_801A31B4_arg0 *arg0) {
    func_801A2274_arg2 req;
    func_801A31B4_work *work;
    func_801A3028_arg0 *spark;
    u32 time;
    SVECTOR *from;
    SVECTOR *to;
    s32 count;
    s32 level;
    s32 speed;
    s32 i;
    s32 j; // the match needs a counter for each loop
    s32 k;

    if (arg0->unkC < 12) {
        level = arg0->unkC * 2300 / 12;
    } else if (arg0->unkC >= 74) {
        level = (86 - arg0->unkC) * 2300 / 12;
    } else {
        level = 2300;
    }
    func_800C6DB4(level, 0);
    time = arg0->unkC;
    if (time < 67) {
        if (time < 47) {
            func_800B3960(D_801AA9F8, 0x27, 0, &req.unk0);
            req.unk0.vy -= 0x200;
            if (time == 46) {
                arg0->unk18.vx = req.unk0.vx - arg0->unk10.vx;
                arg0->unk18.vy = req.unk0.vy - arg0->unk10.vy;
                arg0->unk18.vz = req.unk0.vz - arg0->unk10.vz;
            }
            arg0->unk10 = req.unk0;
        } else if (time < 55) {
            arg0->unk10.vx += arg0->unk18.vx;
            arg0->unk10.vy += arg0->unk18.vy;
            arg0->unk10.vz += arg0->unk18.vz;
            req.unk0 = arg0->unk10;
        } else if (time < 59) {
            s32 weight = (time - 55) << 8;

            weight = rsin(weight + 0x80);
            weight = rsin(weight >> 2);
            weight = rsin(weight >> 2);
            weight = rsin(weight >> 2);
            if (time == 55) {
                arg0->unk20.vx = arg0->unk28.vx + (rand() & 0xFFF) - 0x800;
                arg0->unk20.vy = arg0->unk28.vy - 2000;
                arg0->unk20.vz = arg0->unk28.vz + (arg0->unk10.vz - arg0->unk28.vz) * 3 / 4;
            }
            LoadAverageShort12(&arg0->unk10, &arg0->unk20, ONE - weight, weight, &req.unk0);
        } else if (time < 63) {
            s32 weight = (time - 59) << 8;

            weight = rsin(weight + 0x80);
            weight = rsin(weight >> 2);
            weight = rsin(weight >> 2);
            weight = rsin(weight >> 2);
            if (time == 59) {
                arg0->unk10 = arg0->unk20;
                arg0->unk20.vx = -arg0->unk20.vx;
                arg0->unk20.vy = arg0->unk28.vy;
                arg0->unk20.vz = arg0->unk28.vz + (arg0->unk10.vz - arg0->unk28.vz) * 3 / 4;
            }
            LoadAverageShort12(&arg0->unk10, &arg0->unk20, ONE - weight, weight, &req.unk0);
        } else if (time < 67) {
            s32 weight = (time - 63) << 8;

            weight = rsin(weight + 0x80);
            weight = rsin(weight >> 2);
            weight = rsin(weight >> 2);
            weight = rsin(weight >> 2);
            if (time == 63) {
                arg0->unk10 = arg0->unk20;
                arg0->unk20.vx = arg0->unk28.vx;
                arg0->unk20.vy = arg0->unk28.vy;
                arg0->unk20.vz = arg0->unk28.vz;
            }
            LoadAverageShort12(&arg0->unk10, &arg0->unk20, ONE - weight, weight, &req.unk0);
        }
        req.unk8 = -128;
        req.unkC = D_801AAA6C->unkE84;
        effectPoseWalk(arg0->unk44, func_801A2274, (EffectDrawRequest *)&req);
        if (arg0->unk40 > 0) {
            work = func_800B3698(sizeof(func_801A31B4_work));
            for (i = arg0->unk42; i < arg0->unk40; i++) {
                ApplyMatrix(&D_800F02C8, &arg0->unk30[i], (VECTOR *)work->unk58.t);
                work->unk58.t[0] += D_800F02C8.t[0];
                work->unk58.t[1] += D_800F02C8.t[1];
                work->unk58.t[2] += D_800F02C8.t[2];
                work->unk58.m[0][0] = work->unk58.m[1][1] = work->unk58.m[2][2] = ONE;
                work->unk58.m[0][1] = work->unk58.m[0][2] = work->unk58.m[1][0] = work->unk58.m[1][2] =
                    work->unk58.m[2][0] = work->unk58.m[2][1] = 0;
                SetRotMatrix(&work->unk58);
                SetTransMatrix(&work->unk58);
                work->prim.dispatch = D_801A42C4;
                *(s32 *)&work->prim.unk08.cv = 0;
                work->prim.flags = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
                work->prim.depth = (i << 9) + 0xC00;
                D_801AAA44 = (void *)func_800CBC68(&work->prim, D_800FA5E8->ot, 2, (s32)D_801AAA44);
            }
            func_800B36B8(sizeof(func_801A31B4_work));
            arg0->unk42++;
        }
        if (time >= 55) {
            from = &arg0->unk30[0];
            to = &arg0->unk30[1];
            // The match needs the count to go down.
            for (k = 1; k != 0; k--) {
                *to-- = *from--;
            }
            arg0->unk30[0] = req.unk0;
            arg0->unk40++;
            if (arg0->unk40 >= 3) {
                arg0->unk40 = 2;
            }
            arg0->unk42 = 0;
        }
    }
    count = arg0->unkC;
    time = count - 63;
    if (time < 23) {
        if (time == 0) {
            effectPoseInit(&D_801A8E34, arg0->unk3DC, sizeof(arg0->unk3DC));
        }
        if ((u32)(count - 64) < 4) {
            // The match needs the count to go down.
            for (j = 16; j != 0; j--) {
                s32 pitch;
                s32 yaw;

                spark = func_800B2A84(&D_801AAA00, func_801A3028);
                if (spark == NULL) {
                    break;
                }
                spark->unkC.pad = 0;
                spark->unkC.vx = arg0->unk28.vx;
                spark->unkC.vy = arg0->unk28.vy;
                spark->unkC.vz = arg0->unk28.vz;
                spark->unkC.pad = 0;
                pitch = rand();
                yaw = rand();
                func_801A312C(pitch, yaw, (SVECTOR *)&spark->unk14);
                speed = (rand() & 0x1FF) + 0x200;
                spark->unk14 = (spark->unk14 * speed) >> 12;
                spark->unk16 = (spark->unk16 * speed) >> 12;
                spark->unk18 = (spark->unk18 * speed) >> 12;
                spark->unk1A = -spark->unk14 >> 4;
                spark->unk1C = -spark->unk16 >> 4;
                spark->unk1E = -spark->unk18 >> 4;
            }
        }
        req.unk0 = arg0->unk28;
        req.unk8 = -128;
        req.unkC = D_801AAA6C->unkE84;
        effectPoseWalk(arg0->unk3DC, func_801A2274, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801A3C18, 0, 128);
    }
    if (arg0->unkC == 78) {
        func_800BFE1C(D_801AA9F4->anims->parts);
    }
    if (arg0->unkC >= 86) {
        if (arg0->unkC == 86) {
            func_800C6DB4(0, 0);
            arg0->unkC++;
        }
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A39A8(func_801A39A8_arg0 *arg0) {
    func_801A31B4_arg0 *task;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801AAA44 = D_801AAA6C->unk1244[0];
    } else {
        arg0->unk10 = 1;
        D_801AAA44 = D_801AAA6C->unk1244[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF != 0) {
            goto run;
        }
        arg0->unkF = 1;
        func_800B2A00(&D_801AAA10, &D_801AAA6C->unk800, sizeof(D_801AAA6C->unk800), 1);
        func_800B2A00(&D_801AAA00, D_801AAA6C->unk0, sizeof(D_801AAA6C->unk0[0]), 64);
        task = func_800B2A84(&D_801AAA10, func_801A31B4);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A31B4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        effectPoseInit(&D_801A4534, task->unk44, sizeof(task->unk44));
        func_800C6DEC(D_801AA9FC, &task->unk28);
    }
    if (arg0->unkF != 0) {
run:
        running = func_800B2B68(&D_801AAA10);
        func_800B2B68(&D_801AAA00);
    }
    if (arg0->unkF != 0 && running == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3B1C(EffectAnimSet *arg0) {
    func_801A39A8_arg0 *task;

    func_800BB084(&D_801AAA70);
    D_801AAA6C = &D_801AAA70;
    D_801AA9F4 = arg0;
    D_801AA9F8 = &D_800EF2D0[arg0->slot];
    D_801AA9FC = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    func_800B2A00(&D_801AAA20, &D_801AAA30, sizeof(D_801AAA30), 1);
    task = func_800B2A84(&D_801AAA20, func_801A39A8);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A3E2C);
    return &D_801AAA20;
}
