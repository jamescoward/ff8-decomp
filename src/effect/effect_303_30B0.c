#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object1.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "effect/effect_303_30B0.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A5690_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A5738_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s32 unk20[70];
} func_801A5850_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A5F90_arg0;

extern BattleSpriteAnim D_801A630C;
extern BattleSpriteAnim D_801A641C;
extern EffectPoseModel D_801A74C0;
extern u8 D_801A906C[];
extern EffectAnimSet *D_801A91F0;
extern BattleEffectSlot *D_801A91F4;
extern BattleEffectSlot *D_801A91F8;
extern func_800B2A84_List D_801A91FC;
extern func_800B2A84_List D_801A921C;
extern func_801A5F90_arg0 D_801A924C;
extern void *D_801A9260;
extern s32 D_801A9264;
extern u8 *D_801A92A0;
extern u8 D_801A92A8[];

s32 func_801A5850(func_801A5850_arg0 *arg0);
s32 func_801A5F90(func_801A5F90_arg0 *arg0);

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801A92A4_Struct_Unk8;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 pad5[0x3];
    /** 0x8 */ D_801A92A4_Struct_Unk8 unk8[1];
} D_801A92A4_Struct;

extern D_801A92A4_Struct *D_801A92A4;

s32 func_801A30B0(void);
void func_801A40BC(s32 arg0);
static void func_801A41C4(void);

s32 func_801A30B0(void) {
    // The match needs the multiplication by 125 written out.
    return D_801A9264 = (D_801A9264 * 128 - D_801A9264 - D_801A9264 - D_801A9264 + 14) & 0x7FFF;
}

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A30DC);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3174);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3484);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3810);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3AB8);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A3E90);

void func_801A4084(D_801A92A4_Struct *arg0) {
    D_801A92A4 = arg0;
    arg0->unk0 = 0;
    D_801A92A4->unk1 = 0;
    D_801A92A4->unk3 = D_801A92A4->unk4 = 0;
    D_801A92A4->unk2 = 1;
}

void func_801A40BC(s32 arg0) {
    D_801A92A4_Struct_Unk8 *entry = &D_801A92A4->unk8[D_801A92A4->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801A92A4->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801A92A4->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801A92A4->unk2);
        D_801A92A4->unk1 = entry->unk0 - 3;
    } else {
        D_801A92A4->unk1 = 0;
    }
    D_801A92A4->unk4++;
    D_801A92A4->unk0 = 0;
}

void func_801A418C(s16 arg0, u8 *arg1, s16 arg2) {
    D_801A92A4_Struct *list = D_801A92A4;
    D_801A92A4_Struct_Unk8 *entry = &list->unk8[list->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

static void func_801A41C4(void) {
    D_801A92A4_Struct_Unk8 *entry;

    if (D_801A92A4->unk0 != 0) {
        return;
    }
    if (D_801A92A4->unk4 < D_801A92A4->unk3) {
        entry = &D_801A92A4->unk8[D_801A92A4->unk4];
        if (D_801A92A4->unk1 != 0) {
            D_801A92A4->unk1--;
        } else {
            func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A40BC);
            D_801A92A4->unk0 = 1;
        }
    } else if (D_801A92A4->unk1 != 0) {
        D_801A92A4->unk1--;
    }
}

s32 func_801A4270(void) {
    if (D_801A92A4->unk3 != D_801A92A4->unk4 || D_801A92A4->unk0 != 0 || D_801A92A4->unk2 == 0 || D_801A92A4->unk1 != 0) {
        func_801A41C4();
        return 1;
    }
    D_801A92A4->unk3 = D_801A92A4->unk4 = 0;
    D_801A92A4->unk2 = 1;
    return 0;
}

static s32 func_801A42F8(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801A92A4->unk4 && D_801A92A4->unk2 != 0 && D_801A92A4->unk1 == 0) || arg0 + 1 < D_801A92A4->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A41C4();
    }
    return ready;
}

static s32 func_801A438C(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801A92A4->unk4 && D_801A92A4->unk2 != 0 && D_801A92A4->unk1 == 0) || arg0 + 1 < D_801A92A4->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A41C4();
    }
    return ready;
}

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A4420);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A4FDC);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A518C);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A530C);

void func_801A559C(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801A91F4->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801A91F4->unk060);
    CompMatrix(&D_801A91F4->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

s32 func_801A5690(func_801A5690_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 3072, -768);
    head = &D_801A9260;
    prim->anim = &D_801A641C;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 12 ? 2 : 0;
}

s32 func_801A5738(func_801A5738_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 3072, -768);
    head = &D_801A9260;
    prim->anim = &D_801A630C;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    if (arg0->unkC.pad >= 10) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5850);

void func_801A5AA8(SVECTOR *arg0, s32 arg1, s16 arg2) {
    func_801A5850_arg0 *task = func_800B2A84(&D_801A921C, func_801A5850);

    effectPoseInit(&D_801A74C0, task->unk20, sizeof(task->unk20));
    task->unkC = arg1;
    task->unk10 = D_801A91F4->pos;
    task->unk10.pad = arg2;
    task->unk18 = *arg0;
}

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5B68);

INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A5F90);

func_800B2A84_List *func_801A61D8(EffectAnimSet *arg0) {
    func_801A5F90_arg0 *task;

    func_800BB084(D_801A92A8);
    D_801A92A0 = D_801A92A8;
    D_801A91F0 = arg0;
    D_801A91F4 = &D_800EF2D0[arg0->slot];
    D_801A91F8 = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    D_801A91F8->pos = D_801A91F4->pos;
    func_800C2AB0(D_801A91F8, 13);
    func_800BCA3C(&D_801A91F8->unk060, &D_801A91F8->unk060.unk00C);
    func_800B2A00(&D_801A91FC, &D_801A924C, sizeof(D_801A924C), 1);
    task = func_800B2A84(&D_801A91FC, func_801A5F90);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A906C);
    return &D_801A91FC;
}
