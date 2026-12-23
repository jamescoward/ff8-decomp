/**
 * @file effect_338_2FF8.c
 * @brief Friendship (MoombaMoomba)
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "psxsdk/libc.h"
#include "effect/effect_338_2FF8.h"
#include "battle/bc_object1.h"

void func_801A3234(s32 arg0);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4F90_arg0;

extern u8 D_801AA218[];
extern s32 D_801B0178;
extern EffectAnimSet *D_801B017C;
extern BattleEffectSlot *D_801B0180;
extern BattleEffectSlot *D_801B0184;
extern func_800B2A84_List D_801B01BC;
extern func_801A4F90_arg0 D_801B01CC;
extern u8 *D_801B023C;
extern u8 D_801B0244[];
extern u8 D_801B4464[];
extern u8 D_801D5484[];

s32 func_801A4F90(func_801A4F90_arg0 *arg0);

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801B0240_Struct_Unk8;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 pad5[0x3];
    /** 0x8 */ D_801B0240_Struct_Unk8 unk8[1];
} D_801B0240_Struct;

extern D_801B0240_Struct *D_801B0240;

void func_801A333C(void);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A2FF8);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3074);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A30A4);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3104);

void func_801A31FC(D_801B0240_Struct *arg0) {
    D_801B0240 = arg0;
    arg0->unk0 = 0;
    D_801B0240->unk1 = 0;
    D_801B0240->unk3 = D_801B0240->unk4 = 0;
    D_801B0240->unk2 = 1;
}

void func_801A3234(s32 arg0) {
    D_801B0240_Struct_Unk8 *entry = &D_801B0240->unk8[D_801B0240->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B0240->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B0240->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B0240->unk2);
        D_801B0240->unk1 = entry->unk0 - 3;
    } else {
        D_801B0240->unk1 = 0;
    }
    D_801B0240->unk4++;
    D_801B0240->unk0 = 0;
}

void func_801A3304(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B0240_Struct *list = D_801B0240;
    D_801B0240_Struct_Unk8 *entry = &list->unk8[list->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A333C(void) {
    D_801B0240_Struct_Unk8 *entry;

    if (D_801B0240->unk0 != 0) {
        return;
    }
    if (D_801B0240->unk4 < D_801B0240->unk3) {
        entry = &D_801B0240->unk8[D_801B0240->unk4];
        if (D_801B0240->unk1 != 0) {
            D_801B0240->unk1--;
        } else {
            func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A3234);
            D_801B0240->unk0 = 1;
        }
    } else if (D_801B0240->unk1 != 0) {
        D_801B0240->unk1--;
    }
}

s32 func_801A33E8(void) {
    if (D_801B0240->unk3 != D_801B0240->unk4 || D_801B0240->unk0 != 0 || D_801B0240->unk2 == 0 || D_801B0240->unk1 != 0) {
        func_801A333C();
        return 1;
    }
    D_801B0240->unk3 = D_801B0240->unk4 = 0;
    D_801B0240->unk2 = 1;
    return 0;
}

static s32 func_801A3470(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B0240->unk4 && D_801B0240->unk2 != 0 && D_801B0240->unk1 == 0) || arg0 + 1 < D_801B0240->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A333C();
    }
    return ready;
}

static s32 func_801A3504(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B0240->unk4 && D_801B0240->unk2 != 0 && D_801B0240->unk1 == 0) || arg0 + 1 < D_801B0240->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A333C();
    }
    return ready;
}

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3598);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A368C);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3780);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A37B0);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3C28);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3E00);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3E80);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A3F30);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A40DC);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A4188);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A4344);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A43D4);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A4480);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A45CC);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A4D6C);

INCLUDE_ASM("asm/ovl/effect_338/nonmatchings/effect_338_2FF8", func_801A4F90);

func_800B2A84_List *func_801A5294(EffectAnimSet *arg0) {
    func_801A4F90_arg0 *task;

    D_801B0178 = rand();
    func_800BB084(D_801B0244);
    func_800BB084(D_801B4464);
    func_800BB084(D_801D5484);
    D_801B023C = D_801B0244;
    D_801B017C = arg0;
    D_801B0180 = &D_800EF2D0[arg0->slot];
    D_801B0184 = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    func_800B2A00(&D_801B01BC, &D_801B01CC, sizeof(D_801B01CC), 1);
    task = func_800B2A84(&D_801B01BC, func_801A4F90);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AA218);
    return &D_801B01BC;
}
