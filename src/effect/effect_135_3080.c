/**
 * @file effect_135_3080.c
 * @brief Reflect Beam
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_135_3080.h"
#include "effect/effect_135_20E0.h"

extern BattleSpriteAnim D_801A45D4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A3080_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3F78_arg0;

extern u8 D_801AC198[];
extern func_800B2A84_List D_801AC2F4;
extern u8 D_801AC32C[];
extern EffectAnimSet *D_801DF290;
extern BattleEffectSlot *D_801DF294;
extern func_801A3F78_arg0 D_801DF2A0;
extern u8 *D_801DF2B8;

s32 func_801A3F78(func_801A3F78_arg0 *arg0);

s32 func_801A3080(func_801A3080_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 6000, -1024);
    head = &D_801DF2B4;
    prim->anim = &D_801A45D4;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A3128);

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A31D0);

void func_801A32D8(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801DF290->anims->unk010; i++) {
        if (D_801DF290->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801DF290->anims->parts[i]);
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A33A8);

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A3624);

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A3AB0);

INCLUDE_ASM("asm/ovl/effect_135/nonmatchings/effect_135_3080", func_801A3F78);

func_800B2A84_List *func_801A434C(EffectAnimSet *arg0) {
    func_801A3F78_arg0 *task;

    func_800BB084(D_801AC32C);
    D_801DF2B8 = D_801AC32C;
    D_801DF290 = arg0;
    D_801DF294 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AC2F4, &D_801DF2A0, sizeof(D_801DF2A0), 1);
    task = func_800B2A84(&D_801AC2F4, func_801A3F78);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AC198);
    return &D_801AC2F4;
}
