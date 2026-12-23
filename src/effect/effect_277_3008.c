/**
 * @file effect_277_3008.c
 * @brief Funguar Laser
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_277_3008.h"
#include "effect/effect_277_20E0.h"

extern BattleSpriteAnim D_801A40A8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A3360_arg0;

extern BattleSpriteAnim D_801A42B8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3240_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3D00_arg0;

extern u8 D_801AB74C[];
extern func_800B2A84_List D_801ABA8C;
extern u8 D_801ABA9C[];
extern EffectAnimSet *D_801D46BC;
extern BattleEffectSlot *D_801D46C0;
extern func_801A3D00_arg0 D_801D46CC;
extern u8 *D_801D46E4;

s32 func_801A3D00(func_801A3D00_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A3008);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A30E4);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A31D8);

s32 func_801A3240(func_801A3240_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 3072, -768);
    head = &D_801D46E0;
    prim->anim = &D_801A42B8;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    if (arg0->unkC.pad >= 16) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    if (arg0->unkC.pad < 12) {
        arg0->unk14.vx += arg0->unk1C.vx;
        arg0->unk14.vy += arg0->unk1C.vy;
        arg0->unk14.vz += arg0->unk1C.vz;
    }
    return 0;
}

s32 func_801A3360(func_801A3360_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 2800, -1024);
    head = &D_801D46E0;
    prim->anim = &D_801A40A8;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A3408);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A3584);

INCLUDE_ASM("asm/ovl/effect_277/nonmatchings/effect_277_3008", func_801A3D00);

func_800B2A84_List *func_801A3FD8(EffectAnimSet *arg0) {
    func_801A3D00_arg0 *task;

    func_800BB084(D_801ABA9C);
    D_801D46E4 = D_801ABA9C;
    D_801D46BC = arg0;
    D_801D46C0 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801ABA8C, &D_801D46CC, sizeof(D_801D46CC), 1);
    task = func_800B2A84(&D_801ABA8C, func_801A3D00);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AB74C);
    return &D_801ABA8C;
}
