/**
 * @file effect_279_2FF8.c
 * @brief Mega Spark
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "psxsdk/libc.h"
#include "effect/effect_279_2FF8.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A54C0_arg0;

extern u8 D_801AC1EC[];
extern EffectAnimSet *D_801AC510;
extern BattleEffectSlot *D_801AC514;
extern func_800B2A84_List D_801AC578;
extern func_801A54C0_arg0 D_801AC588;
extern s32 D_801AC5A0;
extern u8 *D_801AC5A4;
extern u8 D_801B198C[];

s32 func_801A54C0(func_801A54C0_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A2FF8);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A309C);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A3108);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A313C);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A334C);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A3548);

s32 func_801A35E4(void) {

    return D_801AC5A0 = (D_801AC5A0 * 128 - D_801AC5A0 - D_801AC5A0 - D_801AC5A0 + 14) & 0x7FFF;
}

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A3610);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A3D24);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A3EC4);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A40D4);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A431C);

s32 func_801A46C4(void) {

    return D_801AC5A0 = (D_801AC5A0 * 128 - D_801AC5A0 - D_801AC5A0 - D_801AC5A0 + 14) & 0x7FFF;
}

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A46F0);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A4D84);

void func_801A4E58(SVECTOR *arg0, VECTOR *arg1) {
    s32 index = arg0->pad;
    EffectJoint *joints = D_801AC514->unk060.mesh->skeleton->joints;
    MATRIX *mtx = &joints[index].mtx;

    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A4EE8);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A54C0);

func_800B2A84_List *func_801A5824(EffectAnimSet *arg0) {
    func_801A54C0_arg0 *task;

    func_800BB084(D_801B198C);
    D_801AC5A4 = D_801B198C;
    D_801AC5A0 = rand();
    D_801AC510 = arg0;
    D_801AC514 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AC578, &D_801AC588, sizeof(D_801AC588), 1);
    task = func_800B2A84(&D_801AC578, func_801A54C0);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AC1EC);
    return &D_801AC578;
}
