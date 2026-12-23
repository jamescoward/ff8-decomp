/**
 * @file effect_170.c
 * @brief Acid
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"

extern s32 D_801CE9A8;

extern u8 *D_801CE9A4;

extern func_800B2A84_List D_801CE994;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
} D_801CE994_Node;

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A0108);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A0498);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A088C);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A0C5C);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A10B8);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A1248);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A15EC);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A18B8);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A1D70);

static void func_801A1F0C(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
    LINE_G2 *prim;
    s32 otz;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    prim = (LINE_G2 *)D_801CE9A8;
    gte_ldv3(arg0, arg1, arg1);
    gte_rtpt();
    *(u32 *)&prim->r0 = arg2;
    *(u32 *)&prim->r1 = arg2;
    setlen(prim, 4);
    setcode(prim, 0x52);
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x1);
    gte_avsz3();
    gte_stotz(&otz);
    addPrim(&D_800FA5E8->ot[otz >> 2], prim);
    prim++;
    D_801CE9A8 = (s32)prim;
}

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A202C);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A21E0);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A252C);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A2918);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A2AB8);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A2DCC);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A350C);

INCLUDE_ASM("asm/ovl/effect_170/nonmatchings/effect_170", func_801A3B34);

static s32 func_801A3CD8(D_801CE994_Node *arg0) {
    s32 done;

    D_801CE9A8 = (s32)((arg0->unkC & 1) ? D_801CE9A4 + 0x8000 : D_801CE9A4);
    done = (func_800B2B68(&D_801CE994) == 0) * 2;
    arg0->unkC++;
    return done;
}
