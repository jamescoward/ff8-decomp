/**
 * @file effect_169.c
 * @brief Gastric Juice
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "battle.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ u8 pad2C[0xBC - 0x2C];
    /** 0xBC */ MATRIX unkBC;
} func_801A23A4_arg0;

s32 func_801A2120(EffectMesh *arg0, func_801A23A4_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);

extern s32 D_801CF08C;

extern u8 *D_801CF088;

extern func_800B2A84_List D_801CF078;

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
} D_801CF078_Node;

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A0108);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A0498);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A088C);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A0C5C);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A10B8);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A1248);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A1E54);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A2120);

static void func_801A23A4(func_801A23A4_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 0x10, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unkBC);
    func_800BD1B4(attach, &arg1->mtx);
    arg0->unk0.unk18 = 320;
    arg0->unk0.unk14 = 0;
    arg0->unk0.unk16 = 0;
    arg0->unk0.unk1A = 216;

    arg0->unk0.unk04 = (func_800BB368_out *)D_800F085C;
    arg0->unk0.unk1C.word = arg1->unk028.word;
    arg0->unk0.unk20 = arg1->unk07C;
    arg0->unk0.unk28 = arg0->unk0.unk29 = arg0->unk0.unk2A = arg1->unk7;
    arg0->unk0.unk10 = D_800FA4FC;
    D_800FA5F0 = func_801A2120(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg0->unkBC);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &arg0->unk0, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(attach);
    }
}

static void func_801A2538(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
    LINE_G2 *prim;
    s32 otz;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    prim = (LINE_G2 *)D_801CF08C;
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
    D_801CF08C = (s32)prim;
}

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A2658);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A27B8);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A2A64);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A2D6C);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A3154);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A32BC);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A347C);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A3A6C);

INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A4068);

static s32 func_801A421C(D_801CF078_Node *arg0) {
    s32 done;

    D_801CF08C = (s32)((arg0->unkC & 1) ? D_801CF088 + 0x8000 : D_801CF088);
    done = (func_800B2B68(&D_801CF078) == 0) * 2;
    arg0->unkC++;
    return done;
}
