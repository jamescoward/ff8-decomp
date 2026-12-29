/**
 * @file effect_102_0044.c
 * @brief Thundara
 */
#include "common.h"
#include "psxsdk/libgpu.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_102_0044.h"
#include "effect/lib/fill.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"

static void func_801A0044(s16 arg0, MATRIX *arg1, s16 arg2);

static void func_801A0044(s16 arg0, MATRIX *arg1, s16 arg2) {
    s32 sin;
    s32 cos;

    sin = (rsin(arg0) * arg2) >> 12;
    cos = (rcos(arg0) * arg2) >> 12;
    arg1->m[0][0] = arg2;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = -sin;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = sin;
    arg1->m[2][2] = cos;
}

static POLY_F4 *func_801A00E4(u32 *arg0, POLY_F4 *arg1) {
    arg1->x1 = arg1->x3 = 320;
    arg1->x2 = arg1->x0 = 0;
    arg1->y0 = arg1->y1 = 0;
    arg1->y2 = arg1->y3 = 216;
    *(u32 *)&arg1->r0 = *arg0;
    setlen(arg1, 5);
    setcode(arg1, 0x2A);
    addPrim(&D_800FA5E8->frontOT[3], arg1);
    return arg1 + 1;
}

static s32 func_801A016C(func_801A016C_arg0 *arg0) {
    BattleSpritePrim *prim;

    if (arg0->unkC >= arg0->unkE) {
        prim = func_800B3698(sizeof(BattleSpritePrim));
        func_800C96E4(&arg0->unk10, ONE, -0x400);
        prim->anim = &D_801CAA68;
        prim->frame = arg0->unkF % 20;
        prim->colour.r = prim->colour.g = prim->colour.b = arg0->unk28;
        prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
        D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
        func_800B36B8(sizeof(BattleSpritePrim));
        arg0->unkF++;
        arg0->unk18.vx += arg0->unk20.vx;
        arg0->unk18.vy += arg0->unk20.vy;
        arg0->unk18.vz += arg0->unk20.vz;
        arg0->unk10.vx += arg0->unk18.vx >> 4;
        arg0->unk10.vy += arg0->unk18.vy >> 4;
        arg0->unk10.vz += arg0->unk18.vz >> 4;
        arg0->unk28 += arg0->unk2A;
        if (arg0->unk28 < 0) {
            arg0->unk28 = 0;
        } else if (arg0->unk28 > 128) {
            arg0->unk28 = 128;
        }
    }
    arg0->unkC++;
    return arg0->unkC > 31 ? 2 : 0;
}

static s32 func_801A0320(func_801A0320_arg0 *arg0) {
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, 0xC00, -0x300);
    prim->anim = &D_801C9F84;
    prim->frame = arg0->unkC & 7;
    prim->flags = 0;
    D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return arg0->unkC > 7 ? 2 : 0;
}

static void *func_801A03CC(SVECTOR *arg0, s16 arg1, s32 arg2, s32 arg3, u32 *arg4, s32 arg5, void *arg6) {
    MATRIX m;
    BattleEffectPrim *prim;
    s32 phase = (arg2 << 12) / arg3;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    func_801A0044(arg1, &m, rsin(phase >> 2));
    m.t[0] = arg0->vx;
    m.t[1] = arg0->vy;
    m.t[2] = arg0->vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = D_801CB8F4;
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    if (phase < 1024) {
        prim->depth = 0;
    } else {
        prim->depth = phase - 1024 + (phase - 1024) / 3;
    }
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    arg6 = (void *)func_800CBC68(prim, arg4, arg5, (s32)arg6);
    func_800B36B8(sizeof(BattleEffectPrim));
    return arg6;
}

static void *func_801A0508(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3, u32 *arg4, s32 arg5, void *arg6) {
    MATRIX m;
    BattleEffectPrim *prim;
    void *next;
    s32 level = rsin((arg2 << 10) / arg3);

    prim = func_800B3698(sizeof(BattleEffectPrim));
    m.m[0][0] = (level >> 2) + 512;
    m.m[0][1] = 0;
    m.m[0][2] = 0;
    m.m[1][0] = 0;
    m.m[1][1] = level * 2 - (level >> 2) - (level >> 3) + 256;
    m.m[1][2] = 0;
    m.m[2][0] = 0;
    m.m[2][1] = 0;
    m.m[2][2] = (level >> 2) + 512;
    m.t[0] = arg0->vx;
    m.t[1] = arg1;
    m.t[2] = arg0->vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = D_801CBFDC;
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    prim->depth = level;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    next = (void *)func_800CBC68(prim, arg4, arg5, (s32)arg6);
    func_800B36B8(sizeof(BattleEffectPrim));
    return next;
}

static void *func_801A0644(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3, u32 *arg4, s32 arg5, void *arg6) {
    MATRIX m;
    BattleEffectPrim *prim;
    void *next;
    s32 level = rsin((arg2 << 10) / arg3);

    prim = func_800B3698(sizeof(BattleEffectPrim));
    m.m[0][0] = level;
    m.m[0][1] = 0;
    m.m[0][2] = 0;
    m.m[1][0] = 0;
    m.m[1][1] = level;
    m.m[1][2] = 0;
    m.m[2][0] = 0;
    m.m[2][1] = 0;
    m.m[2][2] = level;
    m.t[0] = arg0->vx;
    m.t[1] = arg1;
    m.t[2] = arg0->vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = D_801CC6C4;
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    prim->depth = level;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    next = (void *)func_800CBC68(prim, arg4, arg5, (s32)arg6);
    func_800B36B8(sizeof(BattleEffectPrim));
    return next;
}

static s32 func_801A0764(func_801A0764_arg0 *arg0) {
    SVECTOR upper;
    SVECTOR lower;
    BattleSpritePrim *prim;
    func_801A016C_arg0 *spark;
    func_801A016C_arg0 *mote;
    func_801A0320_arg0 *puff;
    s32 i;
    s32 j;
    s32 angle;
    s32 radius;
    s32 reach;
    s32 turn;
    s32 now;
    s32 time;
    u32 frame;
    u32 step;
    u32 tick;
    s32 flash;

    if (arg0->unkC == 4) {
        func_800C4784(D_801CD3FC, 0x101, &arg0->unk14);
    }
    if (arg0->unkC == 0) {
        // The match needs the loops of this function to count down.
        for (i = 19; i != -1; i--) {
            spark = func_800B2A84(&D_801CD578, func_801A016C);
            if (spark == NULL) {
                break;
            }
            arg0->unk1C[i] = spark;
            effectFillWords((s32 *)&spark->unkC, 0, (sizeof(func_801A016C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            radius = (arg0->unk10->unk026 >> 1) + 200;
            angle = rand();
            spark->unkE = rand() & 7;
            spark->unk10.vx = arg0->unk14.vx + ((rsin(angle) * radius) >> 12);
            spark->unk10.vz = arg0->unk14.vz + ((rcos(angle) * radius) >> 12);
            spark->unk10.vy = arg0->unk14.vy + 500;
            spark->unk18.vy = -(rand() & 0x3FF) - 512;
            spark->unk20.vy = -spark->unk18.vy >> 4;
            spark->unk2A = (rand() & 0xF) + 24;
            spark->unkF = rand();
        }
    }
    if (arg0->unkC == 12) {
        for (j = 19; j != -1; j--) {
            mote = arg0->unk1C[j];
            mote->unk18.vy = 0;
            mote->unk18.vx = (mote->unk10.vx - arg0->unk14.vx) << 4;
            mote->unk18.vz = (mote->unk10.vz - arg0->unk14.vz) << 4;
            mote->unk20.vx = -(mote->unk18.vx / 10);
            mote->unk20.vz = -(mote->unk18.vz / 10);
            mote->unk2A = -(rand() & 7) - 10;
        }
        D_801CE46C = func_801A00E4(&D_801CD598, D_801CE46C);
    }
    now = arg0->unkC;
    if (now >= 11) {
        time = now - 11;
        prim = func_800B3698(sizeof(BattleSpritePrim));
        if (time < 8) {
            func_800C96E4(&arg0->unk14, ONE, -0x400);
            prim->anim = &D_801CA09C;
            prim->frame = time;
            prim->flags = 0;
            D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
        }
        step = now - 13;
        if (step < 8) {
            upper = arg0->unk14;
            upper.vy += 200;
            func_800C96E4(&upper, ONE, -0x400);
            prim->anim = &D_801CA2E0;
            prim->frame = step;
            prim->flags = 0;
            D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
            func_800C96E4(&arg0->unk14, ONE, -0x400);
            prim->anim = &D_801CA4D4;
            D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
        }
        if (step < 9) {
            func_800C96E4(&arg0->unk14, ONE, -0x400);
            prim->anim = &D_801CA90C;
            prim->frame = step;
            prim->flags = 0;
            D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
        }
        frame = now - 12;
        if (frame < 12) {
            void *cursor = D_801CE46C;

            D_801CE46C = func_801A03CC(&arg0->unk14, 512, frame, 12, D_800FA5E8->ot, 2, cursor);
        }
        if ((u32)time < 12) {
            D_801CE46C = func_801A0508(&arg0->unk14, arg0->unk10->unk024, time, 12, D_800FA5E8->ot, 2, D_801CE46C);
        }
        tick = now - 16;
        if (tick < 9) {
            func_800C96E4(&arg0->unk14, ONE, -0x400);
            prim->anim = &D_801CB798;
            prim->frame = tick;
            prim->flags = 0;
            D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
        }
        if (tick < 8) {
            lower = arg0->unk14;
            lower.vy += 200;
            func_800C96E4(&lower, ONE, -0x400);
            prim->anim = &D_801CA6F0;
            prim->frame = tick;
            prim->flags = 0;
            D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
        }
        frame = now - 14;
        if (frame < 12) {
            void *cursor = D_801CE46C;

            D_801CE46C = func_801A03CC(&arg0->unk14, -512, frame, 12, D_800FA5E8->ot, 2, cursor);
        }
        frame = now - 15;
        if (frame < 16) {
            D_801CE46C = func_801A0644(&arg0->unk14, arg0->unk10->unk024, frame, 16, D_800FA5E8->ot, 2, D_801CE46C);
        }
        tick = now - 19;
        if (tick < 9) {
            func_800C96E4(&arg0->unk14, ONE, -0x400);
            prim->anim = &D_801CAC7C;
            prim->frame = tick;
            prim->flags = 0;
            D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
        }
        tick = time - 11;
        if (tick < 9) {
            func_800C96E4(&arg0->unk14, ONE, -0x400);
            prim->anim = &D_801CADD8;
            prim->frame = tick;
            prim->flags = 0;
            D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
        }
        flash = time - 9;
        if ((u32)flash < 10) {
            func_800C96E4(&arg0->unk14, ONE, -0x400);
            prim->anim = &D_801CB28C;
            prim->frame = flash;
            prim->colour.r = prim->colour.g = prim->colour.b = -128 - (rsin((flash << 10) / 10) >> 7);
            prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
            D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
        }
        if (time == 12) {
            D_801CE46C = func_801A00E4(&D_801CD598, D_801CE46C);
        }
        frame = time - 4;
        if (frame < 16 && !(frame & 1)) {
            for (i = 2; i != 0; i--) {
                puff = func_800B2A84(&D_801CD588, func_801A0320);
                if (puff != NULL) {
                    effectFillWords((s32 *)&puff->unkC, 0, (sizeof(func_801A0320_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                    reach = (arg0->unk10->unk026 >> 1) + 300;
                    turn = rand();
                    puff->unk10.vx = arg0->unk14.vx + ((rsin(turn) * reach) >> 12);
                    puff->unk10.vz = arg0->unk14.vz + ((rcos(turn) * reach) >> 12);
                    puff->unk10.vy = arg0->unk14.vy + (((rand() + rand() - 0x8000) * reach) >> 16);
                }
            }
        }
        func_800B36B8(sizeof(BattleSpritePrim));
    }
    if (arg0->unkC == 26) {
        func_800BFE1C(D_801CD59C->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 31) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A0FF0(func_801A0FF0_arg0 *arg0) {
    func_801A0764_arg0 *task;
    BattleEffectSlot *slot;
    u8 index;
    s32 i;
    s32 live0;
    s32 live1;
    s32 live2;

    if (arg0->unkF == 0) {
        arg0->unkF = 1;
        return 0;
    }
    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801CE46C = D_801CE470[0];
    } else {
        arg0->unk10 = 1;
        D_801CE46C = D_801CE470[1];
    }
    if (arg0->unkC == 0 && arg0->unkE <= D_801CD59C->anims->unk011) {
        slot = &D_800EF2D0[D_801CD59C->anims[arg0->unkE].parts->half[0].unk0];
        for (i = 0, task = D_801CD5CC; i < 3; i++, task++) {
            if ((task->node.unk0 & 1) && task->unk10 == slot && task->unkC < 27) {
                arg0->unkC = 0;
                goto done;
            }
        }
        task = func_800B2A84(&D_801CD568, func_801A0764);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A0764_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        index = arg0->unkE;
        task->unkE = index;
        task->unk10 = &D_800EF2D0[D_801CD59C->anims[index].parts->half[0].unk0];
        func_800B3960(task->unk10, FUNC_800B3960_UNK_F1, 0, &task->unk14);
        arg0->unkE++;
    }
done:
    live0 = func_800B2B68(&D_801CD568);
    live1 = func_800B2B68(&D_801CD578);
    live2 = func_800B2B68(&D_801CD588);
    if (live0 == 0 && live1 == 0 && live2 == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 15) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A1258(EffectAnimSet *arg0) {
    func_801A0FF0_arg0 *task;

    D_801CE470 = D_801A1364;
    D_801CD59C = arg0;
    func_800B2A00(&D_801CD558, &D_801CD5AC, sizeof(func_801A0FF0_arg0), 1);
    task = func_800B2A84(&D_801CD558, func_801A0FF0);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A0FF0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    func_800B2A00(&D_801CD568, D_801CD5CC, sizeof(func_801A0764_arg0), 3);
    func_800B2A00(&D_801CD578, D_801CD71C, sizeof(func_801A016C_arg0), 60);
    func_800B2A00(&D_801CD588, D_801CE16C, sizeof(func_801A0320_arg0), 32);
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801CCDAC);
        func_800BB084(D_801A1364);
    }
    return &D_801CD558;
}
