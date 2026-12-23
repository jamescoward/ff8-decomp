/**
 * @file effect_289_2FF8.c
 * @brief "Brrawghh!"
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_289_2FF8.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4A58_arg0;

extern u8 D_801A8958[];
extern EffectAnimSet *D_801A8BF0;
extern BattleEffectSlot *D_801A8BF4;
extern func_800B2A84_List D_801A8C28;
extern func_801A4A58_arg0 D_801A8C38;
extern u8 *D_801AAC58;
extern u8 D_801AAC5C[];

s32 func_801A4A58(func_801A4A58_arg0 *arg0);

void func_801A2FF8(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801A8BF4->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801A8BF4->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

void func_801A30CC(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 scale = rcos(arg0);

    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * scale) >> 12;
    arg2->vz = (-rcos(arg1) * scale) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_289/nonmatchings/effect_289_2FF8", func_801A3154);

INCLUDE_ASM("asm/ovl/effect_289/nonmatchings/effect_289_2FF8", func_801A3234);

INCLUDE_ASM("asm/ovl/effect_289/nonmatchings/effect_289_2FF8", func_801A32C4);

INCLUDE_ASM("asm/ovl/effect_289/nonmatchings/effect_289_2FF8", func_801A3824);

INCLUDE_ASM("asm/ovl/effect_289/nonmatchings/effect_289_2FF8", func_801A3E2C);

INCLUDE_ASM("asm/ovl/effect_289/nonmatchings/effect_289_2FF8", func_801A3EC8);

INCLUDE_ASM("asm/ovl/effect_289/nonmatchings/effect_289_2FF8", func_801A40A0);

INCLUDE_ASM("asm/ovl/effect_289/nonmatchings/effect_289_2FF8", func_801A4198);

INCLUDE_ASM("asm/ovl/effect_289/nonmatchings/effect_289_2FF8", func_801A41C0);

INCLUDE_ASM("asm/ovl/effect_289/nonmatchings/effect_289_2FF8", func_801A4A58);

func_800B2A84_List *func_801A4C48(EffectAnimSet *arg0) {
    func_801A4A58_arg0 *task;

    func_800BB084(D_801AAC5C);
    D_801AAC58 = D_801AAC5C;
    D_801A8BF0 = arg0;
    D_801A8BF4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A8C28, &D_801A8C38, sizeof(D_801A8C38), 1);
    task = func_800B2A84(&D_801A8C28, func_801A4A58);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A8958);
    return &D_801A8C28;
}
