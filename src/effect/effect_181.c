/**
 * @file effect_181.c
 * @brief Kamikaze
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "effect/effect_181.h"

#define D_801A349C_HALF 0xC000
#define D_801CEEF4_COUNT 100
#define D_801CFD24_COUNT 100

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801CFD24_Struct;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u8 pad1E[0x24 - 0x1E];
} func_801A1F68_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} func_801A262C_arg0;

extern u8 D_801A2698[];
extern u8 D_801A349C[];
extern BattleSpriteAnim D_801CBE28;
extern EffectAnimSet *D_801CEEC4;
extern s32 D_801CEEC8;
extern s32 D_801CEECC;
extern func_801A262C_arg0 D_801CEED4[1];
extern func_800B2A84_List D_801CEEE4;
extern func_801A1F68_arg0 D_801CEEF4[D_801CEEF4_COUNT];
extern func_800B2A84_List D_801CFD04;
extern u8 *D_801CFD14;
extern void *D_801CFD18;
extern D_801CFD24_Struct D_801CFD24[D_801CFD24_COUNT];

static s32 func_801A1F68(func_801A1F68_arg0 *arg0);
s32 func_801A2070(func_801A1F68_arg0 *arg0);
s32 func_801A262C(func_801A262C_arg0 *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    func_801A262C_arg0 *root;
    func_801A1F68_arg0 *task;
    s32 i;

    D_801CFD14 = D_801A349C;
    D_801CEEC4 = arg0;
    D_801CEEC8 = arg0->anims->parts->half[0].unk0;
    D_801CEECC = arg0->slot;
    func_800B2A00(&D_801CEEE4, D_801CEED4, sizeof(D_801CEED4[0]), 1);
    root = func_800B2A84(&D_801CEEE4, func_801A262C);
    root->unkC = 0;
    func_800B2A00(&D_801CFD04, D_801CEEF4, sizeof(D_801CEEF4[0]), D_801CEEF4_COUNT);
    task = func_800B2A84(&D_801CFD04, func_801A2070);
    task->unkC = 0;
    task->unkE = 5;
    for (i = 0; i < D_801CFD24_COUNT; i++) {
        D_801CFD24[i].unk0 = 0;
    }
    func_800C3BE0(D_801A2698);
    func_800BB084(D_801A349C);
    return &D_801CEEE4;
}

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A010C);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A0590);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A07DC);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A0984);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A0AA8);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A106C);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A1228);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A13C0);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A1814);

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A1B38);

static s32 func_801A1F68(func_801A1F68_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801CFD18;
    prim->anim = &D_801CBE28;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vx += arg0->unk18;
    arg0->unk10.vz += arg0->unk1A;
    arg0->unk10.vy += 2;
    arg0->unkC++;
    // Masking after the shift is needed for the match.
    return (prim->nextOffset >> 14) & (BATTLE_SPRITE_NEXT_UNK8000 >> 14);
}

INCLUDE_ASM("asm/ovl/effect_181/nonmatchings/effect_181", func_801A2070);

s32 func_801A262C(func_801A262C_arg0 *arg0) {
    s32 done;

    D_801CFD18 = (arg0->unkC & 1) ? D_801CFD14 + D_801A349C_HALF : D_801CFD14;
    done = (func_800B2B68(&D_801CFD04) == 0) ? 2 : 0;
    arg0->unkC++;
    return done;
}
