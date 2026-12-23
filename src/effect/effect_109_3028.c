/**
 * @file effect_109_3028.c
 * @brief Dispel
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/effect_109_3028.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"

#define D_801C8010_UNK0_COUNT 64
#define D_801C8010_UNK700_COUNT 3

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ BattleSpriteAnim *unk18;
} func_801A3028_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 unk10[4];
    /** 0x14 */ BattleEffectSlot *unk14;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s32 unk20[(0x348 - 0x20) / 4];
} func_801A30D4_arg0;

typedef struct {
    /** 0x000 */ func_801A3028_arg0 unk0[D_801C8010_UNK0_COUNT];
    /** 0x700 */ func_801A30D4_arg0 unk700[D_801C8010_UNK700_COUNT];
    /** 0x10D8 */ u8 unk10D8[0x10000];
    /** 0x110D8 */ u8 unk110D8[0x20E20 - 0x110D8];
} D_801C8010_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A345C_arg0;

extern u8 D_801A6824[];
extern EffectPoseModel D_801A3A14;
extern func_800B2A84_List D_801A719C;
extern func_800B2A84_List D_801A71AC;
extern func_800B2A84_List D_801A71BC;
extern D_801C8010_Struct D_801A71CC;
extern EffectAnimSet *D_801C7FF0;
extern func_801A345C_arg0 D_801C7FFC;
extern D_801C8010_Struct *D_801C8010;

s32 func_801A3028(func_801A3028_arg0 *arg0);
s32 func_801A30D4(func_801A30D4_arg0 *arg0);
static s32 func_801A345C(func_801A345C_arg0 *arg0);

s32 func_801A3028(func_801A3028_arg0 *arg0) {
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -0x800);
    prim->anim = arg0->unk18;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801C7FEC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C7FEC);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return arg0->unkC < arg0->unkE ? 0 : 2;
}

INCLUDE_ASM("asm/ovl/effect_109/nonmatchings/effect_109_3028", func_801A30D4);

static s32 func_801A345C(func_801A345C_arg0 *arg0) {
    s32 unused[4]; // never used, but the stack frame only matches the original with it
    BattleEffectSlot *slot;
    func_801A30D4_arg0 *task;
    s32 running;
    s32 spritesRunning;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801C7FEC = D_801C8010->unk10D8;
    } else {
        arg0->unk10 = 1;
        D_801C7FEC = D_801C8010->unk110D8;
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A71AC, D_801C8010->unk700, sizeof(func_801A30D4_arg0), D_801C8010_UNK700_COUNT);
            func_800B2A00(&D_801A719C, D_801C8010->unk0, sizeof(func_801A3028_arg0), D_801C8010_UNK0_COUNT);
        }
        if (arg0->unkE <= D_801C7FF0->anims->unk011) {
            slot = &D_800EF2D0[D_801C7FF0->anims[arg0->unkE].parts->half[0].unk0];
            task = D_801C8010->unk700;
            for (i = 0; i < D_801C8010_UNK700_COUNT; i++, task++) {
                if ((task->node.unk0 & FUNC_800B2A38_FLAG_1) && task->unk14 == slot && task->unkC < 68) {
                    arg0->unkC = 0;
                    goto updateTasks; // a break needs a test of i after the loop, which the original does not have
                }
            }
            task = func_800B2A84(&D_801A71AC, func_801A30D4);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A30D4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkE = arg0->unkE;
            task->unk14 = slot;
            func_800C6DEC(slot, &task->unk18);
            task->unk18.pad = (task->unk14->unk026 + 0x100) * 3;
            effectPoseInit(&D_801A3A14, task->unk20, sizeof(task->unk20));
            arg0->unkE++;
        }
    }
updateTasks:
    running = func_800B2B68(&D_801A71AC);
    spritesRunning = func_800B2B68(&D_801A719C);
    if (arg0->unkF != 0 && running == 0 && spritesRunning == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A36D8(EffectAnimSet *arg0) {
    func_801A345C_arg0 *task;

    D_801C8010 = &D_801A71CC;
    D_801C7FF0 = arg0;
    func_800B2A00(&D_801A71BC, &D_801C7FFC, sizeof(func_801A345C_arg0), 1);
    task = func_800B2A84(&D_801A71BC, func_801A345C);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A345C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A6824);
        func_800BB084(&D_801A71CC);
    }
    return &D_801A71BC;
}
