#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"

extern u8 *D_801A76F8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_8019236C_arg0;

s32 func_8019236C(func_8019236C_arg0 *arg0);

extern s32 D_801A7B8C;

extern func_800B2A84_List D_801A76E8;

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
} D_801A76E8_Node;

extern func_800B2A84_List D_801A7688;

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
} D_801A7688_Node;

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80190000);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80190274);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80190780);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80190D84);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80191414);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80191C34);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80191ECC);

static void func_80191F54(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80191F84);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80191FF8);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801920E8);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801921F0);

void func_80192224(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801A7B8C;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_80192274(s32 arg0, s32 arg1) {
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

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_8019236C);

void func_8019324C(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_8019236C_arg0 *task;

    task = func_800B2A84(&D_801A7688, func_8019236C);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801A7B8C = 1;
}

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801932BC);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801936BC);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80193B70);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80194024);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80194590);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801949CC);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80194EE4);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801953CC);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_8019599C);

static void func_80195BE0(s32 (*arg0)(D_801A7688_Node *)) {
    D_801A7688_Node *task;

    task = func_800B2A84(&D_801A7688, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_80195C0C(s32 (*arg0)(D_801A76E8_Node *)) {
    D_801A76E8_Node *task;

    task = func_800B2A84(&D_801A76E8, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80195C38);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80195C5C);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80195C8C);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80195CC0);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80195E38);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80195F04);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80196044);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80196130);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801961F4);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801964E4);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_8019658C);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801966EC);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80196798);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_8019681C);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80196B08);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80196B44);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80197040);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801971D0);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801973D0);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801975C4);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80197668);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80197888);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80197DB4);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80197FA8);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801983A8);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801989C0);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80198D74);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80198F44);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80198FC0);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80199238);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801993B4);

static s32 func_80199540(D_801A7688_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A76F8 + 0x11000, (u8 *)&arg0->unkE);
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801995A4);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80199A6C);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80199B90);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_8019A2A8);
