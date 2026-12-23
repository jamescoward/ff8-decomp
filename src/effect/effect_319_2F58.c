#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_319_2F58.h"
#include "battle/bc_object1.h"

void func_801A2F90(s32 arg0);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 padF;
    /** 0x10 */ s32 unk10;
} func_801A3AC4_arg0;

extern u8 D_801AA22C[];
extern EffectAnimSet *D_801AA3E0;
extern BattleEffectSlot *D_801AA3E4;
extern func_800B2A84_List D_801AA418;
extern func_801A3AC4_arg0 D_801AA428;
extern u8 *D_801AA45C;
extern u8 D_801AA460[];

s32 func_801A3AC4(func_801A3AC4_arg0 *arg0);

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801AA3DC_Struct_Unk8;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 pad5[0x3];
    /** 0x8 */ D_801AA3DC_Struct_Unk8 unk8[1];
} D_801AA3DC_Struct;

extern D_801AA3DC_Struct *D_801AA3DC;

void func_801A3098(void);
static s32 func_801A31CC(s32 arg0);

void func_801A2F58(D_801AA3DC_Struct *arg0) {
    D_801AA3DC = arg0;
    arg0->unk0 = 0;
    D_801AA3DC->unk1 = 0;
    D_801AA3DC->unk3 = D_801AA3DC->unk4 = 0;
    D_801AA3DC->unk2 = 1;
}

void func_801A2F90(s32 arg0) {
    D_801AA3DC_Struct_Unk8 *entry = &D_801AA3DC->unk8[D_801AA3DC->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801AA3DC->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801AA3DC->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801AA3DC->unk2);
        D_801AA3DC->unk1 = entry->unk0 - 3;
    } else {
        D_801AA3DC->unk1 = 0;
    }
    D_801AA3DC->unk4++;
    D_801AA3DC->unk0 = 0;
}

void func_801A3060(s16 arg0, u8 *arg1, s16 arg2) {
    D_801AA3DC_Struct *list = D_801AA3DC;
    D_801AA3DC_Struct_Unk8 *entry = &list->unk8[list->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A3098(void) {
    D_801AA3DC_Struct_Unk8 *entry;

    if (D_801AA3DC->unk0 != 0) {
        return;
    }
    if (D_801AA3DC->unk4 < D_801AA3DC->unk3) {
        entry = &D_801AA3DC->unk8[D_801AA3DC->unk4];
        if (D_801AA3DC->unk1 != 0) {
            D_801AA3DC->unk1--;
        } else {
            func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A2F90);
            D_801AA3DC->unk0 = 1;
        }
    } else if (D_801AA3DC->unk1 != 0) {
        D_801AA3DC->unk1--;
    }
}

s32 func_801A3144(void) {
    if (D_801AA3DC->unk3 != D_801AA3DC->unk4 || D_801AA3DC->unk0 != 0 || D_801AA3DC->unk2 == 0 || D_801AA3DC->unk1 != 0) {
        func_801A3098();
        return 1;
    }
    D_801AA3DC->unk3 = D_801AA3DC->unk4 = 0;
    D_801AA3DC->unk2 = 1;
    return 0;
}

static s32 func_801A31CC(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801AA3DC->unk4 && D_801AA3DC->unk2 != 0 && D_801AA3DC->unk1 == 0) || arg0 + 1 < D_801AA3DC->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A3098();
    }
    return ready;
}

static s32 func_801A3260(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801AA3DC->unk4 && D_801AA3DC->unk2 != 0 && D_801AA3DC->unk1 == 0) || arg0 + 1 < D_801AA3DC->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A3098();
    }
    return ready;
}

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A32F4);

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A3384);

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A3410);

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A34B8);

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A359C);

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A363C);

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A3AC4);

func_800B2A84_List *func_801A3D04(EffectAnimSet *arg0) {
    func_801A3AC4_arg0 *task;

    func_800BB084(D_801AA460);
    D_801AA45C = D_801AA460;
    D_801AA3E0 = arg0;
    D_801AA3E4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AA418, &D_801AA428, sizeof(D_801AA428), 1);
    task = func_800B2A84(&D_801AA418, func_801A3AC4);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AA22C);
    return &D_801AA418;
}
