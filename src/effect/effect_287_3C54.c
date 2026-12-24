/**
 * @file effect_287_3C54.c
 * @brief Mega Pulse Cannon
 */
#include "common.h"
#include "effect/effect_287_3C54.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleSpriteAnim *unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3E70_arg0;

extern BattleEffectSlot *D_801B1760;

extern s32 D_801B17E4;

void func_801A3C54(SVECTOR *arg0, VECTOR *arg1) {
    s32 index = arg0->pad;
    EffectJoint *joints = D_801B1760->unk060.mesh->skeleton->joints;
    MATRIX *mtx = &joints[index].mtx;

    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

static void func_801A3CE4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A3D6C);

s32 func_801A3E70(func_801A3E70_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk14, (s16)arg0->unk10, -(arg0->unk10 >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801B17D8;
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

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A3F50);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A406C);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A4100);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A4310);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A4558);

static s32 func_801A4900(void) {

    D_801B17E4 = (D_801B17E4 * 128 - D_801B17E4 - D_801B17E4 - D_801B17E4 + 14) & 0x7FFF;
    return D_801B17E4;
}

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A492C);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A4FC0);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A5094);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A5780);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A5AD4);
