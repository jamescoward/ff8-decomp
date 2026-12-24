/**
 * @file effect_011_0D38.c
 * @brief Storm Breath
 */
#include "common.h"
#include "effect/effect_011_0D38.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ u8 padC[0x34 - 0xC];
    /** 0x034 */ SVECTOR unk34;
    /** 0x03C */ u8 pad3C[0x504 - 0x3C];
} func_801A2688_arg0;

typedef struct {
    /** 0x0000 */ u8 pad0[0x1614];
    /** 0x1614 */ func_801A2688_arg0 unk1614;
    /** 0x1B18 */ u8 pad1B18[0x26B8 - 0x1B18];
    /** 0x26B8 */ u8 unk26B8[2][0x10000];
} D_801A9F44_data;

extern D_801A9F44_data *D_801D2FD0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3510_arg0;

extern func_801A3510_arg0 D_801D2FB8;

extern BattleEffectSlot *D_801D2FAC;

extern EffectAnimSet *D_801D2FA8;

extern D_801A9F44_data D_801A9F44;

extern func_800B2A84_List D_801A9F34;

extern u8 D_801A9D6C[];

s32 func_801A3510(func_801A3510_arg0 *arg0);

extern void *D_801D2FCC;

extern BattleSpriteAnim D_801A64E8;

extern BattleSpriteAnim D_801A6724;

extern BattleSpriteAnim D_801A6868;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A227C_arg0;

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A0D38);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A0F8C);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A1000);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A1074);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A154C);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A1A8C);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A1B14);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A1C8C);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A1D8C);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A1E24);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A1EB0);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A2090);

s32 func_801A227C(func_801A227C_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D2FCC;
    prim->anim = &D_801A64E8;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC > 12 ? 2 : 0;
}

s32 func_801A2360(func_801A227C_arg0 *arg0) {
    SVECTOR pos;
    void **head;
    BattleSpritePrim *prim;
    s32 weight;
    s32 rest;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    weight = (arg0->unkC << 12) / 12;
    rest = ONE - weight;
    gte_lddp(weight);
    gte_ldsv(&D_801D2FD0->unk1614.unk34);
    gte_gpf1();
    gte_lddp(rest);
    gte_ldsv(&arg0->unk10);
    gte_gpl1();
    gte_stsv(&pos);
    func_800C96E4(&pos, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D2FCC;
    prim->anim = &D_801A6868;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return arg0->unkC > 11 ? 2 : 0;
}

s32 func_801A24C0(func_801A227C_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D2FCC;
    prim->anim = &D_801A6724;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC > 11 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A25A4);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A2688);

INCLUDE_ASM("asm/ovl/effect_011/nonmatchings/effect_011_0D38", func_801A3510);

func_800B2A84_List *func_801A3938(EffectAnimSet *arg0) {
    func_801A3510_arg0 *task;

    func_800BB084(&D_801A9F44);
    D_801D2FD0 = &D_801A9F44;
    D_801D2FA8 = arg0;
    D_801D2FAC = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A9F34, &D_801D2FB8, sizeof(D_801D2FB8), 1);
    task = func_800B2A84(&D_801A9F34, func_801A3510);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A9D6C);
    return &D_801A9F34;
}
