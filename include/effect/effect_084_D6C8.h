#ifndef EFFECT_EFFECT_084_D6C8_H
#define EFFECT_EFFECT_084_D6C8_H

#include "common.h"
#include "battle.h"
#include "effect/effect_084_F7AC.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x18 - 0x10];
    /** 0x18 */ func_801B155C_arg0 *unk18;
    /** 0x1C */ u8 pad1C[0x20 - 0x1C];
    /** 0x20 */ s32 unk20[D_800EF2D0_COUNT];
    /** 0x3C */ u8 pad3C[0x40 - 0x3C];
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ u8 pad4E[0x52 - 0x4E];
    /** 0x52 */ s16 unk52;
} D_801B4E68_Struct;

extern D_801B4E68_Struct *D_801B4E68;

void effectTrailAim(void);

#endif /* EFFECT_EFFECT_084_D6C8_H */
