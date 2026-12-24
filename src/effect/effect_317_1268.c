/**
 * @file effect_317_1268.c
 * @brief Acid (Quistis)
 */
#include "common.h"
#include "effect/effect_317_1268.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801AAAA4_data;

extern D_801AAAA4_data *D_801D34E8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3184_arg0;

extern func_801A3184_arg0 D_801D34D4;

extern BattleEffectSlot *D_801D34CC;

extern EffectAnimSet *D_801D34C8;

extern D_801AAAA4_data D_801AAAA4;

extern func_800B2A84_List D_801AAA8C;

extern u8 D_801A6610[];

s32 func_801A3184(func_801A3184_arg0 *arg0);

void func_801A1268(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801D34CC->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801D34CC->unk060);
    CompMatrix(&D_801D34CC->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A135C);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A1890);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A1AE8);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A1C68);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A1CEC);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A1E54);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A1F2C);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A203C);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A20F0);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A21A0);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A227C);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A2364);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A23E0);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A25F4);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A27F0);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A2B80);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A2CEC);

INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A3184);

func_800B2A84_List *func_801A3450(EffectAnimSet *arg0) {
    func_801A3184_arg0 *task;

    func_800BB084(&D_801AAAA4);
    D_801D34E8 = &D_801AAAA4;
    D_801D34C8 = arg0;
    D_801D34CC = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AAA8C, &D_801D34D4, sizeof(D_801D34D4), 1);
    task = func_800B2A84(&D_801AAA8C, func_801A3184);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A6610);
    return &D_801AAA8C;
}
