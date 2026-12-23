/**
 * @file effect_217_3028.c
 * @brief Energy Bomber
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "effect/lib/pose.h"
#include "effect/effect_217_20E0.h"
#include "effect.h"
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
    /** 0x00E */ u8 padE[0x1A];
    /** 0x028 */ SVECTOR unk28;
    /** 0x030 */ u8 pad30[0x14];
    /** 0x044 */ s32 unk44[230];
    /** 0x3DC */ u8 pad3DC[0x2A8];
} func_801A31B4_arg0;

typedef struct {
    /** 0x0000 */ func_801A3028_arg0 unk0[64];
    /** 0x0800 */ func_801A31B4_arg0 unk800;
    /** 0x0E84 */ u8 padE84[0x3C0];
    /** 0x1244 */ u8 unk1244[2][0x12000];
} D_801AAA70_Struct;

extern BattleSpriteAnim D_801A4158;
extern EffectPoseModel D_801A4534;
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

INCLUDE_ASM("asm/ovl/effect_217/nonmatchings/effect_217_3028", func_801A31B4);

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
