/**
 * @file effect_175.c
 * @brief Holy
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x18 - 0x10];
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u16 unk1A;
} D_801D3964_Node; /* 0x1C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D2B44_Node;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad04[0x18 - 0x04];
} D_801F26C4_Entry; /* 0x18 */

extern MATRIX D_801D2AF4;
extern EffectAnimSet *D_801D2B18;
extern s32 D_801D2B1C;
extern func_800B2A84_List D_801D2B44;
extern func_800B2A84_List D_801D3964;
extern u8 *D_801D3974;
extern u8 *D_801D3978;
extern D_801F26C4_Entry D_801F26C4[];

s32 func_801A2E9C(D_801D3964_Node *arg0);

static MATRIX *func_801A4B8C(SVECTOR *arg0, s16 arg1, s32 arg2);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A016C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A0678);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A0C7C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A130C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A1B2C);

void func_801A1DC4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A1DF4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A1E28);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A20E4);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A2620);

static void func_801A2844(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A2868);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A2E9C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A314C);

void func_801A33E0(s16 arg0) {
    s32 i;
    s32 start;
    s32 end;
    D_801D3964_Node *node;

    if (D_801D2B1C >= 3) {
        start = 0;
        end = 3;
    } else {
        start = 3;
        end = 7;
    }
    for (i = start; i < end; i++) {
        if (D_801F26C4[i].unk0 != 0) {
            node = func_800B2A84(&D_801D3964, func_801A2E9C);
            node->unkC = 0;
            node->unkE = i;
            node->unk18 = arg0;
            node->unk1A = D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK800;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A34DC);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A35F4);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A36F4);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A3B88);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A3E98);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A40BC);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A44E4);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A4650);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A4814);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A498C);

static MATRIX *func_801A4B8C(SVECTOR *arg0, s16 arg1, s32 arg2) {
    DVECTOR sxy;

    D_801D2AF4.m[2][2] = arg1;
    D_801D2AF4.m[1][1] = arg1;
    D_801D2AF4.m[0][0] = arg1;
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    D_801D2AF4.t[0] = sxy.vx - 160;
    D_801D2AF4.t[1] = sxy.vy - 108;
    D_801D2AF4.t[2] = D_800FA500 + arg2;
    SetRotMatrix(&D_801D2AF4);
    SetTransMatrix(&D_801D2AF4);
    return &D_801D2AF4;
}

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A4C50);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A4F40);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A508C);

INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A5218);

static s32 func_801A5BC8(D_801D2B44_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801D3974, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A5C20(D_801D2B44_Node *arg0) {
    s32 count;
    D_801D2B44_Node *node;

    D_801D3978 = (arg0->unkC & 1) ? D_801D3974 + 0xC000 : D_801D3974;
    count = func_800B2B68(&D_801D3964);
    if (count == 0 && !(D_801D2B18->flags & EFFECT_ANIMSET_FLAG_UNK02)) {
        node = func_800B2A84(&D_801D2B44, func_801A5BC8);
        node->unkC = 0;
        node->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
