/**
 * @file effect_145.c
 * @brief Sleep
 */
#include "common.h"
#include "battle.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u16 unkC;
} func_801A32DC_arg0;

#define FUNC_801A32DC_ARG0_UNKC_FLAG_1 0x1

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s16 unk20;
} func_801A296C_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
} D_801CDB80_entry;

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ u8 pad2C[0xBC - 0x2C];
    /** 0xBC */ MATRIX unkBC;
} func_801A1440_arg0;

extern u8 *D_800F085C; // bc_object10.h declares battle's own func_801A0000, which clashes with the function here
extern u8 D_801A3358[];
extern u8 D_801A3B94[];
extern BattleSpriteAnim D_801BBFB4;
extern BattleSpriteAnim D_801BC0D8;
extern EffectAnimSet *D_801BCA20;
extern s32 D_801BCA24;
extern s32 D_801BCA28;
extern func_801A32DC_arg0 D_801BCA30;
extern func_800B2A84_List D_801BCA40;
extern func_801A296C_arg0 D_801BCA50[100];
extern func_800B2A84_List D_801BD860;
extern u8 D_801BD870[2][0x8000];
extern void *D_801CD870;
extern D_801CDB80_entry D_801CDB80[40];

s32 func_801A119C(EffectMesh *arg0, func_801A1440_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
s32 func_801A296C(func_801A296C_arg0 *arg0);

static void *func_801A0000(EffectAnimSet *arg0);
static void func_801A1440(func_801A1440_arg0 *arg0, BattleEffectSlot *arg1);
static s32 func_801A15D4(func_801A296C_arg0 *arg0);
static void func_801A31AC(void);
static s32 func_801A32DC(func_801A32DC_arg0 *arg0);

static void *func_801A0000(EffectAnimSet *arg0) {
    func_801A32DC_arg0 *task;
    func_801A296C_arg0 *child;
    s32 i;

    D_801BCA20 = arg0;
    D_801BCA24 = arg0->anims->parts->half[0].unk0;
    D_801BCA28 = arg0->slot;
    func_800B2A00(&D_801BCA40, &D_801BCA30, sizeof(D_801BCA30), 1);
    task = func_800B2A84(&D_801BCA40, func_801A32DC);
    task->unkC = 0;
    func_800B2A00(&D_801BD860, D_801BCA50, sizeof(D_801BCA50[0]), 100);
    child = func_800B2A84(&D_801BD860, func_801A296C);
    child->unkC = 0;
    child->unkE = 0;
    child->unk20 = D_801BCA20->anims->parts->half[0].unk0;
    for (i = 0; i < 40; i++) {
        D_801CDB80[i].unk0 = -1;
    }
    if (!(D_801BCA20->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A3358);
        func_800BB084(D_801A3B94);
    }
    return &D_801BCA40;
}

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A0138);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A0ED0);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A119C);

static void func_801A1440(func_801A1440_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 0x10, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unkBC);
    func_800BD1B4(attach, &arg1->mtx);
    arg0->unk0.unk18 = 320;
    arg0->unk0.unk14 = 0;
    arg0->unk0.unk16 = 0;
    arg0->unk0.unk1A = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk0.unk04 = (func_800BB368_out *)D_800F085C;
    arg0->unk0.unk1C.word = arg1->unk028.word;
    arg0->unk0.unk20 = arg1->unk07C;
    arg0->unk0.unk28 = arg0->unk0.unk29 = arg0->unk0.unk2A = arg1->unk7;
    arg0->unk0.unk10 = D_800FA4FC;
    D_800FA5F0 = func_801A119C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg0->unkBC);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &arg0->unk0, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(attach);
    }
}

static s32 func_801A15D4(func_801A296C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk20, -(arg0->unk20 >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801CD870;
    prim->anim = &D_801BBFB4;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk10.vx += arg0->unk18.vx;
        arg0->unk18.vx -= arg0->unk18.vx >> 5;
        arg0->unk10.vy += arg0->unk18.vy;
        arg0->unk18.vy -= arg0->unk18.vy >> 5;
        arg0->unk10.vz += arg0->unk18.vz;
        arg0->unk18.vz -= arg0->unk18.vz >> 5;
        arg0->unk20 -= 48;
        return ++arg0->unkC > 8 ? 2 : 0;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A174C);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A1FCC);

INCLUDE_ASM("asm/ovl/effect_145/nonmatchings/effect_145", func_801A296C);

static void func_801A31AC(void) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));
    s32 i;

    prim->anim = &D_801BC0D8;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE;
    for (i = 0; i < 40; i++) {
        if (D_801CDB80[i].unk0 >= 0) {
            prim->frame = D_801CDB80[i].unk0;
            prim->angle = D_801CDB80[i].unk4.pad * 4;
            func_800C96E4(&D_801CDB80[i].unk4, D_801CDB80[i].unk2, -(D_801CDB80[i].unk2 >> 3));
            D_801CD870 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CD870);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CDB80[i].unk0++;
                if (D_801CDB80[i].unk0 >= 16) {
                    D_801CDB80[i].unk0 = -1;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static s32 func_801A32DC(func_801A32DC_arg0 *arg0) {
    s32 running;

    D_801CD870 = (arg0->unkC & FUNC_801A32DC_ARG0_UNKC_FLAG_1) ? D_801BD870[1] : D_801BD870[0];
    running = func_800B2B68(&D_801BD860);
    func_801A31AC();
    arg0->unkC++;
    return running == 0 ? 2 : 0;
}
