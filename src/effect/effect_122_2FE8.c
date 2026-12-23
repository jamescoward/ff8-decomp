/**
 * @file effect_122_2FE8.c
 * @brief Silence
 */
#include "common.h"
#include "effect/effect_122_20E0.h"
#include "effect/effect_122_2FE8.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ s32 unk14[(0x4AC - 0x14) / 4];
} func_801A2FE8_arg0;

typedef struct {
    /** 0x000 */ func_801A2FE8_arg0 unk0[3];
    /** 0xE04 */ SVECTOR unkE04[100];
    /** 0x1124 */ u8 unk1124[0x10000];
    /** 0x11124 */ u8 unk11124[0x20A20 - 0x11124];
} D_801C8104_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A30FC_arg0;

extern u8 D_801A6B2C[];
extern u8 D_801A7554[];
extern EffectPoseModel D_801A3384;
extern func_800B2A84_List D_801A76A0;
extern func_800B2A84_List D_801A76B0;
extern D_801C8104_Struct D_801A76C0;
extern EffectAnimSet *D_801C80E4;
extern func_801A30FC_arg0 D_801C80F0;
extern D_801C8104_Struct *D_801C8104;

s32 func_801A2FE8(func_801A2FE8_arg0 *arg0);
static s32 func_801A30FC(func_801A30FC_arg0 *arg0);

s32 func_801A2FE8(func_801A2FE8_arg0 *arg0) {
    func_801A21E4_arg2 req;

    if (arg0->unkC >= 0) {
        func_800B3960(arg0->unk10, EFFECT_SKELETON_UNK_F0, 0, &req.unk0);
        if (arg0->unkC == 0) {
            func_800C4784(D_801A7554, 1, &req.unk0);
        }
        req.unk8 = -(arg0->unk10->unk026 + 0x800) >> 5;
        req.unkC = D_801C8104->unkE04;
        effectPoseWalk(arg0->unk14, func_801A21E4, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 50) {
        func_800BFE1C(D_801C80E4->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 60) {
        arg0->unk10->flags &= ~BATTLE_SLOT_FLAG_UNK2000;
        return 2;
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A30FC(func_801A30FC_arg0 *arg0) {
    s32 unused[4]; // never used, but the stack frame only matches the original with it
    func_801A2FE8_arg0 *task;
    u8 animIndex;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801C80E0 = D_801C8104->unk1124;
    } else {
        arg0->unk10 = 1;
        D_801C80E0 = D_801C8104->unk11124;
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A76A0, D_801C8104->unk0, sizeof(func_801A2FE8_arg0), 3);
        }
        if (arg0->unkE <= D_801C80E4->anims->unk011) {
            task = func_800B2A84(&D_801A76A0, func_801A2FE8);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A2FE8_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            animIndex = arg0->unkE;
            task->unkE = animIndex;
            task->unk10 = &D_800EF2D0[D_801C80E4->anims[animIndex].parts->half[0].unk0];
            task->unk10->flags |= BATTLE_SLOT_FLAG_UNK2000;
            effectPoseInit(&D_801A3384, task->unk14, sizeof(task->unk14));
            arg0->unkE++;
        }
    }
    running = func_800B2B68(&D_801A76A0);
    if (arg0->unkF != 0 && running == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A32CC(EffectAnimSet *arg0) {
    func_801A30FC_arg0 *task;

    D_801C8104 = &D_801A76C0;
    D_801C80E4 = arg0;
    func_800B2A00(&D_801A76B0, &D_801C80F0, sizeof(func_801A30FC_arg0), 1);
    task = func_800B2A84(&D_801A76B0, func_801A30FC);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A6B2C);
        func_800BB084(&D_801A76C0);
    }
    return &D_801A76B0;
}
