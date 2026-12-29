/**
 * @file effect_131_0F9C.c
 * @brief Bad Breath
 */
#include "common.h"
#include "effect/effect_131_0F9C.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801AA598_data;

extern D_801AA598_data *D_801DB530;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A273C_arg0;

extern func_801A273C_arg0 D_801DB4D0;

extern BattleEffectSlot *D_801DB4C4;

extern EffectAnimSet *D_801DB4C0;

extern D_801AA598_data D_801AA598;

extern func_800B2A84_List D_801A6584;

extern u8 D_801A6274[];

s32 func_801A273C(func_801A273C_arg0 *arg0);

typedef struct {
    /** 0x0 */ s32 unk0[3];
    /** 0xC */ s32 unkC[1]; // variable length
} func_801A1AB4_block;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u8 pad04[0x24 - 0x04];
    /** 0x24 */ s32 *unk24;
} func_801A1AB4_arg0;

void *func_801A0F9C(func_801A1AB4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A14AC(func_801A1AB4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A0F9C);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A14AC);

void *func_801A1AB4(func_801A1AB4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A1AB4_block *block = (func_801A1AB4_block *)((u8 *)arg0->unk0 + *arg0->unk0);

    arg0->unk24 = block->unkC;
    arg3 = func_801A0F9C(arg0, arg1, arg2, arg3);
    arg0->unk24 += 3;
    return func_801A14AC(arg0, arg1, arg2, arg3);
}

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A1B30);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A1BF0);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A1E38);

POLY_F4 *func_801A1F1C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A1FD8);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A208C);

void func_801A2608(s16 arg0, s16 arg1, MATRIX *arg2) {
    s32 *words = (s32 *)arg2;
    s32 i;
    s32 sine;
    s32 cosine;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *words++ = 0;
    }
    sine = rsin(arg0);
    cosine = rcos(arg0);
    arg2->m[2][0] = sine;
    arg2->m[0][0] = cosine;
    arg2->m[1][1] = arg1;
    arg2->m[0][2] = -sine;
    arg2->m[2][2] = cosine;
}

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A268C);

INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A273C);

func_800B2A84_List *func_801A2A48(EffectAnimSet *arg0) {
    func_801A273C_arg0 *task;

    func_800BB084(&D_801AA598);
    D_801DB530 = &D_801AA598;
    D_801DB4C0 = arg0;
    D_801DB4C4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A6584, &D_801DB4D0, sizeof(D_801DB4D0), 1);
    task = func_800B2A84(&D_801A6584, func_801A273C);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A6274);
    return &D_801A6584;
}
