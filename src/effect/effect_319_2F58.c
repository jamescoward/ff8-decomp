#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_319_2F58.h"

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
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
} D_801AA3DC_Struct;

extern D_801AA3DC_Struct *D_801AA3DC;

void func_801A3098(void);
static s32 func_801A31CC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A2F58);

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A2F90);

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A3060);

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A3098);

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A3144);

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
