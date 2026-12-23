/**
 * @file effect_323_3134.c
 * @brief Metsu
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/pose.h"
#include "effect/effect_323_20E0.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_323_3134.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3204_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s32 unk18[156];
} func_801A3318_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ MATRIX unk10;
} func_801A3380_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u8 pad1A[0x6];
    /** 0x20 */ BattleEffectSlot *unk20[3];
    /** 0x2C */ SVECTOR unk2C[3];
    /** 0x44 */ u8 pad44[0x78];
} func_801A34B8_arg0;

typedef struct {
    /** 0x000 */ func_801A34B8_arg0 unk0;
    /** 0x0BC */ func_801A3380_arg0 unkBC[32];
    /** 0x6BC */ func_801A3318_arg0 unk6BC[3];
    /** 0xE54 */ func_801A3204_arg0 unkE54[64];
    /** 0x1754 */ SVECTOR unk1754[26];
    /** 0x1824 */ u8 unk1824[2][0x10000];
} D_801A798C_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4084_arg0;

extern u8 D_801A453C[];
extern BattleSpriteAnim D_801A4930;
extern s32 D_801A5FF0[];
extern EffectAnimSet *D_801A7918;
extern BattleEffectSlot *D_801A791C;
extern func_800B2A84_List D_801A7920;
extern func_800B2A84_List D_801A7930;
extern func_800B2A84_List D_801A7940;
extern func_800B2A84_List D_801A7950;
extern func_800B2A84_List D_801A7960;
extern func_801A4084_arg0 D_801A7970;
extern D_801A798C_Struct *D_801A7988;
extern D_801A798C_Struct D_801A798C;

s32 func_801A3204(func_801A3204_arg0 *arg0);
s32 func_801A3318(func_801A3318_arg0 *arg0);
s32 func_801A3380(func_801A3380_arg0 *arg0);
s32 func_801A34B8(func_801A34B8_arg0 *arg0);
s32 func_801A4084(func_801A4084_arg0 *arg0);

void func_801A3134(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801A7918->anims->unk010; i++) {
        if (D_801A7918->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801A7918->anims->parts[i]);
        }
    }
}

s32 func_801A3204(func_801A3204_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 2048, -512);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801A7984;
    prim->anim = &D_801A4930;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    if (arg0->unkC.pad >= 10) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    return 0;
}

s32 func_801A3318(func_801A3318_arg0 *arg0) {
    func_801A2304_arg2 req;

    req.unk0 = arg0->unk10;
    req.unk8 = -0x80;
    req.unkC = D_801A7988->unk1754;
    return effectPoseWalk(arg0->unk18, func_801A2304, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

s32 func_801A3380(func_801A3380_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim;
    s32 level;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    CompMatrix(&D_800F02C8, &arg0->unk10, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->depth = rsin((arg0->unkC << 10) / 8);
    if (arg0->unkE < ONE) {
        prim->depth = ONE - ((arg0->unkE * (ONE - prim->depth)) >> 12);
    }
    prim->unk08.cv.r = prim->unk08.cv.g = 0;
    level = (ONE - prim->depth) >> 4;
    if (level >= 0x100) {
        level = 0xFF;
    }
    prim->flags = 0xF0;
    prim->dispatch = D_801A5FF0;
    prim->unk08.cv.b = level;
    prim->depth = prim->depth; // the original reads the depth again here
    D_801A7984 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801A7984);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unkC++;
    return arg0->unkC >= 8 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_323/nonmatchings/effect_323_3134", func_801A34B8);

s32 func_801A4084(func_801A4084_arg0 *arg0) {
    func_801A34B8_arg0 *task;
    BattleEffectSlot *swap;
    s32 running;
    s32 balls;
    s32 rings;
    s32 i;
    s32 j;
    s16 x;
    s32 unused[4]; // the original reserves this stack space

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A7984 = D_801A7988->unk1824[0];
    } else {
        arg0->unk10 = 1;
        D_801A7984 = D_801A7988->unk1824[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A7950, &D_801A7988->unk0, sizeof(D_801A7988->unk0), 1);
            func_800B2A00(&D_801A7940, D_801A7988->unkBC, sizeof(D_801A7988->unkBC[0]), 32);
            func_800B2A00(&D_801A7930, D_801A7988->unk6BC, sizeof(D_801A7988->unk6BC[0]), 3);
            func_800B2A00(&D_801A7920, D_801A7988->unkE54, sizeof(D_801A7988->unkE54[0]), 64);
            task = func_800B2A84(&D_801A7950, func_801A34B8);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A34B8_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unkE = D_801A7918->anims->unk010;
                for (i = 0; i < task->unkE; i++) {
                    task->unk20[i] = &D_800EF2D0[D_801A7918->anims->parts[i].half[0].unk0];
                }
                for (i = 0; i < task->unkE - 1; i++) {
                    for (j = i + 1; j < task->unkE; j++) {
                        if (task->unk20[i]->pos.vx < task->unk20[j]->pos.vx) {
                            swap = task->unk20[i];
                            task->unk20[i] = task->unk20[j];
                            task->unk20[j] = swap;
                        }
                    }
                }
                task->unk12 = -1000;
                task->unk14 = 1000;
                task->unk16 = task->unk18 = 0;
                for (i = 0; i < task->unkE; i++) {
                    func_800C6DEC(task->unk20[i], &task->unk2C[i]);
                    task->unk16 += task->unk2C[i].vy;
                    task->unk18 += task->unk2C[i].vz;
                    x = task->unk2C[i].vx;
                    if (task->unk12 > x) {
                        task->unk12 = x;
                    }
                    if (task->unk14 < x) {
                        task->unk14 = x;
                    }
                }
                task->unk12 -= 1000;
                task->unk14 += 1000;
                task->unk16 /= task->unkE;
                task->unk18 = task->unk18 / task->unkE - 1000;
            }
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A7950);
        balls = func_800B2B68(&D_801A7940);
        rings = func_800B2B68(&D_801A7930);
        func_800B2B68(&D_801A7920);
        if (arg0->unkF != 0 && running == 0 && balls == 0 && rings == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A446C(EffectAnimSet *arg0) {
    func_801A4084_arg0 *task;

    func_800BB084(&D_801A798C);
    D_801A7988 = &D_801A798C;
    D_801A7918 = arg0;
    D_801A791C = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A7960, &D_801A7970, sizeof(D_801A7970), 1);
    task = func_800B2A84(&D_801A7960, func_801A4084);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A453C);
    return &D_801A7960;
}
