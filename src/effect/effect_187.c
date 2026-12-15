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

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80191C70);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80191CA0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80191D14);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80191E04);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80191F0C);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801922A0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80192690);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80192BA0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801931B0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80193334);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80193368);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801933B8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801934B0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80194390);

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

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80195980);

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

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019C2B8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019C31C);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019C990);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019CF28);
