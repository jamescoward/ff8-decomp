/**
 * @file effect_187.c
 * @brief Odin Summon (Zantetsuken)
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "psxsdk/libcd.h"

extern u8 *D_801A3924;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801934B0_arg0;

s32 func_801934B0(func_801934B0_arg0 *arg0);

extern s32 D_801A40C8;

extern func_800B2A84_List D_801A3914;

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
} D_801A3914_Node;

s32 func_8019B7CC(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_8019B7CC_scratch;

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80190000);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80190298);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801907A0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80190DA0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801912E8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80191950);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80191BE8);

static void func_80191C70(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80191CA0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80191D14);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80191E04);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80191F0C);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801922A0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80192690);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80192BA0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801931B0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80193334);

void func_80193368(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801A40C8;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801933B8(s32 arg0, s32 arg1) {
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

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801934B0);

void func_80194390(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801934B0_arg0 *task;

    task = func_800B2A84(&D_801A3914, func_801934B0);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801A40C8 = 1;
}

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80194400);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80194494);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80194598);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801945EC);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80194798);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801948F4);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80194A24);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80194B30);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80194D74);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801955D8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80195880);

static void func_80195980(s32 (*arg0)(D_801A3914_Node *)) {
    D_801A3914_Node *task;

    task = func_800B2A84(&D_801A3914, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801959AC);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801959D0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80195A00);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80195A34);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80195EB4);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80196038);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801961C4);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80196344);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801964C4);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80196568);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80196790);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80196F24);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80197088);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801971E0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019734C);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80197480);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801979C8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80197B68);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80197CEC);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80197DDC);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80198260);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801987E4);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801988A4);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801989BC);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80198C04);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80198F98);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80199028);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801998C8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80199918);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019A1A8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019A278);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019A5EC);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019AC58);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019ACA8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019AECC);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019B0E8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019B314);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019B538);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019B690);

s32 func_8019B7CC(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out) {
    SVECTOR offset;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    func_8019B7CC_scratch *scratch;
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
    scratch = func_800B3698(sizeof(func_8019B7CC_scratch));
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
        offset.vz = 0; // already zero, but the match needs the store repeated here
    }
    mtx = &joint->mtx;
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    RotTrans(&offset, &scratch->unk20, &scratch->unk30);
    out->vx = scratch->unk20.vx;
    out->vy = scratch->unk20.vy;
    out->vz = scratch->unk20.vz;
    func_800B36B8(sizeof(func_8019B7CC_scratch));
    return 0;
}

void func_8019B928(BattleEffectSlot *arg0, SVECTOR *arg1) {
    SVECTOR top;

    func_8019B7CC(arg0, 0xF0, 0, &top);
    func_8019B7CC(arg0, 0xF1, 0, arg1);
    arg1->vx = (arg1->vx + top.vx) / 2;
    arg1->vy = (arg1->vy + top.vy) / 2;
    arg1->vz = (arg1->vz + top.vz) / 2;
    arg1->pad = arg0->unk024;
}

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019B9E8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019BE5C);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019C104);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019C1B4);

static s32 func_8019C2B8(D_801A3914_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A3924 + 0x14000, (u8 *)&arg0->unkE);
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019C31C);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019C990);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019CF28);
