/**
 * @file effect_164.c
 * @brief Blasting Zone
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
} func_801B4210_arg0;

s32 func_801B4210(func_801B4210_arg0 *arg0);

extern s32 D_801F10F4;

extern func_800B2A84_List D_801EE660;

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
} D_801EE660_Node;

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B0000);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B02A8);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B07B0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B0DB0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B12F8);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B1960);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B1BF8);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B1ED0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B2200);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B2594);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B2984);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B2DE0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B3330);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B3840);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B3E50);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B4094);

void func_801B40C8(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801F10F4;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801B4118(s32 arg0, s32 arg1) {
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

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B4210);

void func_801B50F0(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801B4210_arg0 *task;

    task = func_800B2A84(&D_801EE660, func_801B4210);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801F10F4 = 1;
}

static void func_801B5160(s32 (*arg0)(D_801EE660_Node *)) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B518C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B51BC);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B51F0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B52A8);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B5374);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B5454);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B55F4);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B5694);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B5848);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B58E4);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B5DF4);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B6208);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B6414);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B6570);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B6748);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B68F4);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B6B24);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B6FC4);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B70E0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B7184);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B732C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B7374);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B74D8);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B753C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B76CC);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B772C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B7924);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B7A38);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B7D40);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B7F88);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8170);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8418);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8624);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8680);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8964);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8A24);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8BC0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8C54);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8DFC);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8E90);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B931C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B94B0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B966C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B96A8);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B9B68);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B9D0C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B9D64);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B9FC8);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801BA01C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801BA4B0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801BA574);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801BA5CC);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801BAD00);
