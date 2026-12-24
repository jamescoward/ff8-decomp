#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "effect/effect_301_20E0.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "battle/bc_object11.h"
#include "battle/bc_object14.h"
#include "effect/effect_301_2E38.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A48B4_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ s8 unk16;
    /** 0x17 */ s8 unk17;
} func_801A4320_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ s8 unk16;
    /** 0x17 */ s8 unk17;
    /** 0x18 */ s8 unk18;
    /** 0x19 */ s8 unk19;
    /** 0x1A */ s8 unk1A;
    /** 0x1B */ s8 unk1B;
} func_801A4188_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
} func_801A3258_arg1;

typedef struct {
    /** 0x000 */ u8 pad0[0xAC];
    /** 0x0AC */ func_801A3258_arg1 unkAC[128];
    /** 0x4AC */ u8 unk4AC[0x960];
    /** 0xE0C */ func_801A3258_arg1 *unkE0C;
} D_801A6F88_Struct;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ u8 pad1C[0x50];
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u32 *unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
} func_801A3CE0_arg1;

extern func_800B2A84_List D_801A6F14;
extern func_800B2A84_List D_801A6F24;
extern s16 *D_801A6F84;

extern BattleSpriteAnim D_801A61A0;
extern u8 D_801A6BE4[];
extern EffectAnimSet *D_801A6F0C;
extern BattleEffectSlot *D_801A6F10;
extern func_800B2A84_List D_801A6F44;
extern func_801A48B4_arg0 D_801A6F54;
extern s32 D_801A6F6C;
extern s32 D_801A6F70;
extern s32 D_801A6F74;
extern s32 D_801A6F78;
extern D_801A6F88_Struct *D_801A6F80;
extern D_801A6F88_Struct D_801A6F88;

void func_801A3258(BattleSpritePrim *arg0, func_801A3258_arg1 *arg1);
s32 func_801A3CE0(EffectMesh *arg0, func_801A3CE0_arg1 *arg1, s32 arg2);
s32 func_801A4188(func_801A4188_arg0 *arg0);
s32 func_801A4320(func_801A4320_arg0 *arg0);
s32 func_801A48B4(func_801A48B4_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A2E38);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A3258);

void func_801A33A0(D_801A6F88_Struct *arg0) {
    BattleSpritePrim *work;
    func_801A3258_arg1 *entry;
    s32 i;

    work = func_800B3698(sizeof(BattleSpritePrim));
    entry = arg0->unkAC;
    work->mtx.m[0][1] = work->mtx.m[0][2] = work->mtx.m[1][0] = work->mtx.m[1][2] = work->mtx.m[2][0] = work->mtx.m[2][1] = 0;
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    // The match needs the count to go down.
    for (i = 128; i != 0; entry++, i--) {
        if (entry->unk6 != 0) {
            func_801A3258(work, entry);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

#ifdef NON_MATCHING
void func_801A343C(s16 arg0, s16 arg1, s16 arg2) {
    D_801A6F88_Struct *base = D_801A6F80;
    func_801A3258_arg1 *entry = base->unkE0C;
    func_801A3258_arg1 *next;
    u8 index = base->unk4AC[arg2];
    s32 i;

    if (index != 0xFF) {
        entry = &base->unkAC[index];
        goto fill;
    }
    if (entry->unk6 == 0) {
found:
        next = entry + 1;
        if (entry >= &base->unkAC[127]) {
            next = base->unkAC;
        }
        base->unkE0C = next;
        entry->unk4 = arg2;
fill:
        entry->unk0 = arg0;
        entry->unk2 = arg1;
        entry->unk6 = 12;
        return;
    }
    // The match needs the count to go down.
    for (entry = base->unkAC, i = 128; i != 0; i--, entry++) {
        if (entry->unk6 == 0) {
            goto found;
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A343C);
#endif

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A34DC);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A3CE0);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A3E90);

#ifdef NON_MATCHING
void func_801A4094(BattleEffectSlot *arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801A3CE0_arg1 *work;
    struct EffectAttachment *attach;

    work = func_800B3698(sizeof(func_801A3CE0_arg1));
    attach = &arg0->unk060;
    work->unk6C = arg2;
    work->unk70 = arg1;
    work->unk74 = arg0->mtx.t[2] - 800;
    work->unk4 = arg3;
    func_800BD1B4(attach, &arg0->mtx);
    work->unkC = 0;
    work->unkE = 0;
    work->unk10 = 320;
    work->unk12 = 216;
    work->unk14 = arg0->unk028.word;
    work->unk18 = arg0->unk07C;
    work->unk7C = D_800FA5E8->ot;
    work->unk80 = 0;
    D_800FA5F0 = func_801A3CE0(attach->mesh, work, D_800FA5F0);
    func_800BC420(attach);
    func_800B36B8(sizeof(func_801A3CE0_arg1));
}
#else
INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A4094);
#endif

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A4188);

s32 func_801A4320(func_801A4320_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 0x1000, -0x400);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801A6F68;
    prim->anim = &D_801A61A0;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk15;
    arg0->unkC.vz += arg0->unk16;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

void func_801A440C(void) {
    func_801A4188_arg0 *part;
    s32 count = *D_801A6F84++;

    while (--count != -1) {
        part = func_800B2A84(&D_801A6F24, func_801A4188);
        part->unkC.vx = *D_801A6F84++ + D_801A6F10->mtx.t[0];
        part->unkC.vy = *D_801A6F84++ + D_801A6F10->mtx.t[1];
        part->unkC.vz = *D_801A6F84++ + D_801A6F10->mtx.t[2];
        part->unkC.pad = 0;
        part->unk14 = *D_801A6F84++;
        part->unk15 = *D_801A6F84++;
        part->unk16 = *D_801A6F84++;
        part->unk17 = 2;
        part->unk18 = *D_801A6F84++;
        part->unk19 = *D_801A6F84++;
        part->unk1A = *D_801A6F84++;
        part->unk1B = *D_801A6F84++;
    }
}

void func_801A455C(void) {
    func_801A4320_arg0 *part;
    s32 count = *D_801A6F84++;

    while (--count != -1) {
        part = func_800B2A84(&D_801A6F14, func_801A4320);
        part->unkC.vx = *D_801A6F84++ + D_801A6F10->mtx.t[0];
        part->unkC.vy = *D_801A6F84++ + D_801A6F10->mtx.t[1];
        part->unkC.vz = *D_801A6F84++ + D_801A6F10->mtx.t[2];
        part->unkC.pad = 0;
        part->unk14 = *D_801A6F84++;
        part->unk15 = *D_801A6F84++;
        part->unk16 = *D_801A6F84++;
        part->unk17 = 2;
    }
}

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A4660);

INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A48B4);

func_800B2A84_List *func_801A4B2C(EffectAnimSet *arg0) {
    func_801A48B4_arg0 *task;

    func_800BB084(&D_801A6F88);
    D_801A6F80 = &D_801A6F88;
    D_801A6F0C = arg0;
    D_801A6F70 = D_800EF2D0[0].flags;
    D_800EF2D0[0].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_801A6F74 = D_800EF2D0[1].flags;
    D_800EF2D0[1].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_801A6F78 = D_800EF2D0[2].flags;
    D_800EF2D0[2].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_801A6F10 = &D_800EF2D0[arg0->slot];
    D_801A6F6C = D_801A6F10->flags;
    D_801A6F10->flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
    func_800B2A00(&D_801A6F44, &D_801A6F54, sizeof(D_801A6F54), 1);
    task = func_800B2A84(&D_801A6F44, func_801A48B4);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800BD594();
    func_800C3BE0(D_801A6BE4);
    return &D_801A6F44;
}
