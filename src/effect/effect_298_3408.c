#include "common.h"
#include "effect/effect_298_3408.h"
#include "effect/lib/fill.h"

extern s32 D_801AB820;

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801AFCCC_data;

extern D_801AFCCC_data D_801AFCCC;

extern D_801AFCCC_data *D_801AB828;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A7088_arg0;

extern func_801A7088_arg0 D_801AB808;

extern func_800B2A84_List D_801AB7F8;

extern BattleEffectSlot *D_801AB7B4;

extern EffectAnimSet *D_801AB7B0;

extern u8 D_801AB668[];

s32 func_801A7088(func_801A7088_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A3408);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A393C);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A3B70);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A3CC8);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A40FC);

static s32 func_801A42C8(void) {

    D_801AB820 = (D_801AB820 * 128 - D_801AB820 - D_801AB820 - D_801AB820 + 14) & 0x7FFF;
    return D_801AB820;
}

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A42F4);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A43D0);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A4438);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A4838);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A4C04);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A4E28);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A4EB0);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5144);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A51F4);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5368);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A549C);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A55F0);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5644);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5924);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5998);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A59EC);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5B38);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5ED0);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5F64);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A61F4);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A62DC);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A6834);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A68AC);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A6C98);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A6E14);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A6EB0);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A6F6C);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A7088);

func_800B2A84_List *func_801A7304(EffectAnimSet *arg0) {
    func_801A7088_arg0 *task;

    func_800BB084(&D_801AFCCC);
    D_801AB828 = &D_801AFCCC;
    D_801AB7B0 = arg0;
    D_801AB7B4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AB7F8, &D_801AB808, sizeof(D_801AB808), 1);
    task = func_800B2A84(&D_801AB7F8, func_801A7088);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801AB668);
    return &D_801AB7F8;
}
