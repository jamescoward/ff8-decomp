/**
 * @file effect_300_10C8.c
 * @brief Bad Breath (Quistis)
 */
#include "common.h"
#include "effect/effect_300_10C8.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801AC37C_data;

extern D_801AC37C_data *D_801DD170;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A2918_arg0;

extern func_801A2918_arg0 D_801DD110;

extern BattleEffectSlot *D_801DD104;

extern EffectAnimSet *D_801DD100;

extern D_801AC37C_data D_801AC37C;

extern func_800B2A84_List D_801A8364;

extern u8 D_801A8084[];

s32 func_801A2918(func_801A2918_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A10C8);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A15D8);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A1BE0);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A1C5C);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A1CEC);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A1DAC);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A1F34);

void func_801A2018(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801DD104->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801DD104->unk060);
    CompMatrix(&D_801DD104->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A210C);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A21C8);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A227C);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A2814);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A2898);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A2918);

func_800B2A84_List *func_801A2CE4(EffectAnimSet *arg0) {
    func_801A2918_arg0 *task;

    func_800BB084(&D_801AC37C);
    D_801DD170 = &D_801AC37C;
    D_801DD100 = arg0;
    D_801DD104 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A8364, &D_801DD110, sizeof(D_801DD110), 1);
    task = func_800B2A84(&D_801A8364, func_801A2918);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A8084);
    return &D_801A8364;
}
