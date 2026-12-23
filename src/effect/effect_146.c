/**
 * @file effect_146.c
 * @brief Tornado
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "effect/effect_146.h"

#define D_801CBECC_COUNT 2
#define D_801CBEFC_COUNT 100

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} func_801A5440_arg0;

#define FUNC_801A5440_ARG0_UNKC_FLAG_1 0x1

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[0x22 - 0x18];
    /** 0x22 */ s16 unk22;
} func_801A4EA4_arg0;

extern u8 D_801A54B0[];
extern u8 D_801A5838[];
extern EffectAnimSet *D_801CBEBC;
extern s32 D_801CBEC0;
extern s32 D_801CBEC4;
extern func_801A5440_arg0 D_801CBECC[D_801CBECC_COUNT];
extern func_800B2A84_List D_801CBEEC;
extern func_801A4EA4_arg0 D_801CBEFC[D_801CBEFC_COUNT];
extern func_800B2A84_List D_801CCD0C;
extern u8 D_801CCD1C[2][0x8000];
extern u8 *D_801DCD1C;
extern s32 D_801DCD20;

s32 func_801A4EA4(func_801A4EA4_arg0 *arg0);
static s32 func_801A5440(func_801A5440_arg0 *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    func_801A5440_arg0 *root;
    func_801A4EA4_arg0 *task;

    D_801CBEBC = arg0;
    D_801CBEC0 = arg0->anims->parts->half[0].unk0;
    D_801CBEC4 = arg0->slot;
    func_800B2A00(&D_801CBEEC, D_801CBECC, sizeof(D_801CBECC[0]), D_801CBECC_COUNT);
    root = func_800B2A84(&D_801CBEEC, func_801A5440);
    root->unkC = 0;
    func_800B2A00(&D_801CCD0C, D_801CBEFC, sizeof(D_801CBEFC[0]), D_801CBEFC_COUNT);
    task = func_800B2A84(&D_801CCD0C, func_801A4EA4);
    task->unkC = 0;
    task->unkE = 0;
    func_800C3BE0(D_801A54B0);
    func_800BB084(D_801A5838);
    return &D_801CBEEC;
}

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A00DC);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A041C);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A0774);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A0878);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A0CC0);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A1144);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A122C);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A140C);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A14B0);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A187C);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A2144);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A2468);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A2520);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A2890);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A2C98);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A3060);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A3370);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A382C);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A3944);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A3BF0);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A3F80);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A4258);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A4314);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A4548);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A4CB4);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A4D10);

INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A4EA4);

static s32 func_801A5440(func_801A5440_arg0 *arg0) {
    s32 done;

    D_801DCD20 = arg0->unkC & FUNC_801A5440_ARG0_UNKC_FLAG_1;
    D_801DCD1C = D_801DCD20 ? D_801CCD1C[1] : D_801CCD1C[0];
    done = func_800B2B68(&D_801CCD0C) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
