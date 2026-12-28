/**
 * @file effect_111_10A4.c
 * @brief Aura
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_111.h"
#include "effect/effect_111_02E0.h"
#include "effect/effect_111_10A4.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "psxsdk/libc.h"

#define D_801D7730_UNK0_COUNT 3

#define D_801D7730_UNKA20_COUNT 32

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A10A4_arg0; /* 0x20 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ s32 unk14[211];
} func_801A127C_arg0; /* 0x360 */

typedef struct {
    /** 0x000 */ func_801A127C_arg0 unk0[D_801D7730_UNK0_COUNT];
    /** 0xA20 */ func_801A10A4_arg0 unkA20[D_801D7730_UNKA20_COUNT];
    /** 0xE20 */ u8 unkE20[2][0x18000];
} D_801D7730_Struct; /* 0x30E20 */

extern D_801D7730_Struct *D_801D7730;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A1590_arg0;

extern func_801A1590_arg0 D_801D7718;

extern EffectAnimSet *D_801D7708;

extern D_801D7730_Struct D_801A68C0;

extern func_800B2A84_List D_801A68B0;

extern u8 D_801A5EE0[];

extern u8 D_801A675C[];

extern BattleSpriteAnim D_801A18A0;

extern s32 D_801A195C[];

extern EffectPoseModel D_801A1B24;

extern func_800B2A84_List D_801A6890;

extern func_800B2A84_List D_801A68A0;

extern s32 D_801D76E0[];

s32 func_801A1590(func_801A1590_arg0 *arg0);

static s32 func_801A10A4(func_801A10A4_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A195C;
    prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
    if (arg0->unkC < 8) {
        prim->depth = ONE - (arg0->unkC << 9);
        prim->depth = ONE - ((ONE - prim->depth) * arg0->unk1C >> 12);
    } else if (arg0->unkC > 12) {
        prim->depth = (arg0->unkC - 12) << 9;
        prim->depth = ONE - ((ONE - prim->depth) * arg0->unk1C >> 12);
    } else {
        prim->depth = ONE - arg0->unk1C;
    }
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    func_801A0020(arg0->unk18, &m, arg0->unk10.pad);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(&arg0->unk10);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvnl(m.t);
    m.t[0] += D_800F02C8.t[0];
    m.t[1] += D_800F02C8.t[1];
    m.t[2] += D_800F02C8.t[2] - 256;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    D_801D772C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D772C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (arg0->unkC >= 20) {
        return 2;
    }
    arg0->unkC++;
    arg0->unk18 += arg0->unk1A;
    return 0;
}

static s32 func_801A127C(func_801A127C_arg0 *arg0) {
    func_801A03E4_arg2 req;
    SVECTOR pos;
    SVECTOR spritePos;
    SVECTOR soundPos;
    func_801A10A4_arg0 *task;
    BattleSpritePrim *sprite;
    s32 scale;
    s32 angle;
    s32 turn;
    s32 i;
    u32 frame;

    if (arg0->unkC >= 0) {
        scale = SquareRoot0(arg0->unk10->unk026 << 12);
        req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = scale;
        req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
        func_800B3960(arg0->unk10, 0xF1, 0, &pos);
        req.unk0.t[0] = pos.vx;
        req.unk0.t[2] = pos.vz;
        req.unk0.t[1] = arg0->unk10->unk024;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801D76E0;
        // The vertices func_801A03E4 blends go in the same buffer as the primitives.
        req.unk24 = (SVECTOR *)D_801D7730->unkE20[0];
        effectPoseWalk(arg0->unk14, func_801A03E4, (EffectDrawRequest *)&req);
    }
    frame = arg0->unkC - 15;
    if (frame < 4) {
        i = 4;
        angle = rand();
        turn = (rand() & 0xF) + 16;
        if (rand() & 1) {
            turn = -turn;
        }
        // The match needs the count to go down, and set before the random numbers.
        for (; i != 0; i--) {
            task = func_800B2A84(&D_801A6890, func_801A10A4);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                func_800B3960(arg0->unk10, 0xF1, 0, &task->unk10);
                task->unk10.vy = arg0->unk10->unk024 - 600;
                task->unk10.pad = (rand() & 0x3FF) + 800;
                task->unk18 = angle;
                task->unk1A = turn;
                task->unk1C = (rand() & 0x7FF) + 0x800;
            }
            angle += 0x400;
        }
    }
    frame = arg0->unkC - 28;
    if (frame < 6) {
        if (frame == 0) {
            func_800C6D3C(0, 1, 0, 0x80);
        }
        func_800B3960(arg0->unk10, 0xF1, 0, &spritePos);
        spritePos.vy = arg0->unk10->unk024 - 600;
        func_800C96E4(&spritePos, ONE, -256);
        sprite = func_800B3698(sizeof(BattleSpritePrim));
        sprite->anim = &D_801A18A0;
        sprite->frame = frame;
        sprite->flags = 0;
        D_801D772C = func_800C9E10(sprite, D_800FA5E8->ot, 2, D_801D772C);
        func_800B36B8(sizeof(BattleSpritePrim));
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(arg0->unk10, &soundPos);
        func_800C4784(D_801A675C, 0x101, &soundPos);
    }
    if (arg0->unkC == 29) {
        func_800BFE1C(D_801D7708->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 34) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A1590(func_801A1590_arg0 *arg0) {
    BattleEffectSlot *slot;
    func_801A127C_arg0 *task;
    s32 running;
    s32 ringsRunning;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D772C = D_801D7730->unkE20[0];
    } else {
        arg0->unk10 = 1;
        D_801D772C = D_801D7730->unkE20[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A68A0, D_801D7730->unk0, sizeof(func_801A127C_arg0), D_801D7730_UNK0_COUNT);
            func_800B2A00(&D_801A6890, D_801D7730->unkA20, sizeof(func_801A10A4_arg0), D_801D7730_UNKA20_COUNT);
        }
        if (arg0->unkE <= D_801D7708->anims->unk011) {
            slot = &D_800EF2D0[D_801D7708->anims[arg0->unkE].parts->half[0].unk0];
            task = D_801D7730->unk0;
            for (i = 0; i < D_801D7730_UNK0_COUNT; i++, task++) {
                if ((task->node.unk0 & FUNC_800B2A38_FLAG_1) && task->unk10 == slot && task->unkC < 29) {
                    arg0->unkC = 0;
                    goto updateTasks; // a break needs a test of i after the loop, which the original does not have
                }
            }
            task = func_800B2A84(&D_801A68A0, func_801A127C);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                task->unkE = arg0->unkE;
                task->unk10 = slot;
                effectPoseInit(&D_801A1B24, task->unk14, sizeof(task->unk14));
                arg0->unkE++;
            }
        }
    }
updateTasks:
    running = func_800B2B68(&D_801A68A0);
    ringsRunning = func_800B2B68(&D_801A6890);
    if (arg0->unkF != 0 && running == 0 && ringsRunning == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A17E8(EffectAnimSet *arg0) {
    func_801A1590_arg0 *task;

    D_801D7730 = &D_801A68C0;
    D_801D7708 = arg0;
    func_800B2A00(&D_801A68B0, &D_801D7718, sizeof(func_801A1590_arg0), 1);
    task = func_800B2A84(&D_801A68B0, func_801A1590);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A1590_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A5EE0);
        func_800BB084(&D_801A68C0);
    }
    return &D_801A68B0;
}
