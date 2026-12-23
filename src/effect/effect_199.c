/**
 * @file effect_199.c
 * @brief Cactuar Summon (1,000 Needles)
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_80190714_arg0;

s32 func_80190714(func_80190714_arg0 *arg0);

extern s32 D_80198E68;

extern func_800B2A84_List D_80198C24;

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
} D_80198C24_Node;

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80190000);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80190274);

static void func_801902FC(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_8019032C);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_801903A0);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80190490);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80190598);

void func_801905CC(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_80198E68;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_8019061C(s32 arg0, s32 arg1) {
    s32 start;
    s32 count;
    s32 i;

    start = arg0;
    if (arg1 > 0) {
        count = arg1 >> 8;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
    } else if (arg1 < 0) {
        arg1 = -arg1;
        count = arg1 >> 8;
        arg0 = ONE - arg0;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
        arg0 = ONE - arg0;
    } else {
        return arg0;
    }
    count = (arg1 & 0xFF) + 1;
    arg0 *= count;
    return (arg0 + start * (256 - count)) >> 8;
}

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80190714);

void func_801915F4(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_80190714_arg0 *task;

    task = func_800B2A84(&D_80198C24, func_80190714);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_80198E68 = 1;
}

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80191664);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80191690);

static void func_801916BC(s32 (*arg0)(D_80198C24_Node *)) {
    D_80198C24_Node *task;

    task = func_800B2A84(&D_80198C24, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_801916E8);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_8019170C);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_801917BC);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80191880);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_801918BC);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_801918F8);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80191A94);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80191B18);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80191FB4);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80192168);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_801921D4);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80192384);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80192428);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80192840);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80193050);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80193BD8);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80193D14);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80193F10);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80193F6C);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_8019439C);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_801945BC);
