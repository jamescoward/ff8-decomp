#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "effect/effect_303_30B0.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A5F90_arg0;

extern u8 D_801A906C[];
extern EffectAnimSet *D_801A91F0;
extern BattleEffectSlot *D_801A91F4;
extern BattleEffectSlot *D_801A91F8;
extern func_800B2A84_List D_801A91FC;
extern func_801A5F90_arg0 D_801A924C;
extern u8 *D_801A92A0;
extern u8 D_801A92A8[];

s32 func_801A5F90(func_801A5F90_arg0 *arg0);

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
} D_801A92A4_Struct;

extern D_801A92A4_Struct *D_801A92A4;

void func_801A41C4(void);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A30B0);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A30DC);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3174);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3484);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3810);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3AB8);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3E90);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A4084);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A40BC);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A418C);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A41C4);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A4270);

static s32 func_801A42F8(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801A92A4->unk4 && D_801A92A4->unk2 != 0 && D_801A92A4->unk1 == 0) || arg0 + 1 < D_801A92A4->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A41C4();
    }
    return ready;
}

static s32 func_801A438C(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801A92A4->unk4 && D_801A92A4->unk2 != 0 && D_801A92A4->unk1 == 0) || arg0 + 1 < D_801A92A4->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A41C4();
    }
    return ready;
}

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A4420);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A4FDC);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A518C);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A530C);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A559C);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5690);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5738);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5850);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5AA8);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5B68);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5F90);

func_800B2A84_List *func_801A61D8(EffectAnimSet *arg0) {
    func_801A5F90_arg0 *task;

    func_800BB084(D_801A92A8);
    D_801A92A0 = D_801A92A8;
    D_801A91F0 = arg0;
    D_801A91F4 = &D_800EF2D0[arg0->slot];
    D_801A91F8 = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    D_801A91F8->pos = D_801A91F4->pos;
    func_800C2AB0(D_801A91F8, 13);
    func_800BCA3C(&D_801A91F8->unk060, &D_801A91F8->unk060.unk00C);
    func_800B2A00(&D_801A91FC, &D_801A924C, sizeof(D_801A924C), 1);
    task = func_800B2A84(&D_801A91FC, func_801A5F90);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A906C);
    return &D_801A91FC;
}
