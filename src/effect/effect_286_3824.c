/**
 * @file effect_286_3824.c
 * @brief Mini Pulse Cannon
 */
#include "common.h"
#include "effect/effect_286_3824.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleSpriteAnim *unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3A2C_arg0;

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ u8 pad10[0x4];
} func_801A393C_scratch;

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801B061C_data;

extern D_801B061C_data D_801B061C;

extern D_801B061C_data *D_801B0618;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A401C_arg0;

extern func_801A401C_arg0 D_801B05F8;

extern func_800B2A84_List D_801B05E8;

extern BattleEffectSlot *D_801B05C4;

extern EffectAnimSet *D_801B05C0;

extern u8 D_801B0294[];

s32 func_801A401C(func_801A401C_arg0 *arg0);

void func_801A3824(SVECTOR *arg0, VECTOR *arg1) {
    s32 index = arg0->pad;
    EffectJoint *joints = D_801B05C4->unk060.mesh->skeleton->joints;
    MATRIX *mtx = &joints[index].mtx;

    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

static void func_801A38B4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

s32 func_801A393C(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    func_801A393C_scratch *spad;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;

    spad = func_800B3698(sizeof(func_801A393C_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 < 0) {
        func_800B36B8(sizeof(func_801A393C_scratch));
        return 1;
    }
    ApplyMatrixLV(&arg0->mtx, (VECTOR *)joint->mtx.t, &spad->unk0);
    arg2->vx = spad->unk0.vx + arg0->mtx.t[0];
    arg2->vy = spad->unk0.vy + arg0->mtx.t[1];
    arg2->vz = spad->unk0.vz + arg0->mtx.t[2];
    func_800B36B8(sizeof(func_801A393C_scratch));
    return 0;
}

s32 func_801A3A2C(func_801A3A2C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk14, (s16)arg0->unk10, -(arg0->unk10 >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801B060C;
    prim->anim = arg0->unkC;
    prim->frame = arg0->unk14.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    arg0->unk14.pad++;
    return arg0->unk14.pad >= arg0->unk1C.pad ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A3B0C);

INCLUDE_ASM("asm/ovl/effect_286/nonmatchings/effect_286_3824", func_801A401C);

func_800B2A84_List *func_801A424C(EffectAnimSet *arg0) {
    func_801A401C_arg0 *task;

    func_800BB084(&D_801B061C);
    D_801B0618 = &D_801B061C;
    D_801B05C0 = arg0;
    D_801B05C4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B05E8, &D_801B05F8, sizeof(D_801B05F8), 1);
    task = func_800B2A84(&D_801B05E8, func_801A401C);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801B0294);
    return &D_801B05E8;
}
