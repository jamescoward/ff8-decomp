#ifndef EFFECT_EFFECT_080_B658_H
#define EFFECT_EFFECT_080_B658_H

#include "common.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ struct BattleEffectSlot *unk1C;
    /** 0x20 */ s32 unk20[D_800EF2D0_COUNT];
    /** 0x3C */ u8 pad3C[0x40 - 0x3C];
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ u8 pad4E[0x50 - 0x4E];
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
} D_801B3164_Struct;

extern D_801B3164_Struct *D_801B3164;

void effectTrailAim(void);

#endif /* EFFECT_EFFECT_080_B658_H */
