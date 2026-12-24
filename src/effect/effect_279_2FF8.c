/**
 * @file effect_279_2FF8.c
 * @brief Mega Spark
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "psxsdk/libc.h"
#include "effect/effect_279_2FF8.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_279_20E0.h"

extern BattleSpriteAnim D_801A58F8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A2FF8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A54C0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ MATRIX unkC;
    /** 0x2C */ s32 unk2C[1];
} func_801A309C_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u8 pad8[0x6];
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x10];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s32 unk24;
} func_801A3108_entry;

typedef struct {
    /** 0x0000 */ u8 pad0[0x3E68];
    /** 0x3E68 */ func_801A3108_entry unk3E68[384];
    /** 0x7A68 */ func_801A3108_entry *unk7A68;
    /** 0x7A6C */ SVECTOR unk7A6C[1];
} D_801B198C_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s8 unkC;
    /** 0x0D */ s8 unkD;
    /** 0x0E */ s8 unkE;
    /** 0x0F */ s8 unkF;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ DVECTOR unk20[8];
} func_801A46F0_arg0;

extern func_800B2A84_List D_801AC558;
extern u8 D_801AC1EC[];
extern EffectAnimSet *D_801AC510;
extern BattleEffectSlot *D_801AC514;
extern func_800B2A84_List D_801AC578;
extern func_801A54C0_arg0 D_801AC588;
extern s32 D_801AC5A0;
extern D_801B198C_Struct *D_801AC5A4;
extern D_801B198C_Struct D_801B198C;

s32 func_801A46F0(func_801A46F0_arg0 *arg0);
s32 func_801A54C0(func_801A54C0_arg0 *arg0);
func_801A3108_entry *func_801A3548(SVECTOR *arg0);

s32 func_801A2FF8(func_801A2FF8_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 2048, -512);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801AC59C;
    prim->anim = &D_801A58F8;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 8 ? 2 : 0;
}

s32 func_801A309C(func_801A309C_arg0 *arg0) {
    func_801A2274_arg2 req;

    CompMatrix(&D_800F02C8, &arg0->unkC, &req.unk0);
    req.unk20 = -0x80;
    req.unk24 = D_801AC5A4->unk7A6C;
    return effectPoseWalk(arg0->unk2C, func_801A2274, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

void func_801A3108(void) {
    func_801A3108_entry *entry;
    s32 i;

    // The match needs the count to go down.
    for (i = 384, entry = D_801AC5A4->unk3E68; i != 0; i--, entry++) {
        entry->unk0.pad = -1;
    }
    D_801AC5A4->unk7A68 = NULL;
}

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A313C);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A334C);

func_801A3108_entry *func_801A3548(SVECTOR *arg0) {
    func_801A3108_entry *entry;
    s32 i;

    if (D_801AC5A4->unk7A68 != NULL) {
        entry = D_801AC5A4->unk7A68;
        D_801AC5A4->unk7A68 = NULL;
        goto found;
    }
    entry = D_801AC5A4->unk3E68;
    // The match needs the count to go down.
    for (i = 384; i != 0; i--, entry++) {
        if (entry->unk0.pad == -1) {
            goto found;
        }
    }
    return NULL;

found:
    entry->unk0 = *arg0;
    entry->unkE = 2;
    entry->unk20 = 0x200;
    entry->unk22 = 0x300;
    entry->unk24 = 0;
    return entry;
}

s32 func_801A35E4(void) {

    return D_801AC5A0 = (D_801AC5A0 * 128 - D_801AC5A0 - D_801AC5A0 - D_801AC5A0 + 14) & 0x7FFF;
}

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A3610);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A3D24);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A3EC4);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A40D4);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A431C);

s32 func_801A46C4(void) {

    return D_801AC5A0 = (D_801AC5A0 * 128 - D_801AC5A0 - D_801AC5A0 - D_801AC5A0 + 14) & 0x7FFF;
}

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A46F0);

s32 func_801A4D84(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_801A46F0_arg0 *task;
    DVECTOR *point;
    s32 i;

    task = func_800B2A84(&D_801AC558, func_801A46F0);
    if (task != NULL) {
        task->unkC = 0;
        task->unkE = arg4;
        task->unkF = arg5;
        task->unkD = arg3;
        task->unk10 = *arg2;
        task->unk18 = arg1;
        task->unk1C = arg0;
        for (point = task->unk20, i = 0; i < 8; i++, point++) {
            point->vx = 0x80;
            point->vy = 0;
        }
    }
    return 1;
}

void func_801A4E58(SVECTOR *arg0, VECTOR *arg1) {
    s32 index = arg0->pad;
    EffectJoint *joints = D_801AC514->unk060.mesh->skeleton->joints;
    MATRIX *mtx = &joints[index].mtx;

    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A4EE8);

INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A54C0);

func_800B2A84_List *func_801A5824(EffectAnimSet *arg0) {
    func_801A54C0_arg0 *task;

    func_800BB084(&D_801B198C);
    D_801AC5A4 = &D_801B198C;
    D_801AC5A0 = rand();
    D_801AC510 = arg0;
    D_801AC514 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AC578, &D_801AC588, sizeof(D_801AC588), 1);
    task = func_800B2A84(&D_801AC578, func_801A54C0);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AC1EC);
    return &D_801AC578;
}
