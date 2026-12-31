#ifndef EFFECT_EFFECT_088_DBAC_H
#define EFFECT_EFFECT_088_DBAC_H

#include "common.h"
#include "effect.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x18 - 0x10];
    /** 0x18 */ EffectEntity *unk18;
    /** 0x1C */ u8 pad1C[0x20 - 0x1C];
    /** 0x20 */ s32 unk20[D_800EF2D0_COUNT];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ s16 unk4E;
    /** 0x50 */ u8 pad50[0x54 - 0x50];
} D_801B614C_Struct;

extern D_801B614C_Struct *D_801B614C;

void effectTrailAim(void);

#endif /* EFFECT_EFFECT_088_DBAC_H */
