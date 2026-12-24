/**
 * @file effect_089_37B4.c
 * @brief Wishing Star
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_089_37B4.h"
#include "battle/bc_object1.h"

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A3C5C_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_801A3B50_arg2;

void func_801A37EC(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801C8410_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801C8410_Entry unk8[0];
} D_801C8410_Struct;

extern D_801C8410_Struct *D_801C8410;

void func_801A38F4(void);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A37B4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A37EC);

void func_801A38BC(s16 arg0, u8 *arg1, s16 arg2) {
    D_801C8410_Struct *queue = D_801C8410;
    D_801C8410_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A38F4(void) {
    D_801C8410_Entry *entry;

    if (D_801C8410->unk0 == 0) {
        if (D_801C8410->unk4 < D_801C8410->unk3) {
            entry = &D_801C8410->unk8[D_801C8410->unk4];
            if (D_801C8410->unk1 != 0) {
                D_801C8410->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A37EC);
                D_801C8410->unk0 = 1;
            }
        } else if (D_801C8410->unk1 != 0) {
            D_801C8410->unk1--;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A39A0);

s32 func_801A3A28(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C8410->unk4 && D_801C8410->unk2 != 0 && D_801C8410->unk1 == 0) || arg0 + 1 < D_801C8410->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A38F4();
    }
    return passed;
}

s32 func_801A3ABC(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C8410->unk4 && D_801C8410->unk2 != 0 && D_801C8410->unk1 == 0) || arg0 + 1 < D_801C8410->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A38F4();
    }
    return passed;
}

static void func_801A3B50(BattleEffectSlot *arg0, EffectMesh *arg1, func_801A3B50_arg2 *arg2) {
    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk07C = -1;
    arg0->unk08C = NULL;
    arg0->unk078 = NULL;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = arg1;
    arg0->unk060.unk00C.unk0.bytes[1] = 0;
    arg0->unk028.word = 0x808080;
    arg1->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    arg1->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    arg1->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk00C.u = (u16 *)((u8 *)arg2 + arg2->unk10);
}

static void func_801A3BCC(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_801A3BFC(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static s32 func_801A3C5C(BattleEffectSlot *arg0, func_800BB368_out *arg1, u32 arg2, s32 arg3) {
    struct EffectAttachment *attachment;
    func_801A3C5C_work *work = func_800B3698(sizeof(func_801A3C5C_work));

    attachment = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attachment, &work->unk0);
    work->unk20.unk04 = arg1;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;

    *(s32 *)&work->unk20.unk1C.cv = arg0->unk028.word;
    *(u32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk10 = arg3;

    arg2 = func_800BB1B4(attachment->mesh, &work->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A3C5C_work));
    return arg2;
}

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3D54);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3D8C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3DCC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3E2C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3E68);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3EC0);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3F9C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4248);

static void func_801A4494(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A451C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4608);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4748);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A486C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A49C0);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4A40);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4AFC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4BCC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4C04);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5080);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5100);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5334);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A536C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A57E4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A59BC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5A3C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5AEC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5E24);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5EC0);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5F8C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6188);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6314);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6860);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6918);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6AA4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6BF8);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A72C4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A73A4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A78D8);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A79A0);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A7C88);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A93E8);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A9A00);
