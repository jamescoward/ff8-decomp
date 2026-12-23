/**
 * @file effect_326.c
 * @brief Zantetsuken Reverse
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libcd.h"

extern u8 *D_801A9F4C;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801937BC_arg0;

s32 func_801937BC(func_801937BC_arg0 *arg0);

extern s32 D_801AA990;

extern func_800B2A84_List D_801A9F3C;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
} D_801A9F3C_Node;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_8019BFEC_scratch;

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80190000);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019029C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801907A8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80190DAC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019143C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80191C5C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80191EF4);

static void func_80191F7C(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80191FAC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80192020);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80192110);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80192218);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801925AC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019299C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80192EAC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801934BC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80193640);

void func_80193674(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801AA990;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801936C4(s32 arg0, s32 arg1) {
    s32 start;
    s32 count;
    s32 i;

    start = arg0;
    if (arg1 > 0) {
        count = arg1 >> 8;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
    } else if (arg1 < 0) {
        arg1 = -arg1;
        count = arg1 >> 8;
        arg0 = ONE - arg0;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
        arg0 = ONE - arg0;
    } else {
        return arg0;
    }
    count = (arg1 & 0xFF) + 1;
    arg0 *= count;
    return (arg0 + start * (256 - count)) >> 8;
}

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801937BC);

void func_8019469C(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801937BC_arg0 *task;

    task = func_800B2A84(&D_801A9F3C, func_801937BC);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801AA990 = 1;
}

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019470C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801947A0);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801948A4);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801948F8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80194AA4);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80194C00);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80194D30);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80194E3C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80195148);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80195A9C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80195D44);

static void func_80195E50(s32 (*arg0)(D_801A9F3C_Node *)) {
    D_801A9F3C_Node *task;

    task = func_800B2A84(&D_801A9F3C, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80195E7C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80195EA0);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80195ED0);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80195F04);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196384);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196508);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196694);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196814);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196994);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196A38);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801971CC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197330);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197494);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197600);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197734);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197C7C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197E1C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197FA0);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198090);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198514);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198A98);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198B58);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198C70);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198EB8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019924C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801992DC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80199B7C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80199BCC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019A45C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019A52C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019A8A0);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019AF0C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019AF5C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B00C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B110);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B37C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B5D8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B834);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B8D8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B948);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B9B8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019BF38);

s32 func_8019BFEC(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out) {
    SVECTOR offset;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    func_8019BFEC_scratch *scratch;
    MATRIX *mtx;

    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0;
    if (!(slot->flags & BATTLE_SLOT_FLAG_UNK02)) {
        out->vx = slot->pos.vx;
        out->vy = slot->pos.vy;
        out->vz = slot->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_8019BFEC_scratch));
    skeleton = slot->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (id >= EFFECT_SKELETON_UNK_F0) {
        id = skeleton->unk004[id - EFFECT_SKELETON_UNK_F0];
        if (id & EFFECT_SKELETON_FLAG_80) {
            arg2 = ONE;
            id &= ~EFFECT_SKELETON_FLAG_80;
        }
    }
    joint = &joints[id];
    if (joint->unk000 >= 0) {
        offset.vz = (joint->unk002 * arg2) >> 12;
    } else {
        offset.vz = 0;
    }
    mtx = &joint->mtx;
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    RotTrans(&offset, &scratch->unk20, &scratch->unk30);
    out->vx = scratch->unk20.vx;
    out->vy = scratch->unk20.vy;
    out->vz = scratch->unk20.vz;
    func_800B36B8(sizeof(func_8019BFEC_scratch));
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019C148);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019C37C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019C5A8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019C7E4);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019CA18);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019CC7C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019CDE4);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019CF2C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019CFC4);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019D144);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019D298);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019D470);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019D858);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019DA48);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019DF80);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019E110);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019E2A0);

static s32 func_8019E390(D_801A9F3C_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A9F4C + 0x14800, (u8 *)&arg0->unkE);
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019E3F4);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019ED68);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019F4CC);
