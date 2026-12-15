/**
 * @file effect_167.c
 * @brief Zantetsuken
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"

s32 func_801A2EC4(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_801A2EC4_scratch;

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A010C);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A01A0);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A02A4);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A02F8);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A04A4);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A0730);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A083C);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A0A80);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A12E4);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A158C);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A1720);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A1750);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A1784);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A17EC);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A1854);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A18BC);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A1924);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A218C);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A24B8);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A2BF8);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A2D64);

s32 func_801A2EC4(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out) {
    SVECTOR offset;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    func_801A2EC4_scratch *scratch;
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
    scratch = func_800B3698(sizeof(func_801A2EC4_scratch));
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
    func_800B36B8(sizeof(func_801A2EC4_scratch));
    return 0;
}

void func_801A3020(BattleEffectSlot *arg0, SVECTOR *arg1) {
    SVECTOR top;

    func_801A2EC4(arg0, 0xF0, 0, &top);
    func_801A2EC4(arg0, 0xF1, 0, arg1);
    arg1->vx = (arg1->vx + top.vx) / 2;
    arg1->vy = (arg1->vy + top.vy) / 2;
    arg1->vz = (arg1->vz + top.vz) / 2;
    arg1->pad = arg0->unk024;
}

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A30E0);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A3508);

INCLUDE_ASM("asm/ovl/effect_167/nonmatchings/effect_167", func_801A3AA0);
