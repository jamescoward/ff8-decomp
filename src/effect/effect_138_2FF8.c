/**
 * @file effect_138_2FF8.c
 * @brief Saliva
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_138_2FF8.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
} func_801A4B48_arg0;

extern u8 D_801A89AC[];
extern func_800B2A84_List D_801A8C44;
extern u8 D_801AECB0[];
extern EffectAnimSet *D_801D76D0;
extern BattleEffectSlot *D_801D76D4;
extern func_801A4B48_arg0 D_801D76E0;
extern u8 *D_801D76F8;

s32 func_801A4B48(func_801A4B48_arg0 *arg0);

void func_801A2FF8(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801D76D4->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801D76D4->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A30CC);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A3130);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A31B4);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A3238);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A32DC);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A3380);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A347C);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A38D4);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A3D4C);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A3DC8);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A3E40);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A4054);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A4240);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A46D0);

INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A4B48);

func_800B2A84_List *func_801A4D98(EffectAnimSet *arg0) {
    func_801A4B48_arg0 *task;

    func_800BB084(D_801AECB0);
    D_801D76F8 = D_801AECB0;
    D_801D76D0 = arg0;
    D_801D76D4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A8C44, &D_801D76E0, sizeof(D_801D76E0), 1);
    task = func_800B2A84(&D_801A8C44, func_801A4B48);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A89AC);
    return &D_801A8C44;
}
