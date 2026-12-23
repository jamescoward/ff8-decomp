#include "common.h"
#include "effect/effect_319_2F58.h"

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

INCLUDE_ASM("asm/ovl/effect_319/nonmatchings/effect_319_2F58", func_801A3D04);
