#ifndef EFFECT_EFFECT_016_D22C_H
#define EFFECT_EFFECT_016_D22C_H

#include "common.h"
#include "battle.h"
#include "psxsdk/libgte.h"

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
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ u8 pad4E[0x54 - 0x4E];
} D_801AF214_Struct;

extern D_801AF214_Struct *D_801AF214;

void effectTrailAim(void);

#endif /* EFFECT_EFFECT_016_D22C_H */
