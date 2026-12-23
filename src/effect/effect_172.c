/**
 * @file effect_172.c
 * @brief Morph
 */
#include "common.h"
#include "battle.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ u8 pad2C[0xBC - 0x2C];
    /** 0xBC */ MATRIX unkBC;
} func_801A1234_arg0;

s32 func_801A0FB0(EffectMesh *arg0, func_801A1234_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A0CE4);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A0FB0);

static void func_801A1234(func_801A1234_arg0 *arg0, BattleEffectSlot *arg1) {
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
    D_800FA5F0 = func_801A0FB0(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg0->unkBC);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &arg0->unk0, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(attach);
    }
}

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A13C8);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A144C);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A1578);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A16A4);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A1814);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A1988);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A1DC0);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A1FEC);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A21EC);

INCLUDE_ASM("asm/ovl/effect_172/nonmatchings/effect_172", func_801A2400);
