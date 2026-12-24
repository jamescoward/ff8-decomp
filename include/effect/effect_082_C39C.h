#ifndef EFFECT_EFFECT_082_C39C_H
#define EFFECT_EFFECT_082_C39C_H

#include "common.h"
#include "battle.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "battle/bc_object9.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x20 - 0x10];
    /** 0x20 */ s32 unk20[D_800EF2D0_COUNT];
    /** 0x3C */ u8 pad3C[0x40 - 0x3C];
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ u8 pad46[0x48 - 0x46];
    /** 0x48 */ s16 unk48;
    /** 0x4A */ u8 pad4A[0x4C - 0x4A];
    /** 0x4C */ s16 unk4C;
} D_801AD454_Struct;

extern D_801AD454_Struct *D_801AD454;

void func_801ACCD4(void);

extern func_800B2A84_List D_801D79C4;

#endif /* EFFECT_EFFECT_082_C39C_H */
