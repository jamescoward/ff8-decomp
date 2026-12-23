/**
 * @file effect_109_3028.c
 * @brief Dispel
 */
#include "common.h"
#include "effect/effect_109_3028.h"
#include "effect/lib/fill.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ BattleSpriteAnim *unk18;
} func_801A3028_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A345C_arg0;

extern u8 D_801A6824[];
extern func_800B2A84_List D_801A71BC;
extern u8 D_801A71CC[];
extern EffectAnimSet *D_801C7FF0;
extern func_801A345C_arg0 D_801C7FFC;
extern u8 *D_801C8010;

s32 func_801A3028(func_801A3028_arg0 *arg0);
s32 func_801A345C(func_801A345C_arg0 *arg0);

s32 func_801A3028(func_801A3028_arg0 *arg0) {
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -0x800);
    prim->anim = arg0->unk18;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801C7FEC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C7FEC);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return arg0->unkC < arg0->unkE ? 0 : 2;
}

INCLUDE_ASM("asm/ovl/effect_109/nonmatchings/effect_109_3028", func_801A30D4);

INCLUDE_ASM("asm/ovl/effect_109/nonmatchings/effect_109_3028", func_801A345C);

func_800B2A84_List *func_801A36D8(EffectAnimSet *arg0) {
    func_801A345C_arg0 *task;

    D_801C8010 = D_801A71CC;
    D_801C7FF0 = arg0;
    func_800B2A00(&D_801A71BC, &D_801C7FFC, sizeof(func_801A345C_arg0), 1);
    task = func_800B2A84(&D_801A71BC, func_801A345C);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A345C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A6824);
        func_800BB084(D_801A71CC);
    }
    return &D_801A71BC;
}
