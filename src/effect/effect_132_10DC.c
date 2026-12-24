/**
 * @file effect_132_10DC.c
 * @brief Disolving Acid
 */
#include "common.h"
#include "effect/effect_132_10DC.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801A92D0_data;

extern D_801A92D0_data *D_801CDD18;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A27C8_arg0;

extern func_801A27C8_arg0 D_801CDD00;

extern BattleEffectSlot *D_801CDCF4;

extern EffectAnimSet *D_801CDCF0;

extern D_801A92D0_data D_801A92D0;

extern func_800B2A84_List D_801A528C;

extern u8 D_801A4E24[];

s32 func_801A27C8(func_801A27C8_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A10DC);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A14E8);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A165C);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A170C);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A17BC);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A1930);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A19C8);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A1A28);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A1A98);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A1ADC);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A1CF0);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A1F10);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A2388);

void func_801A257C(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801CDCF4->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801CDCF4->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A2650);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A27C8);

func_800B2A84_List *func_801A2AA8(EffectAnimSet *arg0) {
    func_801A27C8_arg0 *task;

    func_800BB084(&D_801A92D0);
    D_801CDD18 = &D_801A92D0;
    D_801CDCF0 = arg0;
    D_801CDCF4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A528C, &D_801CDD00, sizeof(D_801CDD00), 1);
    task = func_800B2A84(&D_801A528C, func_801A27C8);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A4E24);
    return &D_801A528C;
}
